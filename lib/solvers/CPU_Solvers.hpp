#ifndef _CPU
#define _CPU


#include "ImportAll_core.h"
#include <cmath>
#include <stdio.h>
#include <omp.h>
#include <iostream>
#include <string.h>


void pGS_2D(meshInfo *mesh, double *CoeffU, double *RHS_U, double *uc);

void SolveU(options *opts, meshInfo *mesh, double *uc, double *vc, Disc2D *Au, Disc2D *Av);

void SolveP(options *opts, meshInfo *mesh, double *P, Disc2D *Ap);


#endif
