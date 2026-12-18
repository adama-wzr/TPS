
/*
 *  Welcome to TPS :)
 *
 *
 * Initial Commit: Sept. 26th, 2026
 * */

#include <parseInput.hpp>
#include <ImportAll_models.h>
#include <ImportAll_core.h>


int main (int argc, char *argv[]) {
    options opts{};

    if(parseGeneralInput(&opts) == 1)
        return 1;

    // call model

    ModelCalls[opts.modelType](&opts);

    // temp sanitize
    free(opts.outputFilename);

    return 0;
}
