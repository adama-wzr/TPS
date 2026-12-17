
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
    memset(f, 0, sizeof(real) * f->n);

    return;
}


void fieldCopy(Field *dst, const Field *src)
{
    memcpy(dst, src, sizeof(real) * src->n);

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
    free(m->rhs);

    return;
}
