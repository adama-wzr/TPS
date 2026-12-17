#ifndef _UTILS
#define _UTILS

#include <cmath>
#include <filesystem>
#include <fstream>

double interp1D(int n, double *xs, double *fs, double xq);

int readGhiaTable(const std::filesystem::path &filename, int Re, int nPts, double *coord, double *vel);


#endif
