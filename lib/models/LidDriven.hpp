#ifndef _LID
#define _LID

#include "ImportAll_core.h"
#include "Include_Solvers.hpp"
#include "utils.hpp"
#include "OutputFields.hpp"
#include <stdio.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <string>
#include <string.h>
#include <cmath>
#include <omp.h>
#include <algorithm>
#include <filesystem>


int LidDriven(options *opts);

int FlowOverStep(options *opts);

int LidDriven2D(options *opts, matProp_Simple *matInfo, meshInfo *mesh);

#endif
