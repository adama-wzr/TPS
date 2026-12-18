#ifndef _CORE
#define _CORE

#include <cstddef>
#include <cstring>
#include <cstdlib>
#include <cstdio>

typedef double real;

typedef struct
{
    // general user options
    int modelType;
    int nD;
    int numThreads;
    int mesh;
    int verbose;
    int debug;
    int nX;
    int nY;
    int nZ;
    char *outputFilename;
}options;


typedef struct
{
    // material properties
    // as entered by user
    real density;
    real viscosity;
    real U_wall;
    // Other
    real Re;
    int Benchmark;
}matProp_Simple;


typedef struct
{
    // mesh dims.
    int nX;
    int nY;
    int nZ;
    long int nElements;
    // dx's
    real dx;
    real dy;
    real dz;
    // convergence params
    long int maxIter;
    real conv;
}meshInfo;

typedef struct
{
    int nX, nY;
    long nElements;
    real dx, dy;
    real Lx, Ly;
} Grid2D;

typedef struct
{
    real *data;
    long n;
    char name[16];
} Field;

typedef struct
{
    const Grid2D *grid;
    real *coeff;
    real *rhs;
} Disc2D;

typedef struct
{
    real *Cx, *Cy;  // convective mass flux
    real *Fx, *Fy;  // Rhie and Chow mass flux
    real *Dx, *Dy;  // pressure-correction coefficients
}FaceData2D;


// Function headers for memory-related tasks

Field fieldCreate(long n, const char *name);

void fieldFree(Field *f);

void fieldZero(Field *f);

void fieldCopy(Field *dst, const Field *src);

Disc2D discCreate(const Grid2D *g);

void discFree(Disc2D *m);

void discZero(Disc2D *m, const Grid2D *g);

void GridInit(Grid2D *g, meshInfo *mesh);

FaceData2D faceCreate(const Grid2D *g);

void faceFree(FaceData2D *f);

// Grid-related inlines

static inline long gridIdx(const Grid2D *g, int col, int row){return (long)row*g->nX + col;}

static inline real gridX(const Grid2D *g, int col){return (col+0.5)*g->dx;}

static inline real gridY(const Grid2D *g, int row){return g->Ly - (row + 0.5)*g->dy;}

// Face-related inlines

static inline long faceW(const Grid2D *g, int col, int row){return (long)row*(g->nX+1) + col;}

static inline long faceE(const Grid2D *g, int col, int row){return (long)row*(g->nX+1) + col + 1;}

static inline long faceN(const Grid2D *g, int col, int row){return (long)row*g->nX + col;}

static inline long faceS(const Grid2D *g, int col, int row){return (long)(row+1)*g->nX + col;}


// Create list of models

typedef int (*model_ptr)(options*);


#endif
