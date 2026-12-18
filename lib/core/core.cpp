
#include "core.hpp"

Field fieldCreate(long n, const char *name)
{
    Field f;
    f.n = n;
    f.data = (real *)malloc(sizeof(real) * f.n);
    memset(f.data, 0, sizeof(real) * f.n);

    snprintf(f.name, sizeof(f.name), "%s", name);

    return f;
}


void fieldFree(Field *f)
{
    if (f->data == NULL)
        return;

    free(f->data);
    f->data = NULL;

    return;
}


void fieldZero(Field *f)
{
    memset(f->data, 0, sizeof(real) * f->n);

    return;
}


void fieldCopy(Field *dst, const Field *src)
{
    memcpy(dst->data, src->data, sizeof(real) * src->n);

    return;
}

Disc2D discCreate(const Grid2D *g)
{
    Disc2D m;

    m.grid = g;

    m.coeff = (real *)malloc(sizeof(real) * g->nElements * 5);
    m.rhs = (real *)malloc(sizeof(real) * g->nElements);

    // memset 
    memset(m.coeff, 0, sizeof(real) * g->nElements * 5);
    memset(m.rhs, 0, sizeof(real) * g->nElements);

    return m;
}

void discFree(Disc2D *m)
{
    free(m->coeff);
    m->coeff = NULL;

    free(m->rhs);
    m->rhs = NULL;

    return;
}

void discZero(Disc2D *m, const Grid2D *g)
{
    // memset 
    memset(m->coeff, 0, sizeof(real) * g->nElements * 5);
    memset(m->rhs, 0, sizeof(real) * g->nElements);

    return;
}


void GridInit(Grid2D *g, meshInfo *mesh)
{
    // temp function, I will just rename mesh later
    g->dx = mesh->dx;
    g->dy = mesh->dy;
    g->nX = mesh->nX;
    g->nY = mesh->nY;

    g->Lx = g->nX * g->dx;
    g->Ly = g->nY * g->dy;

    g->nElements = mesh->nElements;

    return;
}


FaceData2D faceCreate(const Grid2D *g)
{
    FaceData2D f;

    long nxf = (long)(g->nX + 1) * g->nY;    // vertical faces
    long nyf = (long)g->nX * (g->nY + 1);    // horizontal faces

    f.Cx = (real *)malloc(sizeof(real) * nxf);
    f.Fx = (real *)malloc(sizeof(real) * nxf);
    f.Dx = (real *)malloc(sizeof(real) * nxf);

    f.Cy = (real *)malloc(sizeof(real) * nyf);
    f.Fy = (real *)malloc(sizeof(real) * nyf);
    f.Dy = (real *)malloc(sizeof(real) * nyf);

    memset(f.Cx, 0, sizeof(real) * nxf);
    memset(f.Fx, 0, sizeof(real) * nxf);
    memset(f.Dx, 0, sizeof(real) * nxf);

    memset(f.Cy, 0, sizeof(real) * nyf);
    memset(f.Fy, 0, sizeof(real) * nyf);
    memset(f.Dy, 0, sizeof(real) * nyf);

    return f;
}

void faceFree(FaceData2D *f)
{
    free(f->Cx);
    free(f->Fx);
    free(f->Dx);
    free(f->Cy); 
    free(f->Fy); 
    free(f->Dy);

    f->Cx = f->Fx = f->Dx = f->Cy = f->Fy = f->Dy = NULL;

    return;
}
