#ifndef FILE_SWAPS_HPP
#define FILE_SWAPS_HPP

#include <iostream>
#include <fstream>

void swapRowsInFile(const std::string& filename, int nRows, int nCols, int i, int j)
{
    std::fstream file(filename, std::ios::in | std::ios::out | std::ios::binary);
    if (!file.is_open())
    {
        std::cerr << "fail to open the file" << std::endl;
        return;
    }


    for (int col = 0; col < nCols; col++)
    {
        std::streampos pos_i = (col * nRows + i) * sizeof(double);
        std::streampos pos_j = (col * nRows + j) * sizeof(double);
        file.seekg(pos_i);
        std::vector<double> row_i(nCols);
        file.read(reinterpret_cast<char*>(row_i.data()), sizeof(double) * nCols);

        file.seekg(pos_j);
        std::vector<double> row_j(nCols);
        file.read(reinterpret_cast<char*>(row_j.data()), sizeof(double) * nCols);

        file.seekp(pos_i);
        file.write(reinterpret_cast<char*>(row_j.data()), sizeof(double) * nCols);

        file.seekp(pos_j);
        file.write(reinterpret_cast<char*>(row_i.data()), sizeof(double) * nCols);    
    }
    file.close();
    
}

void swapColsInFile(const std::string& filename, int nRows, int nCols, int i, int j)
{
    std::fstream file(filename, std::ios::in | std::ios::out | std::ios::binary);
    if(file.is_open())
    {
        std::cerr << "fail to open the file" << std::endl;
        return;
    }

    std::vector<double> data(nRows * nCols);
    file.seekg(0);
    file.read(reinterpret_cast<char*>(data.data()), sizeof(double) * nRows * nCols);

    for (int r = 0; r < nRows; ++r) {
        double temp = data[r * nCols + i];
        data[r * nCols + i] = data[r * nCols + j];
        data[r * nCols + j] = temp;
    }

    file.seekp(0);
    file.write(reinterpret_cast<char*>(data.data()), sizeof(double) * nRows * nCols);
}

#endif