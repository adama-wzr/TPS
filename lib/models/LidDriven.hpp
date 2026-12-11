#ifndef _LID
#define _LID

#include "ImportAll_core.h"
#include <stdio.h>
#include <iostream>
#include <fstream>
#include <string>
#include <string.h>
#include <cmath>
#include <omp.h>
#include <algorithm>

int LidDriven(options *opts);

int FlowOverStep(options *opts);

int LidDriven2D(options *opts, matProp_Simple *matInfo, meshInfo *mesh);

#endif
