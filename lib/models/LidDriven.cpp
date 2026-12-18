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

double momentumResidual(meshInfo *mesh, matProp_Simple *matInfo, Disc2D *A, double *u)
{
    real *Coeff = A->coeff;
    real *RHS = A->rhs;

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

double massResidual(Grid2D *g, matProp_Simple *matInfo, double *RHS_P)
{
    double residual = 0.0;

    for(int i = 0; i < g->nElements; i++)
    {
        residual += std::fabs(RHS_P[i]);
    }

    residual = residual/(matInfo->density * matInfo->U_wall * g->dx * g->nX);

    return residual;
}


/*
 *
 *
 *      Face Gradients
 *
 *
 * */

void PressureGradients2D(const Grid2D *g, const real *P, real *gx, real *gy)
{
    // strategy: if nb doesn't exist, apply current idx to neighbor
    // This strategy has deep implications to the solution: it assumes
    // no pressure gradient at the wall cell, which might not physically
    // always hold true.

#pragma omp parallel for
    for(int row = 0; row < g->nY; row++)
    {
        int rN = (row > 0) ? row - 1 : row;
        int rS = (row < g->nY - 1) ? row + 1 : row;

        for(int col = 0; col < g->nX; col++)
        {
            int cW = (col > 0) ? col - 1 : col;
            int cE = (col < g->nX - 1) ? col + 1 : col;
            long i = gridIdx(g, col, row);
            gx[i] = P[gridIdx(g, cW, row)] - P[gridIdx(g, cE, row)];
            gy[i] = P[gridIdx(g, col, rS)] - P[gridIdx(g, col, rN)];
        }
    }
    return;
}

void ComputeConvectiveFlux2D(const Grid2D *g, const matProp_Simple *matPrp, const real *u, const real *v, FaceData2D *f)
{

#pragma omp parallel for
    for(int row = 0; row < g->nY; row++)
    {
        for(int col = 1; col < g->nX; col++)
        {
            // interior vertical faces only
            long A = gridIdx(g, col-1, row);
            long B = gridIdx(g, col, row);

            f->Cx[faceW(g, col, row)] = matPrp->density * 0.5 * (u[A] + u[B]) * g->dy;

        }
    }

#pragma omp parallel for
    for(int row = 1; row < g->nY; row++)
    {
        for(int col = 0; col < g->nX; col++)
        {
            long A = gridIdx(g, col, row);
            long B = gridIdx(g, col, row - 1);
            f->Cy[faceN(g, col, row)] = matPrp->density * 0.5 * (v[A] + v[B]) * g->dx;
        }
    }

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


void correctUV(Grid2D *mesh, matProp_Simple *matInfo, double *uc, double *u, double *vc, double *v, double *coeffu, double *coeffv, double *P)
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

void DiscretizeVelocity(const Grid2D *g, matProp_Simple *matInfo, double *u, double *v,
        double *p, Disc2D *Au, Disc2D *Av, const FaceData2D *F, const real *gx, const real *gy)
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

    real *coeffu = Au->coeff;
    real *coeffv = Av->coeff;

    real *rhs_u = Au->rhs;
    real *rhs_v = Av->rhs;

    // zero coefficient matrices to make sure we are starting fresh
    memset(coeffu, 0, sizeof(double) * 5 * g->nElements);
    memset(coeffv, 0, sizeof(double) * 5 * g->nElements);

    memset(rhs_u, 0, sizeof(double) * g->nElements);
    memset(rhs_v, 0, sizeof(double) * g->nElements);

    int row, col;
    double fw, fe, fs, fn, dw, de, ds,dn;
    double aw, ae, as, an, ap;
    double deltaF;
    for (int index = 0; index < g->nElements; index++)
    {
        row = index / g->nX;
        col = index - row * g->nX;

        if(col == 0)
        {
            // West is a wall
            fw = 0;
            dw = matInfo->viscosity*(2*g->dy)/g->dx;
            // East Exists
            fe = matInfo->density * (u[index] + u[index + 1])/2.0 * g->dy; 
            de = matInfo->viscosity * g->dy/g->dx;
        }
        else if (col == g->nX - 1)
        {
            // West exists
            fw = matInfo->density * (u[index] + u[index - 1])/2.0 * g->dy;
            dw = matInfo->viscosity * g->dy/g->dx;
            // East wall
            fe = 0;
            de = matInfo->viscosity * (2*g->dy)/g->dx;
        }
        else
        {
            // West exists
            fw = matInfo->density * (u[index] + u[index - 1])/2.0 * g->dy;
            dw = matInfo->viscosity * g->dy/g->dx;
            // East Exists
            fe = matInfo->density * (u[index] + u[index + 1])/2.0 * g->dy; 
            de = matInfo->viscosity * g->dy/g->dx;
        }

        // get north-south coefficients
        if(row == 0)
        {
            // no North
            fn = 0;
            dn = matInfo->viscosity * (g->dx * 2)/g->dy;
            // South
            fs = matInfo->density *(v[index] + v[index + g->nX])/2.0 * g->dx;
            ds = matInfo->viscosity * g->dx/g->dy;
            // Add lid velocity contribution
            rhs_u[index] += matInfo->U_wall * matInfo->viscosity * g->dx * 2/g->dy;
        }
        else if(row == g->nY - 1)
        {
            // North
            fn = matInfo->density * (v[index] + v[index - g->nX])/2.0 * g->dx;
            dn = matInfo->viscosity * g->dx/g->dy;
            // no South
            fs = 0;
            ds = matInfo->viscosity * 2 * g->dx/g->dy;
        }
        else
        {
            // North
            fn = matInfo->density * (v[index] + v[index - g->nX])/2.0 * g->dx;
            dn = matInfo->viscosity * g->dx/g->dy;
            // South
            fs = matInfo->density * (v[index] + v[index + g->nX])/2.0 * g->dx;
            ds = matInfo->viscosity * g->dx/g->dy;
        }

        // convective fluxes and pressure gradients
        fw = F->Cx[faceW(g, col, row)];
        fe = F->Cx[faceE(g, col, row)];
        fn = F->Cy[faceN(g, col, row)];
        fs = F->Cy[faceS(g, col, row)];
        rhs_u[index] += gx[index] * g->dy / 2.0;
        rhs_v[index] += gy[index] * g->dx / 2.0;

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
        else if(col == g->nX - 1)
        {
            coeffu[index*5 + 2] = 0;
            coeffv[index*5 + 2] = 0;
        }
        if(row == 0)
        {
            coeffu[index*5 + 4] = 0;
            coeffv[index*5 + 4] = 0;
        }
        else if(row == g->nY - 1)
        {
            coeffu[index*5 + 3] = 0;
            coeffv[index*5 + 3] = 0;
        }
    }

    return;
}


void PressureCorrectionEquations(Grid2D *g, matProp_Simple *matInfo, double *u, double *v, Disc2D *Au, Disc2D *Av, double *P, Disc2D *Ap)
{
    real *CoeffU = Au->coeff;
    real *CoeffV = Av->coeff;
    real *CoeffP = Ap->coeff;

    real *RHS_P = Ap->rhs;

    // set things to zero to start fresh
    memset(CoeffP, 0, sizeof(double) * 5 * g->nElements);
    memset(RHS_P, 0, sizeof(double) * g->nElements);
    int row, col;

    double dp_u, de_u, dw_u, dp_v, dn_v, ds_v;
    double aE, aW, aP, aS, aN, bP;
    double ue, uw, vs, vn;
    for(int i = 0; i < g->nElements; i++)
    {
        row = i / g->nX;
        col = i - row * g->nX;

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
            dp_u = g->dy / CoeffU[i*5 + 0];
            de_u = g->dy / CoeffU[(i+1)*5 + 0];
            // no contribution from West
            aW = 0;
            // East
            aE = matInfo->density * g->dy * g->dy * 0.5 *(1.0/CoeffU[(i+1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aE;
            ue = (u[i] + u[i+1])/2.0 + 1.0/2.0*(dp_u + de_u)*(P[i] - P[i+1]) - 
                1.0/4.0*dp_u*(P[i]-P[i+1]) - 1.0/4.0*de_u*(P[i] - P[i+2]);
            bP += matInfo->density*ue*g->dy;
        }
        else if(col == 1)
        {
            dp_u = g->dy / CoeffU[i*5 + 0];
            de_u = g->dy / CoeffU[(i+1)*5 + 0];
            dw_u = g->dy / CoeffU[(i-1)*5 + 0];
            // West contribution
            aW = matInfo->density * g->dy * g->dy *0.5* (1.0/CoeffU[(i-1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aW;
            uw = (u[i] + u[i-1])/2.0 +  1.0/2.0*(dw_u + dp_u)*(P[i-1] - P[i]) - 
                1.0/4.0*dw_u*(P[i-1] - P[i]) - 1.0/4.0*dp_u *(P[i-1] - P[i+1]);
            bP += -matInfo->density*uw*g->dy;
            // East contribution
            aE = matInfo->density * g->dy * g->dy * 0.5 *(1.0/CoeffU[(i+1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aE;
            ue = (u[i] + u[i+1])/2.0 + 1.0/2.0*(de_u + dp_u)*(P[i] - P[i+1]) - 
                1.0/4.0*dp_u*(P[i-1] - P[i+1]) - 1.0/4.0*de_u*(P[i] - P[i+2]);
            bP += matInfo->density*ue*g->dy;
        }
        else if(col == g->nX - 2)
        {
            dp_u = g->dy / CoeffU[i*5 + 0];
            de_u = g->dy / CoeffU[(i+1)*5 + 0];
            dw_u = g->dy / CoeffU[(i-1)*5 + 0];
            // West contribution
            uw = (u[i] + u[i-1])/2.0 +  1.0/2.0*(dw_u + dp_u)*(P[i-1] - P[i]) - 
                1.0/4.0*dw_u*(P[i-2] - P[i]) - 1.0/4.0*dp_u *(P[i-1] - P[i+1]);
            aW = matInfo->density * g->dy * g->dy *0.5* (1.0/CoeffU[(i-1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aW;
            bP += -matInfo->density * uw * g->dy;
            // East contribution
            aE = matInfo->density * g->dy * g->dy * 0.5 *(1.0/CoeffU[(i+1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aE;
            ue = (u[i] + u[i+1])/2.0 + 1.0/2.0*(de_u + dp_u)*(P[i] - P[i+1]) - 
                1.0/4.0*dp_u*(P[i-1] - P[i+1]) - 1.0/4.0*de_u*(P[i] - P[i+1]);
            bP += matInfo->density*ue*g->dy;
        }
        else if(col == g->nX - 1)
        {
            dp_u = g->dy / CoeffU[i*5 + 0];
            dw_u = g->dy / CoeffU[(i-1)*5 + 0];
            // West contribution
            uw = (u[i] + u[i-1])/2.0 +  1.0/2.0*(dw_u + dp_u)*(P[i-1] - P[i]) - 
                1.0/4.0*dw_u*(P[i-2] - P[i]) - 1.0/4.0*dp_u *(P[i-1] - P[i]);
            aW = matInfo->density * g->dy * g->dy *0.5* (1.0/CoeffU[(i-1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aW;
            bP += -matInfo->density * uw * g->dy;
            // East contribution
            aE = 0;
        }
        else
        {
            dp_u = g->dy / CoeffU[i*5 + 0];
            de_u = g->dy / CoeffU[(i+1)*5 + 0];
            dw_u = g->dy / CoeffU[(i-1)*5 + 0];
            // West contribution
            uw = (u[i] + u[i-1])/2.0 +  1.0/2.0*(dw_u + dp_u)*(P[i-1] - P[i]) - 
                1.0/4.0*dw_u*(P[i-2] - P[i]) - 1.0/4.0*dp_u *(P[i-1] - P[i+1]);
            aW = matInfo->density * g->dy * g->dy *0.5* (1.0/CoeffU[(i-1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aW;
            bP += -matInfo->density * uw * g->dy;
            // East contribution
            aE = matInfo->density * g->dy * g->dy * 0.5 *(1.0/CoeffU[(i+1)*5 + 0] + 1.0/CoeffU[i*5 + 0]);
            aP += aE;
            ue = (u[i] + u[i+1])/2.0 + 1.0/2.0*(de_u + dp_u)*(P[i] - P[i+1]) - 
                1.0/4.0*dp_u*(P[i-1] - P[i+1]) - 1.0/4.0*de_u*(P[i] - P[i+2]);
            bP += matInfo->density*ue*g->dy;
        }

        // North and South contributions
        if(row == 0)
        {
            dp_v = g->dx / CoeffV[i*5 + 0];
            dn_v = 0;
            ds_v = g->dx / CoeffV[(i+g->nX)*5 + 0];
            // no North
            aN = 0;
            // South contribution
            vs = (v[i] + v[i+g->nX])/2.0 + 1.0/2.0*(dp_v + ds_v)*(P[i+g->nX] - P[i]) - 
                1.0/4.0*ds_v*(P[i+2*g->nX] - P[i]) - 1.0/4.0*dp_v*(P[i+g->nX] - P[i]);
            aS = matInfo->density * g->dx * g->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i+g->nX)*5 + 0]);
            aP += aS;
            bP += -matInfo->density * vs * g->dx;
        }
        else if(row == 1)
        {
            dp_v = g->dx / CoeffV[i*5 + 0];
            dn_v = g->dx / CoeffV[(i-g->nX)*5 + 0];
            ds_v = g->dx / CoeffV[(i+g->nX)*5 + 0];
            // North contribution
            vn = (v[i] + v[i - g->nX])/2.0 + 1.0/2.0*(dp_v + dn_v)*(P[i] - P[i-g->nX]) - 
                1.0/4.0*dp_v*(P[i+g->nX] - P[i-g->nX]) - 1.0/4.0*dn_v*(P[i] - P[i-g->nX]);
            aN = matInfo->density * g->dx * g->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i-g->nX)*5 + 0]);
            aP += aN;
            bP += matInfo->density * vn * g->dx;
            // South contribution
            vs = (v[i] + v[i+g->nX])/2.0 + 1.0/2.0*(dp_v + ds_v)*(P[i+g->nX] - P[i]) - 
                1.0/4.0*ds_v*(P[i+2*g->nX] - P[i]) - 1.0/4.0*dp_v*(P[i+g->nX] - P[i - g->nX]);
            aS = matInfo->density * g->dx * g->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i+g->nX)*5 + 0]);
            aP += aS;
            bP += -matInfo->density * vs * g->dx;
        }
        else if(row == g->nY - 2)
        {
            dp_v = g->dx / CoeffV[i*5 + 0];
            dn_v = g->dx / CoeffV[(i-g->nX)*5 + 0];
            ds_v = g->dx / CoeffV[(i+g->nX)*5 + 0];
            // North contribution
            vn = (v[i] + v[i - g->nX])/2.0 + 1.0/2.0*(dp_v + dn_v)*(P[i] - P[i-g->nX]) - 
                1.0/4.0*dp_v*(P[i+g->nX] - P[i-g->nX]) - 1.0/4.0*dn_v*(P[i] - P[i-2*g->nX]);
            aN = matInfo->density * g->dx * g->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i-g->nX)*5 + 0]);
            aP += aN;
            bP += matInfo->density * vn * g->dx;
            // South contribution
            vs = (v[i] + v[i+g->nX])/2.0 + 1.0/2.0*(dp_v + ds_v)*(P[i+g->nX] - P[i]) - 
                1.0/4.0*ds_v*(P[i+g->nX] - P[i]) - 1.0/4.0*dp_v*(P[i+g->nX] - P[i-g->nX]);
            aS = matInfo->density * g->dx * g->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i+g->nX)*5 + 0]);
            aP += aS;
            bP += -matInfo->density * vs * g->dx;
        }
        else if(row == g->nY - 1)
        {
            dp_v = g->dx / CoeffV[i*5 + 0];
            dn_v = g->dx / CoeffV[(i-g->nX)*5 + 0];
            // North contribution
            vn = (v[i] + v[i - g->nX])/2.0 + 1.0/2.0*(dp_v + dn_v)*(P[i] - P[i-g->nX]) - 
                1.0/4.0*dp_v*(P[i] - P[i-g->nX]) - 1.0/4.0*dn_v*(P[i] - P[i-2*g->nX]);
            aN = matInfo->density * g->dx * g->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i-g->nX)*5 + 0]);
            aP += aN;
            bP += matInfo->density * vn * g->dx;
            // South contribution
            aS = 0; 
        }
        else
        {
            dp_v = g->dx / CoeffV[i*5 + 0];
            dn_v = g->dx / CoeffV[(i-g->nX)*5 + 0];
            ds_v = g->dx / CoeffV[(i+g->nX)*5 + 0];
            // North contribution
            vn = (v[i] + v[i - g->nX])/2 + 1.0/2.0*(dp_v + dn_v)*(P[i] - P[i-g->nX]) - 
                1.0/4.0*dp_v*(P[i+g->nX] - P[i-g->nX]) - 1.0/4.0*dn_v*(P[i] - P[i-2*g->nX]);
            aN = matInfo->density * g->dx * g->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i-g->nX)*5 + 0]);
            aP += aN;
            bP += matInfo->density * vn * g->dx;
            // South contribution
            vs = (v[i] + v[i+g->nX])/2.0 + 1.0/2.0*(dp_v + ds_v)*(P[i+g->nX] - P[i]) - 
                1.0/4.0*ds_v*(P[i+2*g->nX] - P[i]) - 1.0/4.0*dp_v*(P[i+g->nX]-P[i-g->nX]);
            aS = matInfo->density * g->dx * g->dx*0.5*(1.0/CoeffV[i*5 + 0] + 1.0/CoeffV[(i+g->nX)*5 + 0]);
            aP += aS;
            bP += -matInfo->density * vs * g->dx;
        }

        // set coeff matrix and RHS
        CoeffP[i*5 + 0] = -aP;
        CoeffP[i*5 + 1] = aW;
        CoeffP[i*5 + 2] = aE;
        CoeffP[i*5 + 3] = aS;
        CoeffP[i*5 + 4] = aN;

        RHS_P[i] = bP;

        if(row == g->nY/2 && col == g->nX/2)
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
    Grid2D g;

    GridInit(&g, mesh);

    Field fu = fieldCreate(g.nElements, "u");
    Field fv = fieldCreate(g.nElements, "v");
    Field fP = fieldCreate(g.nElements, "P");

    Field fuc = fieldCreate(g.nElements, "uc");
    Field fvc = fieldCreate(g.nElements, "vc");
    Field fPc = fieldCreate(g.nElements, "Pc");
    Field fPprime = fieldCreate(g.nElements, "Pprime");

    Disc2D Au = discCreate(&g);
    Disc2D Av = discCreate(&g);
    Disc2D Ap = discCreate(&g);

    FaceData2D FD = faceCreate(&g);

    // field data for face gradients

    Field fgx = fieldCreate(g.nElements, "gx");     // dP/dx
    Field fgy = fieldCreate(g.nElements, "gy");     // dP/dy
    Field fgxp = fieldCreate(g.nElements, "gxp");   // dP'/dx
    Field fgyp = fieldCreate(g.nElements, "gyp");   // dP'/dy
    Field fdU = fieldCreate(g.nElements, "dU");     // dy/ap_u
    Field fdV = fieldCreate(g.nElements, "dV");     // dx/ap_v

    // temp - the following will be deleted soon
    real *u = fu.data;
    real *v = fv.data;
    real *P = fP.data;

    real *uc = fuc.data;
    real *vc = fvc.data;
    real *Pc = fPc.data;
    real *Pprime = fPprime.data;

    double convergence = 1.0;
    long int iterations = 0;

    int row, col;
    double alpha_u = 0.7;
    double alpha_p = 0.3;
    double rU, rV, rM;
    // mesh->maxIter
    while(convergence > mesh->conv && iterations < mesh->maxIter)
    {
        PressureGradients2D(&g, P, fgx.data, fgy.data);
        ComputeConvectiveFlux2D(&g, matInfo, u, v, &FD);
        // semi-implicitly update the velocities
        DiscretizeVelocity(&g, matInfo, u, v, P, &Au, &Av, &FD, fgx.data, fgy.data);
        rU = momentumResidual(mesh, matInfo, &Au, u);
        rV = momentumResidual(mesh, matInfo, &Av, v);
        // debugDisc(mesh, CoeffU, RHS_U);
        // set velocities to zeros and solve
        memcpy(uc, u, sizeof(double) * g.nElements);
        memcpy(vc, v, sizeof(double) * g.nElements);
        // apply relaxation before solving
        for(int k = 0; k < g.nElements; k++)
        {
            double aU = Au.coeff[k*5 + 0];
            double aV = Av.coeff[k*5 + 0];
            Au.coeff[k*5 + 0] = aU / alpha_u;
            Av.coeff[k*5 + 0] = aV / alpha_u;
            Au.rhs[k] += (1.0 - alpha_u)/alpha_u*u[k]*aU;
            Av.rhs[k] += (1.0 - alpha_u)/alpha_u*v[k]*aV;
        }
        SolveU(opts, mesh, uc, vc, &Au, &Av);
        // implicit pressure correction
        PressureCorrectionEquations(&g, matInfo, uc, vc, &Au, &Av, P, &Ap);
        rM = massResidual(&g, matInfo, Ap.rhs);
        memset(Pprime, 0, sizeof(double) * g.nElements);
        SolveP(opts, mesh, Pprime, &Ap);
        // debugDisc(mesh, CoeffP, RHS_P);
        // Correct U and P explicitly
        for(int i = 0; i < g.nElements; i++)
        {
            row = i / g.nX;
            col = i - row * g.nX;
            Pc[i] = P[i] + alpha_p * Pprime[i];
            if(row == g.nY/2 && col == g.nX/2)
            {
                Pc[i] = 0;
                P[i] = 0;
                Pprime[i] = 0;
            }
        }
        // correct u and v
        correctUV(&g, matInfo, uc, u, vc, v, Au.coeff, Av.coeff, Pprime);

        // assess convergence
        convergence = std::max({rU, rV, rM});

        // re-assign u and v and P

        memcpy(uc, u, g.nElements * sizeof(double));
        memcpy(vc, v, g.nElements * sizeof(double));
        memcpy(P, Pc, g.nElements * sizeof(double));

        // iter count and print
        iterations++;

        if(opts->verbose == 1)
        {
            printf("rU = %1.3e, rV = %1.3e, rM = %1.3e, Iter = %ld\n", rU, rV, rM, iterations);
        }
    }

    // save flow field if we are done
    saveField2D(opts, mesh, u, v, P);

    if(matInfo->Benchmark == 1)
    {
        LidBenchmark(mesh, matInfo, u, v);
    }

    fieldFree(&fu);
    fieldFree(&fv);
    fieldFree(&fP);

    fieldFree(&fuc);
    fieldFree(&fvc);
    fieldFree(&fPc);

    fieldFree(&fPprime);

    discFree(&Au);
    discFree(&Av);
    discFree(&Ap);

    fieldFree(&fgx);
    fieldFree(&fgy);
    fieldFree(&fgxp);
    fieldFree(&fgyp);
    fieldFree(&fdU);
    fieldFree(&fdV);

    faceFree(&FD);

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
