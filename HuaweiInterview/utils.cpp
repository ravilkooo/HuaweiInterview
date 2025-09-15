#include "utils.h"

char my_xor(const char* p, int n)
{
    char result = 0;
    for (int i = 0; i < n; ++i)
        result ^= p[i];
    return result;
}

char my_xor_pointer(const char* p, int n)
{
    char result = 0;
    const char* end = p + n;
    while (p < end)
    {
        result ^= *p++;
    }
    return result;
}


double polyeval(const double* a, int n, double x)
{
    double result = 0;
    for (int i = n; i >= 0; --i)
    {
        result = result * x + a[i];
    }
    return result;
}


void mul(const double* A, const double* b, double* x, int n)
{
    for (int i = 0; i < n; ++i)
    {
        double sum = 0.0;
        const double* row = A + i * n;
        for (int j = 0; j < n; ++j)
        {
            sum += row[j] * b[j];
        }
        x[i] = sum;
    }
}

void forward_substitution(const double* L, const double* b, double* x, int n)
{
    for (int i = 0; i < n; ++i)
    {
        double sum = 0.0;
        const double* row = L + i * n;
        for (int j = 0; j < i; ++j)
        {
            sum += row[j] * x[j];
        }
        x[i] = (b[i] - sum) / row[i];
    }
}
