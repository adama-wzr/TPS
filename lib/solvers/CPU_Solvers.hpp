#ifndef _CPU
#define _CPU


#include "ImportAll_core.h"
#include <cmath>
#include <stdio.h>
#include <omp.h>
#include <iostream>
#include <string.h>

void pGS_2D(meshInfo *mesh, double *CoeffU, double *RHS_U, double *uc);

void SolveU(options *opts, meshInfo *mesh, double *uc, double *vc, double *coeffu, double *coeffv, double *RHS_U, double *RHS_V);

void SolveP(options *opts, meshInfo *mesh, double *P, double *coeffp, double *RHS_P);



#endif
