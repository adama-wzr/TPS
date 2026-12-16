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
    matInfo->Benchmark = 0;
    matInfo->density = 1.0;
    matInfo->viscosity = 1.0;
    matInfo->Re = 0.0;
    mesh->maxIter = 1.0;
    mesh->conv = 1.0;

    // static allocation for reading stuff
    double tempD;
    char tempC[1000];

    while(std::getline(myFile, fileText))
    {
        sscanf(fileText.c_str(), "%s %lf", tempC, &tempD);
        if(strcmp(tempC, "Density:") == 0)
        {
            matInfo->density = (double)tempD;
        }
        else if(strcmp(tempC, "Viscosity:") == 0)
        {
            matInfo->viscosity = (double)tempD;
        }
        else if(strcmp(tempC, "Re:") == 0)
        {
            matInfo->Re = (double)tempD;
        }
        else if(strcmp(tempC, "MaxIter:") == 0)
        {
            mesh->maxIter = (long int)tempD;
        }
        else if(strcmp(tempC, "Conv:") == 0)
        {
            mesh->conv = (double)tempD;
        }
        else if((strcmp(tempC, "Benchmark:") == 0))
        {
            matInfo->Benchmark = (int)tempD;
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
        if(matInfo->Benchmark == 1)
        {
            // Make sure conditions match Benchmark
            if(matInfo->Re != 100 && matInfo->Re != 400 && matInfo->Re != 1000 && matInfo->Re != 3200 &&
                    matInfo->Re != 5000 && matInfo->Re != 7500 && matInfo->Re !=10000)
            {
                printf("Benchmark Selected, but no matching conditions found!\n");
                matInfo->Benchmark = 0;
            }
        }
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
double interp1D(int n, double *xs, double *fs, double xq)
{
    if(xq <= xs[0])
        return fs[0];

    for(int i = 1; i < n; i++)
    {
        if(xq <= xs[i])
            return fs[i-1] + (fs[i] - fs[i-1]) * (xq - xs[i-1]) / (xs[i] - xs[i-1]);
    }

    return fs[n-1];
}

int readGhiaTable(const std::filesystem::path &filename, int Re, int nPts, double *coord, double *vel)
{
    std::ifstream myFile(filename);
    if(!myFile.is_open())
    {
        printf("Could not open Ghia table %s\n", filename.string().c_str());
        return 1;
    }

    std::string line, field;
    char tag[32];
    snprintf(tag, sizeof(tag), "Re%d", Re);

    // header: find which column holds this Reynolds number
    if(!std::getline(myFile, line))
    {
        printf("Ghia table %s is empty\n", filename.string().c_str());
        return 1;
    }

    int col = -1;
    int c = 0;
    std::stringstream header(line);
    while(std::getline(header, field, ','))
    {
        // strip trailing \r in case of Windows line endings
        while(!field.empty() && (field.back() == '\r' || field.back() == ' '))
            field.pop_back();
        if(field == tag)
            col = c;
        c++;
    }

    if(col < 1)
    {
        printf("Column %s not found in %s\n", tag, filename.string().c_str());
        return 1;
    }

    // data rows
    int n = 0;
    while(n < nPts && std::getline(myFile, line))
    {
        if(line.empty() || line == "\r")
            continue;

        std::stringstream row(line);
        c = 0;
        bool gotCoord = false, gotVel = false;
        while(std::getline(row, field, ','))
        {
            if(c == 0)
            {
                coord[n] = (double)atof(field.c_str());
                gotCoord = true;
            }
            else if(c == col)
            {
                if(field.empty() || field == "\r")
                {
                    printf("Empty value in %s, row %d, column %s\n", filename.string().c_str(), n + 1, tag);
                    return 1;
                }
                vel[n] = (double)atof(field.c_str());
                gotVel = true;
            }
            c++;
        }

        if(!gotCoord || !gotVel)
        {
            printf("Short row %d in %s\n", n + 1, filename.string().c_str());
            return 1;
        }
        n++;
    }

    if(n != nPts)
    {
        printf("Expected %d rows in %s, found %d\n", nPts, filename.string().c_str(), n);
        return 1;
    }

    return 0;
}


int loadGhia(const std::filesystem::path &dir, int Re, int nPts, double *y, double *u, double *x, double *v)
{
    if(readGhiaTable(dir / "ghia_Table_u.csv", Re, nPts, y, u) == 1)
        return 1;

    if(readGhiaTable(dir / "ghia_Table_v.csv", Re, nPts, x, v) == 1)
        return 1;

    return 0;
}


void benchmarkGhia(const char *filename, meshInfo *mesh, matProp_Simple *matInfo,
        double *u, double *v, int nPts,
        double *ghia_y, double *ghia_u, double *ghia_x, double *ghia_v)
{
    int nX = mesh->nX;
    int nY = mesh->nY;

    // centerline profiles, ascending coordinate, with the wall values at both ends
    double *py = (double *)malloc(sizeof(double) * (nY + 2));
    double *pu = (double *)malloc(sizeof(double) * (nY + 2));
    double *px = (double *)malloc(sizeof(double) * (nX + 2));
    double *pv = (double *)malloc(sizeof(double) * (nX + 2));

    // cells straddling the centerline (same index when nX or nY is odd)
    int c1 = (nX - 1)/2, c2 = nX/2;
    int r1 = (nY - 1)/2, r2 = nY/2;

    py[0] = 0.0;
    pu[0] = 0.0;
    for(int j = 0; j < nY; j++)
    {
        int row = nY - 1 - j;
        py[j + 1] = (j + 0.5) * mesh->dy;
        pu[j + 1] = 0.5 * (u[row*nX + c1] + u[row*nX + c2]) / matInfo->U_wall;
    }
    py[nY + 1] = 1.0;
    pu[nY + 1] = 1.0;

    px[0] = 0.0;
    pv[0] = 0.0;
    for(int col = 0; col < nX; col++)
    {
        px[col + 1] = (col + 0.5) * mesh->dx;
        pv[col + 1] = 0.5 * (v[r1*nX + col] + v[r2*nX + col]) / matInfo->U_wall;
    }
    px[nX + 1] = 1.0;
    pv[nX + 1] = 0.0;

    FILE *BENCH = fopen(filename, "w+");
    if(BENCH == NULL)
    {
        printf("Could not open %s\n", filename);
        return;
    }

    fprintf(BENCH, "y,u_sim,u_ghia,x,v_sim,v_ghia\n");

    double us, vs, sumU = 0.0, sumV = 0.0;
    for(int k = 0; k < nPts; k++)
    {
        us = interp1D(nY + 2, py, pu, ghia_y[k]);
        vs = interp1D(nX + 2, px, pv, ghia_x[k]);

        sumU += (us - ghia_u[k]) * (us - ghia_u[k]);
        sumV += (vs - ghia_v[k]) * (vs - ghia_v[k]);

        fprintf(BENCH, "%1.4f,%1.5e,%1.5e,%1.4f,%1.5e,%1.5e\n", ghia_y[k], us, ghia_u[k], ghia_x[k], vs, ghia_v[k]);
    }

    fclose(BENCH);

    printf("Ghia RMS error: u = %1.4e, v = %1.4e\n", std::sqrt(sumU/nPts), std::sqrt(sumV/nPts));

    free(py);
    free(pu);
    free(px);
    free(pv);
    return;
}


void LidBenchmark(meshInfo *mesh, matProp_Simple *matInfo, double *u, double *v)
{
    // Read Benchmarks and identify locations
    std::filesystem::path benchPath = "../Benchmarks/Ghia1982";
    const int nGhia = 17;
    double *ghia_y = (double *)malloc(sizeof(double) * nGhia);
    double *ghia_u = (double *)malloc(sizeof(double) * nGhia);
    double *ghia_x = (double *)malloc(sizeof(double) * nGhia);
    double *ghia_v = (double *)malloc(sizeof(double) * nGhia);

    if(loadGhia(benchPath, (int)(matInfo->Re + 0.5f), nGhia,
                ghia_y, ghia_u, ghia_x, ghia_v) == 1)
    {
        printf("Error reading Ghia tables!\n");

        free(ghia_y);
        free(ghia_u);
        free(ghia_x);
        free(ghia_v);
        return;
    }

    benchmarkGhia("Benchmark_Ghia.csv", mesh, matInfo, u, v, nGhia,
            ghia_y, ghia_u, ghia_x, ghia_v);

    free(ghia_y);
    free(ghia_u);
    free(ghia_x);
    free(ghia_v);
    return;
}

void saveField(options *opts, meshInfo *mesh, double *u, double *v, double *P)
{
    int row, col;
    FILE *TEST = fopen(opts->outputFilename, "w+");

    fprintf(TEST, "x,y,u,v,P,Vmag\n");

    for(int i = 0; i < mesh->nElements; i++)
    {
        row = i / mesh->nX;
        col = i - mesh->nX * row;
        fprintf(TEST, "%d,%d,%1.3e,%1.3e,%1.3e,%1.3e\n", col, row, u[i], v[i], P[i], std::sqrt(std::pow(u[i],2) + std::pow(v[i],2)));
    }

    fclose(TEST);

    return;
}

double findMaxHyb(double x, double y)
{
    double max = 0;

    if(x > max)
        max = x;

    if(y > max)
        max = y;

    return max;
}

double stencilResidual(meshInfo *mesh, double *Coeff, double *RHS, double *u)
{
    double sum = 0.0;
    for(int i = 0; i < mesh->nElements; i++)
    {
        double r = RHS[i] - Coeff[i*5 + 0] * u[i];

        if(Coeff[i*5 + 1] != 0)
        {
            r -= Coeff[i*5 + 1] * u[i-1];
        }

        if(Coeff[i*5 + 2] != 0)
        {
            r -= Coeff[i*5 + 2] * u[i+1];
        }
        if(Coeff[i*5 + 3] != 0)
        {
            r -= Coeff[i*5 + 3] * u[i+mesh->nX];
        }

        if(Coeff[i*5 + 4] != 0)
        {
            r -= Coeff[i*5 + 4] * u[i - mesh->nX];
        }

        sum += std::fabs(r);
    }

    return sum;
}

double momentumResidual(meshInfo *mesh, matProp_Simple *matInfo, double *Coeff, double *RHS, double *u)
{
    double residual = 0.0;
    double scale = 0.0;
    for(int i = 0; i < mesh->nElements; i++)
    {
        scale += std::fabs(Coeff[i*5 + 0]);
    }
    scale *= matInfo->U_wall;

    residual = stencilResidual(mesh, Coeff, RHS, u)/scale;

    return residual;
}

double massResidual(meshInfo *mesh, matProp_Simple *matInfo, double *RHS_P)
{
    double residual = 0.0;

    for(int i = 0; i < mesh->nElements; i++)
    {
        residual += std::fabs(RHS_P[i]);
    }

    residual = residual/(matInfo->density * matInfo->U_wall * mesh->dx * mesh->nX);

    return residual;
}

/*
 *
 *
 *  Solve
 *
 *
 * */
void pGS_2D(meshInfo *mesh, double *CoeffU, double *RHS_U, double *uc)
{
    double sigma;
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

void SolveU(options *opts, meshInfo *mesh, double *uc, double *vc, double *coeffu, double *coeffv, double *RHS_U, double *RHS_V)
{
    // Strategy: solve U and then solve V
    //set num threads
    omp_set_num_threads(opts->numThreads);

    long int nIter = 0;
    int iterToCheck = 1000;
    double conv = 1.0;

    // copy arrays
    double *oldU = (double *)malloc(sizeof(double) * mesh->nElements);
    double *oldV = (double *)malloc(sizeof(double) * mesh->nElements);

    memcpy(oldU, uc, sizeof(double) * mesh->nElements);
    memcpy(oldV, vc, sizeof(double) * mesh->nElements);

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
            double sum = 0.0;
            for (int i = 0; i < mesh->nElements; i++)
            {
                if(uc[i] == 0)
                    continue;
                sum += std::fabs((uc[i] - oldU[i])/uc[i]);
            }

            conv = sum/(double)mesh->nElements;
            memcpy(oldU, uc, sizeof(double) * mesh->nElements);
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
            double sum = 0.0;
            for(int i = 0; i < mesh->nElements; i++)
            {
                if(vc[i] == 0)
                    continue;

                sum += std::fabs((vc[i] - oldV[i])/vc[i]);
            }

            conv = sum/(double)mesh->nElements;
            memcpy(oldV, vc, sizeof(double) * mesh->nElements);
        }
    }

    free(oldU);
    free(oldV);

    return;
}

void SolveP(options *opts, meshInfo *mesh, double *P, double *coeffp, double *RHS_P)
{
    // Solve P
    //set num threads
    omp_set_num_threads(opts->numThreads);

    long int nIter = 0;
    int iterToCheck = 1000;
    double conv = 1.0;

    // copy arrays
    double *oldP = (double *)malloc(sizeof(double) * mesh->nElements);

    memcpy(oldP, P, sizeof(double) * mesh->nElements);

    if(opts->verbose == 1)
    {
        printf("Solving P:\n");
    }

    // main loop 
    while(nIter < mesh->maxIter && conv > mesh->conv)
    {
        pGS_2D(mesh, coeffp, RHS_P, P);

        nIter++;

        if(nIter % iterToCheck == 0)
        {
            double sum = 0.0;
            for (int i = 0; i < mesh->nElements; i++)
            {
                if(P[i] == 0)
                    continue;
                sum += std::fabs((P[i] - oldP[i])/P[i]);
            }

            conv = sum/(double)mesh->nElements;
            memcpy(oldP, P, sizeof(double) * mesh->nElements);
        }
    }

    nIter = 0;
    conv = 1.0;

    free(oldP);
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

void debugDisc(meshInfo *mesh, double *Coeff, double *RHS)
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


void correctUV(meshInfo *mesh, matProp_Simple *matInfo, double *uc, double *u, double *vc, double *v, double *coeffu, double *coeffv, double *P)
{
    int row, col;
    double dp_u, dp_v, dn_v, ds_v, de_u, dw_v;
    // explicit velocity corrections using the Rhie-Chow interpolation
    for(int i = 0; i < mesh->nElements; i++)
    {
        row = i / mesh->nX;
        col = i - row * mesh->nX;

        if(col == 0)
        {
            u[i] = uc[i] + mesh->dy/(coeffu[i*5 + 0]*2)*(P[i] - P[i+1]);
        }
        else if(col == mesh->nX - 1)
        {
            u[i] = uc[i] + mesh->dy/(coeffu[i*5 + 0]*2)*(P[i-1] - P[i]);
        }
        else
        {
            u[i] = uc[i] + mesh->dy/(coeffu[i*5 + 0]*2)*(P[i-1] - P[i+1]);
        }

        if(row == 0)
        {
            v[i] = vc[i] + mesh->dx/(coeffv[i*5 + 0]*2)*(P[i + mesh->nX] - P[i]);
        }
        else if(row == mesh->nY - 1)
        {
            v[i] = vc[i] + mesh->dx/(coeffv[i*5 + 0]*2)*(P[i] - P[i - mesh->nX]);
        }
        else
        {
            v[i] = vc[i] + mesh->dx/(coeffv[i*5 + 0]*2)*(P[i+mesh->nX] - P[i - mesh->nX]);
        }
    }
    return;
}

void DiscretizeVelocity(meshInfo *mesh, matProp_Simple *matInfo, double *u, double *v,
        double *p,double *coeffu, double *coeffv, double *rhs_u, double *rhs_v)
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

    // zero coefficient matrices to make sure we are starting fresh
    memset(coeffu, 0, sizeof(double) * 5 * mesh->nElements);
    memset(coeffv, 0, sizeof(double) * 5 * mesh->nElements);

    memset(rhs_u, 0, sizeof(double) * mesh->nElements);
    memset(rhs_v, 0, sizeof(double) * mesh->nElements);

    int row, col;
    double fw, fe, fs, fn, dw, de, ds,dn;
    double aw, ae, as, an, ap;
    double deltaF;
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
            fe = matInfo->density * (u[index] + u[index + 1])/2.0 * mesh->dy; 
            de = matInfo->viscosity * mesh->dy/mesh->dx;
            rhs_u[index] += (p[index] - p[index + 1]) * mesh->dy/2.0;
        }
        else if (col == mesh->nX - 1)
        {
            // West exists
            fw = matInfo->density * (u[index] + u[index - 1])/2.0 * mesh->dy;
            dw = matInfo->viscosity * mesh->dy/mesh->dx;
            // East wall
            fe = 0;
            de = matInfo->viscosity * (2*mesh->dy)/mesh->dx;
            rhs_u[index] += (p[index - 1] - p[index]) * mesh->dy/2.0;
        }
        else
        {
            // West exists
            fw = matInfo->density * (u[index] + u[index - 1])/2.0 * mesh->dy;
            dw = matInfo->viscosity * mesh->dy/mesh->dx;
            // East Exists
            fe = matInfo->density * (u[index] + u[index + 1])/2.0 * mesh->dy; 
            de = matInfo->viscosity * mesh->dy/mesh->dx;
            rhs_u[index] += (p[index - 1] - p[index + 1]) * mesh->dy/2.0;
        }

        // get north-south coefficients
        if(row == 0)
        {
            // no North
            fn = 0;
            dn = matInfo->viscosity * (mesh->dx * 2)/mesh->dy;
            // South
            fs = matInfo->density *(v[index] + v[index + mesh->nX])/2.0 * mesh->dx;
            ds = matInfo->viscosity * mesh->dx/mesh->dy;
            // Add lid velocity contribution
            rhs_u[index] += matInfo->U_wall * matInfo->viscosity * mesh->dx * 2/mesh->dy;
            rhs_v[index] += (p[index + mesh->nX] - p[index]) * mesh->dx/2.0;
        }
        else if(row == mesh->nY - 1)
        {
            // North
            fn = matInfo->density * (v[index] + v[index - mesh->nX])/2.0 * mesh->dx;
            dn = matInfo->viscosity * mesh->dx/mesh->dy;
            // no South
            fs = 0;
            ds = matInfo->viscosity * 2 * mesh->dx/mesh->dy;
            rhs_v[index] += (p[index] - p[index - mesh->nX]) * mesh->dx/2.0;
        }
        else
        {
            // North
            fn = matInfo->density * (v[index] + v[index - mesh->nX])/2.0 * mesh->dx;
            dn = matInfo->viscosity * mesh->dx/mesh->dy;
            // South
            fs = matInfo->density * (v[index] + v[index + mesh->nX])/2.0 * mesh->dx;
            ds = matInfo->viscosity * mesh->dx/mesh->dy;
            rhs_v[index] += (p[index + mesh->nX] - p[index - mesh->nX]) * mesh->dx/2.0;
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

        if(col == 0)
        {
            coeffu[index*5 + 1] = 0;
            coeffv[index*5 + 1] = 0;
        }
        else if(col == mesh->nX - 1)
        {
            coeffu[index*5 + 2] = 0;
            coeffv[index*5 + 2] = 0;
        }
        if(row == 0)
        {
            coeffu[index*5 + 4] = 0;
            coeffv[index*5 + 4] = 0;
        }
        else if(row == mesh->nY - 1)
        {
            coeffu[index*5 + 3] = 0;
            coeffv[index*5 + 3] = 0;
        }
    }

    return;
}


void PressureCorrectionEquations(meshInfo *mesh, matProp_Simple *matInfo, double *u, double *v, double *CoeffU, double *CoeffV, double *P, double *CoeffP, double *RHS_P)
{
    // set things to zero to start fresh
    memset(CoeffP, 0, sizeof(double) * 5 * mesh->nElements);
    memset(RHS_P, 0, sizeof(double) * mesh->nElements);
    int row, col;

    double dp_u, de_u, dw_u, dp_v, dn_v, ds_v;
    double aE, aW, aP, aS, aN, bP;
    double ue, uw, vs, vn;
    for(int i = 0; i < mesh->nElements; i++)
    {
        row = i / mesh->nX;
        col = i - row * mesh->nX;

        // zero coeff's
        aW = 0;
        aE = 0;
        aP = 0;
        aS = 0;
        aN = 0;
        bP = 0;

        // West-East Boundaries
        if(col == 0)
        {
            dp_u = mesh->dy / CoeffU[i*5 + 0];
            de_u = mesh->dy / CoeffU[(i+1)*5 + 0];
            // no contribution from West
            aW = 0;
            // East
            aE = matInfo->density * mesh->dy * mesh->dy * 0.5 *(1.0/CoeffU[(i+1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aE;
            ue = (u[i] + u[i+1])/2.0 + 1.0/2.0*(dp_u + de_u)*(P[i] - P[i+1]) - 
                1.0/4.0*dp_u*(P[i]-P[i+1]) - 1.0/4.0*de_u*(P[i] - P[i+2]);
            bP += matInfo->density*ue*mesh->dy;
        }
        else if(col == 1)
        {
            dp_u = mesh->dy / CoeffU[i*5 + 0];
            de_u = mesh->dy / CoeffU[(i+1)*5 + 0];
            dw_u = mesh->dy / CoeffU[(i-1)*5 + 0];
            // West contribution
            aW = matInfo->density * mesh->dy * mesh->dy *0.5* (1.0/CoeffU[(i-1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aW;
            uw = (u[i] + u[i-1])/2.0 +  1.0/2.0*(dw_u + dp_u)*(P[i-1] - P[i]) - 
                1.0/4.0*dw_u*(P[i-1] - P[i]) - 1.0/4.0*dp_u *(P[i-1] - P[i+1]);
            bP += -matInfo->density*uw*mesh->dy;
            // East contribution
            aE = matInfo->density * mesh->dy * mesh->dy * 0.5 *(1.0/CoeffU[(i+1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aE;
            ue = (u[i] + u[i+1])/2.0 + 1.0/2.0*(de_u + dp_u)*(P[i] - P[i+1]) - 
                1.0/4.0*dp_u*(P[i-1] - P[i+1]) - 1.0/4.0*de_u*(P[i] - P[i+2]);
            bP += matInfo->density*ue*mesh->dy;
        }
        else if(col == mesh->nX - 2)
        {
            dp_u = mesh->dy / CoeffU[i*5 + 0];
            de_u = mesh->dy / CoeffU[(i+1)*5 + 0];
            dw_u = mesh->dy / CoeffU[(i-1)*5 + 0];
            // West contribution
            uw = (u[i] + u[i-1])/2.0 +  1.0/2.0*(dw_u + dp_u)*(P[i-1] - P[i]) - 
                1.0/4.0*dw_u*(P[i-2] - P[i]) - 1.0/4.0*dp_u *(P[i-1] - P[i+1]);
            aW = matInfo->density * mesh->dy * mesh->dy *0.5* (1.0/CoeffU[(i-1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aW;
            bP += -matInfo->density * uw * mesh->dy;
            // East contribution
            aE = matInfo->density * mesh->dy * mesh->dy * 0.5 *(1.0/CoeffU[(i+1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aE;
            ue = (u[i] + u[i+1])/2.0 + 1.0/2.0*(de_u + dp_u)*(P[i] - P[i+1]) - 
                1.0/4.0*dp_u*(P[i-1] - P[i+1]) - 1.0/4.0*de_u*(P[i] - P[i+1]);
            bP += matInfo->density*ue*mesh->dy;
        }
        else if(col == mesh->nX - 1)
        {
            dp_u = mesh->dy / CoeffU[i*5 + 0];
            dw_u = mesh->dy / CoeffU[(i-1)*5 + 0];
            // West contribution
            uw = (u[i] + u[i-1])/2.0 +  1.0/2.0*(dw_u + dp_u)*(P[i-1] - P[i]) - 
                1.0/4.0*dw_u*(P[i-2] - P[i]) - 1.0/4.0*dp_u *(P[i-1] - P[i]);
            aW = matInfo->density * mesh->dy * mesh->dy *0.5* (1.0/CoeffU[(i-1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aW;
            bP += -matInfo->density * uw * mesh->dy;
            // East contribution
            aE = 0;
        }
        else
        {
            dp_u = mesh->dy / CoeffU[i*5 + 0];
            de_u = mesh->dy / CoeffU[(i+1)*5 + 0];
            dw_u = mesh->dy / CoeffU[(i-1)*5 + 0];
            // West contribution
            uw = (u[i] + u[i-1])/2.0 +  1.0/2.0*(dw_u + dp_u)*(P[i-1] - P[i]) - 
                1.0/4.0*dw_u*(P[i-2] - P[i]) - 1.0/4.0*dp_u *(P[i-1] - P[i+1]);
            aW = matInfo->density * mesh->dy * mesh->dy *0.5* (1.0/CoeffU[(i-1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aW;
            bP += -matInfo->density * uw * mesh->dy;
            // East contribution
            aE = matInfo->density * mesh->dy * mesh->dy * 0.5 *(1.0/CoeffU[(i+1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aE;
            ue = (u[i] + u[i+1])/2.0 + 1.0/2.0*(de_u + dp_u)*(P[i] - P[i+1]) - 
                1.0/4.0*dp_u*(P[i-1] - P[i+1]) - 1.0/4.0*de_u*(P[i] - P[i+2]);
            bP += matInfo->density*ue*mesh->dy;
        }

        // North and South contributions
        if(row == 0)
        {
            dp_v = mesh->dx / CoeffV[i*5 + 0];
            dn_v = 0;
            ds_v = mesh->dx / CoeffV[(i+mesh->nX)*5 + 0];
            // no North
            aN = 0;
            // South contribution
            vs = (v[i] + v[i+mesh->nX])/2.0 + 1.0/2.0*(dp_v + ds_v)*(P[i+mesh->nX] - P[i]) - 
                1.0/4.0*ds_v*(P[i+2*mesh->nX] - P[i]) - 1.0/4.0*dp_v*(P[i+mesh->nX] - P[i]);
            aS = matInfo->density * mesh->dx * mesh->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i+mesh->nX)*5 + 0]);
            aP += aS;
            bP += -matInfo->density * vs * mesh->dx;
        }
        else if(row == 1)
        {
            dp_v = mesh->dx / CoeffV[i*5 + 0];
            dn_v = mesh->dx / CoeffV[(i-mesh->nX)*5 + 0];
            ds_v = mesh->dx / CoeffV[(i+mesh->nX)*5 + 0];
            // North contribution
            vn = (v[i] + v[i - mesh->nX])/2.0 + 1.0/2.0*(dp_v + dn_v)*(P[i] - P[i-mesh->nX]) - 
                1.0/4.0*dp_v*(P[i+mesh->nX] - P[i-mesh->nX]) - 1.0/4.0*dn_v*(P[i] - P[i-mesh->nX]);
            aN = matInfo->density * mesh->dx * mesh->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i-mesh->nX)*5 + 0]);
            aP += aN;
            bP += matInfo->density * vn * mesh->dx;
            // South contribution
            vs = (v[i] + v[i+mesh->nX])/2.0 + 1.0/2.0*(dp_v + ds_v)*(P[i+mesh->nX] - P[i]) - 
                1.0/4.0*ds_v*(P[i+2*mesh->nX] - P[i]) - 1.0/4.0*dp_v*(P[i+mesh->nX] - P[i - mesh->nX]);
            aS = matInfo->density * mesh->dx * mesh->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i+mesh->nX)*5 + 0]);
            aP += aS;
            bP += -matInfo->density * vs * mesh->dx;
        }
        else if(row == mesh->nY - 2)
        {
            dp_v = mesh->dx / CoeffV[i*5 + 0];
            dn_v = mesh->dx / CoeffV[(i-mesh->nX)*5 + 0];
            ds_v = mesh->dx / CoeffV[(i+mesh->nX)*5 + 0];
            // North contribution
            vn = (v[i] + v[i - mesh->nX])/2.0 + 1.0/2.0*(dp_v + dn_v)*(P[i] - P[i-mesh->nX]) - 
                1.0/4.0*dp_v*(P[i+mesh->nX] - P[i-mesh->nX]) - 1.0/4.0*dn_v*(P[i] - P[i-2*mesh->nX]);
            aN = matInfo->density * mesh->dx * mesh->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i-mesh->nX)*5 + 0]);
            aP += aN;
            bP += matInfo->density * vn * mesh->dx;
            // South contribution
            vs = (v[i] + v[i+mesh->nX])/2.0 + 1.0/2.0*(dp_v + ds_v)*(P[i+mesh->nX] - P[i]) - 
                1.0/4.0*ds_v*(P[i+mesh->nX] - P[i]) - 1.0/4.0*dp_v*(P[i+mesh->nX] - P[i-mesh->nX]);
            aS = matInfo->density * mesh->dx * mesh->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i+mesh->nX)*5 + 0]);
            aP += aS;
            bP += -matInfo->density * vs * mesh->dx;
        }
        else if(row == mesh->nY - 1)
        {
            dp_v = mesh->dx / CoeffV[i*5 + 0];
            dn_v = mesh->dx / CoeffV[(i-mesh->nX)*5 + 0];
            // North contribution
            vn = (v[i] + v[i - mesh->nX])/2.0 + 1.0/2.0*(dp_v + dn_v)*(P[i] - P[i-mesh->nX]) - 
                1.0/4.0*dp_v*(P[i] - P[i-mesh->nX]) - 1.0/4.0*dn_v*(P[i] - P[i-2*mesh->nX]);
            aN = matInfo->density * mesh->dx * mesh->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i-mesh->nX)*5 + 0]);
            aP += aN;
            bP += matInfo->density * vn * mesh->dx;
            // South contribution
            aS = 0; 
        }
        else
        {
            dp_v = mesh->dx / CoeffV[i*5 + 0];
            dn_v = mesh->dx / CoeffV[(i-mesh->nX)*5 + 0];
            ds_v = mesh->dx / CoeffV[(i+mesh->nX)*5 + 0];
            // North contribution
            vn = (v[i] + v[i - mesh->nX])/2 + 1.0/2.0*(dp_v + dn_v)*(P[i] - P[i-mesh->nX]) - 
                1.0/4.0*dp_v*(P[i+mesh->nX] - P[i-mesh->nX]) - 1.0/4.0*dn_v*(P[i] - P[i-2*mesh->nX]);
            aN = matInfo->density * mesh->dx * mesh->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i-mesh->nX)*5 + 0]);
            aP += aN;
            bP += matInfo->density * vn * mesh->dx;
            // South contribution
            vs = (v[i] + v[i+mesh->nX])/2.0 + 1.0/2.0*(dp_v + ds_v)*(P[i+mesh->nX] - P[i]) - 
                1.0/4.0*ds_v*(P[i+2*mesh->nX] - P[i]) - 1.0/4.0*dp_v*(P[i+mesh->nX]-P[i-mesh->nX]);
            aS = matInfo->density * mesh->dx * mesh->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i+mesh->nX)*5 + 0]);
            aP += aS;
            bP += -matInfo->density * vs * mesh->dx;
        }

        // set coeff matrix and RHS
        CoeffP[i*5 + 0] = -aP;
        CoeffP[i*5 + 1] = aW;
        CoeffP[i*5 + 2] = aE;
        CoeffP[i*5 + 3] = aS;
        CoeffP[i*5 + 4] = aN;

        RHS_P[i] = bP;

        if(row == mesh->nY/2 && col == mesh->nX/2)
        {
            // Ref. aP*P = 0
            CoeffP[i*5 + 0] = 1;
            CoeffP[i*5 + 1] = 0;
            CoeffP[i*5 + 2] = 0;
            CoeffP[i*5 + 3] = 0;
            CoeffP[i*5 + 4] = 0;

            RHS_P[i] = 0;
        }
    }
    return;
}


int LidDriven2D(options *opts, matProp_Simple *matInfo, meshInfo *mesh)
{
    /*
        Lid-Driven 2D simulation
        */

    // Step 1: Declare + Initialize pressure and velocity arrays

    double *u = (double *)malloc(sizeof(double) * mesh->nElements);
    double *v = (double *)malloc(sizeof(double) * mesh->nElements);
    double *P = (double *)malloc(sizeof(double) * mesh->nElements);

    double *Pprime = (double *)malloc(sizeof(double) * mesh->nElements);

    double *uc = (double *)malloc(sizeof(double) * mesh->nElements); 
    double *vc = (double *)malloc(sizeof(double) * mesh->nElements);
    double *Pc = (double *)malloc(sizeof(double) * mesh->nElements);

    double *CoeffU = (double *)malloc(sizeof(double) * mesh->nElements * 5);
    double *CoeffV = (double *)malloc(sizeof(double) * mesh->nElements * 5);
    double *CoeffP = (double *)malloc(sizeof(double) * mesh->nElements * 5);

    double *RHS_U = (double *)malloc(sizeof(double) * mesh->nElements);
    double *RHS_V = (double *)malloc(sizeof(double) * mesh->nElements);
    double *RHS_P = (double *)malloc(sizeof(double) * mesh->nElements);

    memset(u, 0, sizeof(double) * mesh->nElements);
    memset(v, 0, sizeof(double) * mesh->nElements);
    memset(P, 0, sizeof(double) * mesh->nElements);

    memset(P, 0, sizeof(double) * mesh->nElements);
    memset(Pprime, 0, sizeof(double) * mesh->nElements);

    memset(uc, 0, sizeof(double) * mesh->nElements);
    memset(vc, 0, sizeof(double) * mesh->nElements);
    memset(Pc, 0, sizeof(double) * mesh->nElements);

    memset(CoeffU, 0, sizeof(double) * 5 * mesh->nElements);
    memset(CoeffV, 0, sizeof(double) * 5 * mesh->nElements);
    memset(CoeffP, 0, sizeof(double) * 5 * mesh->nElements);

    memset(RHS_U, 0, sizeof(double) * mesh->nElements);
    memset(RHS_V, 0, sizeof(double) * mesh->nElements);
    memset(RHS_P, 0, sizeof(double) * mesh->nElements);

    double convergence = 1.0;
    long int iterations = 0;

    int row, col;
    double alpha_u = 0.7;
    double alpha_p = 0.3;
    double rU, rV, rM;
    // mesh->maxIter
    while(convergence > mesh->conv && iterations < mesh->maxIter)
    {
        // semi-implicitly update the velocities
        DiscretizeVelocity(mesh, matInfo, u, v, P, CoeffU, CoeffV, RHS_U, RHS_V);
        rU = momentumResidual(mesh, matInfo, CoeffU, RHS_U, u);
        rV = momentumResidual(mesh, matInfo, CoeffV, RHS_V, v);
        // debugDisc(mesh, CoeffU, RHS_U);
        // set velocities to zeros and solve
        memcpy(uc, u, sizeof(double) * mesh->nElements);
        memcpy(vc, v, sizeof(double) * mesh->nElements);
        // apply relaxation before solving
        for(int k = 0; k < mesh->nElements; k++)
        {
            double aU = CoeffU[k*5 + 0];
            double aV = CoeffV[k*5 + 0];
            CoeffU[k*5 + 0] = aU / alpha_u;
            CoeffV[k*5 + 0] = aV / alpha_u;
            RHS_U[k] += (1.0 - alpha_u)/alpha_u*u[k]*aU;
            RHS_V[k] += (1.0 - alpha_u)/alpha_u*v[k]*aV;
        }
        SolveU(opts, mesh, uc, vc, CoeffU, CoeffV, RHS_U, RHS_V);
        // implicit pressure correction
        PressureCorrectionEquations(mesh, matInfo, uc, vc, CoeffU, CoeffV, P, CoeffP, RHS_P);
        rM = massResidual(mesh, matInfo, RHS_P);
        memset(Pprime, 0, sizeof(double) * mesh->nElements);
        SolveP(opts, mesh, Pprime, CoeffP, RHS_P);
        // debugDisc(mesh, CoeffP, RHS_P);
        // Correct U and P explicitly
        for(int i = 0; i < mesh->nElements; i++)
        {
            row = i / mesh->nX;
            col = i - row * mesh->nX;
            Pc[i] = P[i] + alpha_p * Pprime[i];
            if(row == mesh->nY/2 && col == mesh->nX/2)
            {
                Pc[i] = 0;
                P[i] = 0;
                Pprime[i] = 0;
            }
        }
        // correct u and v
        correctUV(mesh, matInfo, uc, u, vc, v, CoeffU, CoeffV, Pprime);

        // assess convergence
        convergence = std::max({rU, rV, rM});

        // re-assign u and v and P

        memcpy(uc, u, mesh->nElements * sizeof(double));
        memcpy(vc, v, mesh->nElements * sizeof(double));
        memcpy(P, Pc, mesh->nElements * sizeof(double));

        // iter count and print
        iterations++;

        if(opts->verbose == 1)
        {
            printf("rU = %1.3e, rV = %1.3e, rM = %1.3e, Iter = %ld\n", rU, rV, rM, iterations);
        }
    }

    // save flow field if we are done
    saveField(opts, mesh, u, v, P);

    if(matInfo->Benchmark == 1)
    {
        LidBenchmark(mesh, matInfo, u, v);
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

    matProp_Simple matInfo{};
    meshInfo mesh{};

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
