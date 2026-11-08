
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
    options opts;
    std::string filename = "general_input.txt";

    if(parseGeneralInput(filename, &opts) == 1)
        return 1;

    // call model

    ModelCalls[opts.modelType](&opts);



    return 0;
}
