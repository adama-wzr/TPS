#ifndef _CORE
#define _CORE

typedef struct 
{
    // general user options
    // not all are required by every model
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
    float density;
    float viscosity;
    float U_wall;
    // Other
    float Re;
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
    float dx;
    float dy;
    float dz;
    // convergence params
    long int maxIter;
    float conv;
}meshInfo;

// Create list of models

typedef int (*model_ptr)(options*);

#endif
