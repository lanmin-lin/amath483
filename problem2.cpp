#include <iostream>
#include <cmath>
#include <mpi.h>

double f(double x)
{
    return log(x) - (1 / 8) * pow(x, 2);
}

double riemann_sum(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; i++)
    {
        double x = a + i * h;
        sum += f(x);
    }
    sum *= h;
    return sum;
}

int main(int argc, char **argv)
{
    MPI_Init(&argc, &argv);
    
    int ip, np;
    MPI_Comm_rank(MPI_COMM_WORLD, &ip);
    MPI_Comm_size(MPI_COMM_WORLD, &np);

    // (a)
    double a = 1.0;
    double b = 6.0;
    int n = 1000000;

    double local_a = a + ip * (b - a) / np;
    double local_b = a + (ip + 1) * (b - a) / np;
    int local_n = n / np;

    double local_sum = riemann_sum(local_a, local_b, local_n);

    double global_sum;
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    if (ip == 0)
    {
        std::cout << "Result: " << a << " to " << b << " = " << global_sum << std::endl;
    }

    // (b)
    n = 1.e8;
    long double elapsed_time;
    elapsed_time = 0.L;
    auto start = MPI_Wtime();

    local_a = a + ip * (b - a) / np;
    local_b = a + (ip + 1) * (b - a) / np;
    local_n = n / np;

    local_sum = riemann_sum(local_a, local_b, local_n);

    MPI_Reduce(&local_sum, &global_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    
    if (ip == 0) {
        auto end = MPI_Wtime();
        auto duration = end - start;
        elapsed_time += duration;
        double efficiency = elapsed_time / np;
        freopen("output_problem2b.txt", "a", stdout);
        // std::cout << "Process: " << ip << std::endl;
        std::cout << "Efficiency: " << efficiency << std::endl;
    }

    // (c)
    for (int point = 10; point <= 1.e6; point *= 10) {
        // double length = riemann_sum(a, b, point);
        local_a = a + ip * (b - a) / np;
        local_b = a + (ip + 1) * (b - a) / np;
        local_n = point / np;

        local_sum = riemann_sum(local_a, local_b, local_n);
        double actual = 35/8 + log(6);
        double error = std::abs(local_sum - actual);

        freopen("output_problem2c.txt", "a", stdout);
        std::cout << "Partition Points: " << point << std::endl;
        std::cout << "Numeric Error: " << error << std::endl;
    }


    MPI_Finalize();
    return 0;
}