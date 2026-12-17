#include "OutputFields.hpp"

void saveField2D(options *opts, meshInfo *mesh, double *u, double *v, double *P)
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
