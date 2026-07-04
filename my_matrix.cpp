#include "my_matrix.hpp"
#include <iostream>

int main()
{
    Matrix<int, 0> matrix;
    for (int i = 0; i < 10; ++i)
    {
        matrix[i][i] = i;
        matrix[i][9 - i] = 9 - i;
    }

    for (int i = 1; i <= 8; ++i)
    {
        for (int j = 1; j <= 8; ++j)
        {
            std::cout << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }

    std::cout << "All cells = " << matrix.size() << std::endl;
    for (auto it : matrix)
    {
        int x, y, value;
        std::tie(x, y, value) = it;
        std::cout << "[" << x << "][" << y << "] = " << value << std::endl;
    }

    return 0;
}