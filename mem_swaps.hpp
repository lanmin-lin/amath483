#include <utility>
#include <iostream>
#include <vector>

void swapRows(std::vector<double> &matrix, int nRows, int nCols, int i, int j)
{
    if (i == j) {
        return;
    }
    for (int col = 0; col < nCols; col++) {
        double temp = matrix[col * nRows + i];
        matrix[col * nRows + i] = matrix[col * nRows + j];
        matrix[col * nRows + j] = temp;
    }
}

void swapCols(std::vector<double> &matrix, int nRows, int nCols, int i, int j) 
{
    if (i == j) {
        return;
    }
    for (int row = 0; row < nRows; ++row) {
        double temp = matrix[i * nRows + row];
        matrix[i * nRows + row] = matrix[j * nRows + row];
        matrix[j * nRows + row] = temp;
    }
}