#include "LidDriven.hpp"

int parseLid(matProp_Simple *matInfo, meshInfo *mesh)
{
    /*
        Parse input options for lid-driven
        cavity flow problem.

        Also this function is only used in this file,
        so I didn't declare it on the hpp.
        I don't know if that is the correct approach
        or not.
    */

    std::string filename = "LidInput.txt";

    if (FILE *TEST = fopen(filename.c_str(), "r"))
    {
        fclose(TEST);
    }
    else
        return 1;
    
    // try to read input file
    std::ifstream myFile(filename);
    std::string fileText;

    // set defaults


    // static allocation for reading stuff
    double tempD;
    char tempC[1000];

    while(std::getline(myFile, fileText))
    {
        sscanf(fileText.c_str(), "%s %lf", tempC, &tempD);
        if(strcmp(tempC, "Density:") == 0)
        {
            matInfo->density = (float)tempD;
        }
        else if(strcmp(tempC, "Viscosity:") == 0)
        {
            matInfo->viscosity = (float)tempD;
        }
        else if(strcmp(tempC, "Re:") == 0)
        {
            matInfo->Re = (float)tempD;
        }
        else if(strcmp(tempC, "MaxIter:") == 0)
        {
            mesh->maxIter = (long int)tempD;
        }
        else if(strcmp(tempC, "Conv:") == 0)
        {
            mesh->conv = (float)tempD;
        }
    }

    return 0;
}

int checkLid(options *opts, matProp_Simple *matInfo, meshInfo *mesh)
{
    /*
        Checks if everything is proper for Lid-Driven
        cavity problem. Calculates necessary variables
        too. Prints options if verbose.

        Also this function is only used in this file,
        so I didn't declare it on the hpp.
        I don't know if that is the correct approach
        or not.
    */

    if(opts->nD != 2 && opts->nD != 3)
    {
        printf("Unexpected nD = %d\n", opts->nD);
        return 1;
    }

    if (opts->nX < 10 || opts->nX > 2000)
    {
        printf("Unexpected nX = %d\n", opts->nX);
        return 1;
    }

    if (opts->nY < 10 || opts->nY > 2000)
    {
        printf("Unexpected nY = %d\n", opts->nY);
        return 1;
    }

    if(opts->nD == 3)
    {
        if (opts->nZ < 10 || opts->nZ > 2000)
        {
            printf("Unexpected nZ = %d\n", opts->nZ);
            return 1;
        }
    }

    // already checked dimensions, set delta's:
    mesh->nX = opts->nX;
    mesh->nY = opts->nY;
    
    mesh->dx = 1.0/mesh->nX;
    mesh->dy = 1.0/mesh->nY;

    if(opts->nD == 3)
    {
        mesh->nZ = opts->nZ;
        mesh->dz = 1.0/mesh->nZ;
    }

    if (opts->nD == 2)
        mesh->nElements = (long int)(mesh->nX*mesh->nY);
    else
        mesh->nElements = (long int)(mesh->nX*mesh->nY*mesh->nZ); 
        
    // calc V-Wall

    matInfo->U_wall = matInfo->Re*matInfo->viscosity/(matInfo->density);

    if(mesh->maxIter < 1 || mesh->maxIter > 1e8)
    {
        printf("Unexpected maxIter %ld\n", mesh->maxIter);
    }

    if(mesh->conv < 0 || mesh->conv > 1)
        printf("Unexpected convergence criteria %1.3e\n", mesh->conv);

    // return if verbose is false, otherwise print options

    if(opts->verbose == 0)
        return 0;

    if(opts->nD == 2)
    {
        printf("------------------------------------------\n\n");
        printf("            Lid-Driven Cavity 2D           \n\n");
        printf("------------------------------------------\n\n");

        printf("Mesh nX: %d, nY: %d\n", mesh->nX, mesh->nY);
        printf("Max. Iterations: %ld\n", mesh->maxIter);
        printf("Convergence Criteria: %1.3e\n\n", mesh->conv);
        printf("nThreads: %d\n", opts->numThreads);

        printf("Density:                    %1.2e [kg/m^3]\n", matInfo->density);
        printf("Viscosity:                  %1.2e [N-s/m^2]\n", matInfo->viscosity);
        printf("Reynolds Number:            %1.2e [/]\n", matInfo->Re);
        printf("Calculated Wall Velocity:   %1.2e [m/s]\n", matInfo->U_wall);
    }

    if(opts->nD == 3)
    {
        printf("------------------------------------------\n\n");
        printf("            Lid-Driven Cavity 3D           \n\n");
        printf("------------------------------------------\n\n");

        printf("Mesh nX: %d, nY: %d, nZ: %d\n", mesh->nX, mesh->nY, mesh->nZ);
        printf("Max. Iterations: %ld\n", mesh->maxIter);
        printf("Convergence Criteria: %1.3e\n\n", mesh->conv);

        printf("Density:                    %1.2e [kg/m^3]\n", matInfo->density);
        printf("Viscosity:                  %1.2e [N-s/m^2]\n", matInfo->viscosity);
        printf("Reynolds Number:            %1.2e [/]\n", matInfo->Re);
        printf("Calculated Wall Velocity:   %1.2e [m/s]\n", matInfo->U_wall);
    }

    return 0;
}

/*
 *
 *  Other/Utils
 *
 * */

float findMaxHyb(float x, float y)
{
    float max = 0;

    if(x > max)
        max = x;

    if(y > max)
        max = y;

    return max;
}


/*
 *
 *
 *  Solve
 *
 *
 * */
void pGS_2D(meshInfo *mesh, float *CoeffU, float *RHS_U, float *uc)
{
    float sigma;
#pragma omp parallel for schedule(auto) private(sigma)
    for(int i = 0; i < mesh->nElements; i++)
    {
        sigma = 0.0;
        for(int j = 1; j < 5; j++)
        {
            if(CoeffU[i*5 + j] == 0)
                continue;

            if(j == 1)
            {
                sigma += CoeffU[i*5 + j] * uc[i - 1];
            }
            else if(j == 2)
            {
                sigma += CoeffU[i*5 + j] * uc[i + 1];
            }
            if(j == 3)
            {
                sigma += CoeffU[i*5 + j] * uc[i + mesh->nX];
            }
            else if(j == 4)
            {
                sigma += CoeffU[i*5 + j] * uc[i - mesh->nX];
            }

            uc[i] = 1/CoeffU[i*5 + 0]*(RHS_U[i] - sigma);

        }
    }

    return;
}

void SolveU(options *opts, meshInfo *mesh, float *uc, float *vc, float *coeffu, float *coeffv, float *RHS_U, float *RHS_V)
{
    // Strategy: solve U and then solve V
    //set num threads
    omp_set_num_threads(opts->numThreads);

    long int nIter = 0;
    int iterToCheck = 1000;
    float conv = 1.0;

    // copy arrays
    float *oldU = (float *)malloc(sizeof(float) * mesh->nElements);
    float *oldV = (float *)malloc(sizeof(float) * mesh->nElements);

    memcpy(oldU, uc, sizeof(float) * mesh->nElements);
    memcpy(oldV, vc, sizeof(float) * mesh->nElements);

    if(opts->verbose == 1)
    {
        printf("Solving U:\n");
    }

    // main loop U
    while(nIter < mesh->maxIter && conv > mesh->conv)
    {
        pGS_2D(mesh, coeffu, RHS_U, uc);

        nIter++;

        if(nIter % iterToCheck == 0)
        {
            float sum = 0.0;
            for (int i = 0; i < mesh->nElements; i++)
            {
                if(uc[i] == 0)
                    continue;
                sum += std::fabs((uc[i] - oldU[i])/uc[i]);
            }

            conv = sum/(float)mesh->nElements;
            memcpy(oldU, uc, sizeof(float) * mesh->nElements);
            if(opts->verbose)
                printf("Iter = %ld, Conv = %1.3e\n", nIter, conv);
        }
    }

    nIter = 0;
    conv = 1.0;

    if(opts->verbose == 1)
        printf("Solving V:\n");

    // main loop V
    while(nIter < mesh->maxIter && conv > mesh->conv)
    {
        pGS_2D(mesh, coeffv, RHS_V, vc);

        nIter++;

        if(nIter % iterToCheck == 0)
        {
            float sum = 0.0;
            for(int i = 0; i < mesh->nElements; i++)
            {
                if(vc[i] == 0)
                    continue;

                sum += std::fabs((vc[i] - oldV[i])/vc[i]);
            }

            conv = sum/(float)mesh->nElements;
            memcpy(oldV, vc, sizeof(float) * mesh->nElements);
            if(opts->verbose == 1)
                printf("Iter = %ld, Conv = %1.3e\n", nIter, conv);
        }
    }

    free(oldU);
    free(oldV);

    return;
}


/*
 *
 *
 *  Discretizations
 *
 *
 *
 * */

void debugDisc(meshInfo *mesh, float *Coeff, float *RHS)
{
    int row, col;
    FILE *OUT = fopen("DiscTest.csv","w+");
    fprintf(OUT, "x,y,P,W,E,S,N,RHS\n");
    for(int i = 0; i < mesh->nElements; i++)
    {
        row = i / mesh->nX;
        col = i - row * mesh->nX;
        fprintf(OUT, "%d,%d,%1.3e,%1.3e,%1.3e,%1.3e,%1.3e,%1.3e\n", col, row, Coeff[i*5+0],Coeff[i*5+1],Coeff[i*5+2],Coeff[i*5+3], Coeff[i*5+4],RHS[i]);
    }

    fclose(OUT);
}

void DiscretizeVelocity(meshInfo *mesh, matProp_Simple *matInfo, float *u, float *v,
        float *p,float *coeffu, float *coeffv, float *rhs_u, float *rhs_v)
{
    /*
     *  Coeff Matrix Indexes:
     *
     *  0: P
     *  1: W
     *  2: E
     *  3: S
     *  4: N
     *
     * */

    int row, col;
    float fw, fe, fs, fn, dw, de, ds,dn;
    float aw, ae, as, an, ap;
    float deltaF;
    for (int index = 0; index < mesh->nElements; index++)
    {
        row = index / mesh->nX;
        col = index - row * mesh->nX;

        if(col == 0)
        {
            // West is a wall
            fw = 0;
            dw = matInfo->viscosity*(2*mesh->dy)/mesh->dx;
            // East Exists
            fe = matInfo->density * u[index + 1] * mesh->dy; 
            de = matInfo->viscosity * mesh->dy/mesh->dx;
            rhs_u[index] -= p[index + 1] * mesh->dy;
        }
        else if (col == mesh->nX - 1)
        {
            // West exists
            fw = matInfo->density * u[index - 1] * mesh->dy;
            dw = matInfo->viscosity * mesh->dy/mesh->dx;
            // East wall
            fe = 0;
            de = matInfo->viscosity * (2*mesh->dy)/mesh->dx;
            rhs_u[index] += p[index - 1] * mesh->dy;
        }
        else
        {
            // West exists
            fw = matInfo->density * u[index - 1] * mesh->dy;
            dw = matInfo->viscosity * mesh->dy/mesh->dx;
            // East Exists
            fe = matInfo->density * u[index + 1] * mesh->dy; 
            de = matInfo->viscosity * mesh->dy/mesh->dx;
            rhs_u[index] += (p[index - 1] - p[index + 1]) * mesh->dy;
        }

        // get north-south coefficients
        if(row == 0)
        {
            // no North
            fn = 0;
            dn = matInfo->viscosity * (mesh->dx * 2)/mesh->dy;
            // South
            fs = matInfo->density * v[index + mesh->nX] * mesh->dx;
            ds = matInfo->viscosity * mesh->dx/mesh->dy;
            // Add lid velocity contribution
            rhs_u[index] += matInfo->U_wall * matInfo->viscosity * mesh->dy * 2/mesh->dy;
            rhs_v[index] -= p[index - mesh->nX] * mesh->dx;
        }
        else if(row == mesh->nY - 1)
        {
            // North
            fn = matInfo->density * v[index - mesh->nX] * mesh->dx;
            dn = matInfo->viscosity * mesh->dx/mesh->dy;
            // no South
            fs = 0;
            ds = matInfo->viscosity * 2 * mesh->dx/mesh->dy;
            rhs_v[index] += p[index + mesh->nX] * mesh->dx;
        }
        else
        {
            // North
            fn = matInfo->density * v[index - mesh->nX] * mesh->dx;
            dn = matInfo->viscosity * mesh->dx/mesh->dy;
            // South
            fs = matInfo->density * v[index + mesh->nX] * mesh->dx;
            ds = matInfo->viscosity * mesh->dx/mesh->dy;
            rhs_v[index] += (p[index + mesh->nX] - p[index - mesh->nX]) * mesh->dx;
        }

        // coefficient calculation for disc. matrix
        ae = findMaxHyb(-fe, de - fe/2);
        aw = findMaxHyb(fw, dw + fw/2);
        as = findMaxHyb(fs, ds + fs/2);
        an = findMaxHyb(-fn, dn - fn/2);

        deltaF = fe-fw+fn-fs;

        // build coefficient matrices
        coeffu[index*5 + 0] += ae + aw + as + an + deltaF;
        coeffu[index*5 + 1] -= aw;
        coeffu[index*5 + 2] -= ae;
        coeffu[index*5 + 3] -= as;
        coeffu[index*5 + 4] -= an;

        coeffv[index*5 + 0] += ae + aw + as + an + deltaF;
        coeffv[index*5 + 1] -= aw;
        coeffv[index*5 + 2] -= ae;
        coeffv[index*5 + 3] -= as;
        coeffv[index*5 + 4] -= an;
    }

    return;
}





int LidDriven2D(options *opts, matProp_Simple *matInfo, meshInfo *mesh)
{
    /*
        Lid-Driven 2D simulation
        */

    // Step 1: Declare + Initialize pressure and velocity arrays

    float *u = (float *)malloc(sizeof(float) * mesh->nElements);
    float *v = (float *)malloc(sizeof(float) * mesh->nElements);
    float *P = (float *)malloc(sizeof(float) * mesh->nElements);

    float *Pprime = (float *)malloc(sizeof(float) * mesh->nElements);

    float *uc = (float *)malloc(sizeof(float) * mesh->nElements); 
    float *vc = (float *)malloc(sizeof(float) * mesh->nElements);
    float *Pc = (float *)malloc(sizeof(float) * mesh->nElements);

    float *CoeffU = (float *)malloc(sizeof(float) * mesh->nElements * 5);
    float *CoeffV = (float *)malloc(sizeof(float) * mesh->nElements * 5);
    float *CoeffP = (float *)malloc(sizeof(float) * mesh->nElements * 5);

    float *RHS_U = (float *)malloc(sizeof(float) * mesh->nElements);
    float *RHS_V = (float *)malloc(sizeof(float) * mesh->nElements);
    float *RHS_P = (float *)malloc(sizeof(float) * mesh->nElements);

    memset(u, 0, sizeof(float) * mesh->nElements);
    memset(v, 0, sizeof(float) * mesh->nElements);
    memset(P, 0, sizeof(float) * mesh->nElements);

    memset(P, 0, sizeof(float) * mesh->nElements);

    memset(uc, 0, sizeof(float) * mesh->nElements);
    memset(vc, 0, sizeof(float) * mesh->nElements);
    memset(Pc, 0, sizeof(float) * mesh->nElements);

    memset(CoeffU, 0, sizeof(float) * 5 * mesh->nElements);
    memset(CoeffV, 0, sizeof(float) * 5 * mesh->nElements);
    memset(CoeffP, 0, sizeof(float) * 5 * mesh->nElements);

    memset(RHS_U, 0, sizeof(float) * mesh->nElements);
    memset(RHS_V, 0, sizeof(float) * mesh->nElements);
    memset(RHS_P, 0, sizeof(float) * mesh->nElements);

    float convergence = 1.0;
    long int iterations = 0;

    while(convergence > mesh->conv && iterations < mesh->maxIter)
    {
        // semi-implicitly update the velocities
        DiscretizeVelocity(mesh, matInfo, u, v, P, CoeffU, CoeffV, RHS_U, RHS_V);
        debugDisc(mesh, CoeffU, RHS_U);
        SolveU(opts, mesh, uc, vc, CoeffU, CoeffV, RHS_U, RHS_V);
        break;
        // Pressure Correction Equation

        // Explicit Pressure and velocity corrections
    }

    return 0;
}

int LidDriven(options *opts)
{
    /*
    
        Function only sorts through user inputs
        and decides if necessary information
        is present. Go/no-go decision is made
        for Lid-Driven Flows.
    */

    // data structures

    matProp_Simple matInfo;
    meshInfo mesh;

    // read input for lid-driven flow
    if(parseLid(&matInfo, &mesh) == 1)
    {
        printf("Error Reading Lid-Driven Input file!");
        return 1;
    }
    if (checkLid(opts, &matInfo, &mesh) == 1)
    {
        printf("Error parsing Lid-Driven Inputs!\n");
        return 1;
    }

    // should be all set, call the appropriate model

    if (opts->nD == 2)
    {
        LidDriven2D(opts, &matInfo, &mesh);
    }
    else if (opts->nD == 3)
    {
        printf("Lid3D not implemented yet!\n");
        return 1;
    }

    return 0;
}

int FlowOverStep(options *opts)
{
    printf("Model Not Yet Implemented!\n");
    return 0;
}
