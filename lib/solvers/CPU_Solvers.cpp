
#include "CPU_Solvers.hpp"


// Legacy Solvers from Lid2D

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

void SolveU(options *opts, meshInfo *mesh, double *uc, double *vc, Disc2D *Au, Disc2D *Av)
{
    real *coeffu = Au->coeff;
    real *RHS_U = Au->rhs;

    real *coeffv = Av->coeff;
    real *RHS_V = Av->rhs;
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

void SolveP(options *opts, meshInfo *mesh, double *P, Disc2D *Ap)
{
    real *coeffp = Ap->coeff;
    real *RHS_P = Ap->rhs;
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
 *  Solvers:
 *
 * */
