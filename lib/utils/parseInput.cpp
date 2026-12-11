#include "parseInput.hpp"

int parseGeneralInput(options *opts)
{
    std::string filename = "general_input.txt";
    if (FILE *TEST = fopen(filename.c_str(), "r"))
    {
        fclose(TEST);
    }
    else
        return 1;
    
    // try to read input file
    std::ifstream myFile(filename);
    std::string fileText;
    
    // set defaults
    opts->numThreads = 1;
    opts->nD = 2;
    opts->verbose = 1;
    opts->debug = 0;

    // static allocation for reading stuff
    double tempD;
    char tempC[1000];
    char tempFilename[1000];

    // allocate some name for the file name
    opts->outputFilename = (char *)malloc(sizeof(char) * 1000);

    while(std::getline(myFile, fileText))
    {
        sscanf(fileText.c_str(), "%s %lf", tempC, &tempD);
        if (strcmp(tempC, "nD:") == 0)
        {
            opts->nD = (int)tempD;
        }
        else if (strcmp(tempC, "Model:") == 0)
        {
            opts->modelType = (int)tempD;
        }
        else if (strcmp(tempC, "mesh:") == 0)
        {
            opts->mesh = (int)tempD;
        }
        else if (strcmp(tempC, "nX:") == 0)
        {
            opts->nX = (int)tempD;
        }
        else if (strcmp(tempC, "nY:") == 0)
        {
            opts->nY = (int)tempD;
        }
        else if (strcmp(tempC, "nZ:") == 0)
        {
            opts->nZ = (int)tempD;
        }
        else if (strcmp(tempC, "nThreads:") == 0)
        {
            opts->numThreads = (int)tempD;
        }
        else if (strcmp(tempC, "verbose:") == 0)
        {
            opts->verbose = (int)tempD;
        }
        else if (strcmp(tempC, "debug:") == 0)
        {
            opts->debug = (int)tempD;
        }
        else if(strcmp(tempC, "OutputName:") == 0)
        {
            sscanf(fileText.c_str(), "%s %s", tempC, tempFilename);
            strcpy(opts->outputFilename, tempFilename);
        }
    }

    return 0;
}
