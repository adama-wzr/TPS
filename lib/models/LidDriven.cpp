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
 *
 *  Solve
 *
 *
 * */




/*
 *
 *
 *  Discretizations
 *
 *
 *
 * */

void DiscretizeVelocity(meshInfo *mesh, matProp_Simple *matinfo, float *u, float *v,
        float *p,float *coeffu, float *coeffv, float *rhs_u, float *rhs_v)
{
    int row, col;
    float fw, fe, fs, fn, dw, de, ds,dn;
    for (int index = 0; index < mesh->nElements; index++)
    {
        row = index / mesh->nX;
        col = index - row * mesh->nX;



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
        DiscretizeVelocity(mesh, matinfo, u, v, p, coeffu, coeffv, rhs_u, rhs_v);

        SolveU();
        SolveV();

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
