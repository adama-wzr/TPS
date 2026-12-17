
#include "utils.hpp"

double interp1D(int n, double *xs, double *fs, double xq)
{
    if(xq <= xs[0])
        return fs[0];

    for(int i = 1; i < n; i++)
    {
        if(xq <= xs[i])
            return fs[i-1] + (fs[i] - fs[i-1]) * (xq - xs[i-1]) / (xs[i] - xs[i-1]);
    }

    return fs[n-1];
}

int readGhiaTable(const std::filesystem::path &filename, int Re, int nPts, double *coord, double *vel)
{
    std::ifstream myFile(filename);
    if(!myFile.is_open())
    {
        printf("Could not open Ghia table %s\n", filename.string().c_str());
        return 1;
    }

    std::string line, field;
    char tag[32];
    snprintf(tag, sizeof(tag), "Re%d", Re);

    // header: find which column holds this Reynolds number
    if(!std::getline(myFile, line))
    {
        printf("Ghia table %s is empty\n", filename.string().c_str());
        return 1;
    }

    int col = -1;
    int c = 0;
    std::stringstream header(line);
    while(std::getline(header, field, ','))
    {
        // strip trailing \r in case of Windows line endings
        while(!field.empty() && (field.back() == '\r' || field.back() == ' '))
            field.pop_back();
        if(field == tag)
            col = c;
        c++;
    }

    if(col < 1)
    {
        printf("Column %s not found in %s\n", tag, filename.string().c_str());
        return 1;
    }

    // data rows
    int n = 0;
    while(n < nPts && std::getline(myFile, line))
    {
        if(line.empty() || line == "\r")
            continue;

        std::stringstream row(line);
        c = 0;
        bool gotCoord = false, gotVel = false;
        while(std::getline(row, field, ','))
        {
            if(c == 0)
            {
                coord[n] = (double)atof(field.c_str());
                gotCoord = true;
            }
            else if(c == col)
            {
                if(field.empty() || field == "\r")
                {
                    printf("Empty value in %s, row %d, column %s\n", filename.string().c_str(), n + 1, tag);
                    return 1;
                }
                vel[n] = (double)atof(field.c_str());
                gotVel = true;
            }
            c++;
        }

        if(!gotCoord || !gotVel)
        {
            printf("Short row %d in %s\n", n + 1, filename.string().c_str());
            return 1;
        }
        n++;
    }

    if(n != nPts)
    {
        printf("Expected %d rows in %s, found %d\n", nPts, filename.string().c_str(), n);
        return 1;
    }

    return 0;
}
