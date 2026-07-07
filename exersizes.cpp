#include <iostream>
#include "Functional.hpp"

template <typename T>
class Factorial
{
    public:
    static T factorial(T n)
    {
        if (n == 0) return 1;
        if (n == 1) return n;
        if (n > 1) return n * factorial(n-1);
    }
};

template <>
class Factorial<int>
{
    public:
    static int factorial(int n)
    {
        if (n == 0) return 1;
        if (n == 1) return n;
        if (n > 1) return n * factorial(n-1);
    }
};

template <>
class Factorial<double>
{
    public:
    static double factorial(double n)
    {
        if (n == 0) return 1;
        if (n == 1) return n;
        if (n > 1) return n * factorial(n-1);
    }
};

template <>
class Factorial<size_t>
{
    public:
    static size_t factorial(size_t n)
    {
        if (n == 0) return 1;
        if (n == 1) return n;
        if (n > 1) return n * factorial(n-1);
    }
};

int main()
{
    int n; std::cin >> n;
    int result = Factorial<int>::factorial(n);
    std::cout << result << std::endl;

    int max = 0;
    int* a = new int[5] {1, 3, 2, 4};
    for (int i = 0; i < 5; i++)
        if (max < a[i]) max = a[i];
    std::cout << max << std::endl;
	return 0;
}

// НАПИСАТЬ КЛАСС FACTORIAL ЧЕРЕЗ СПЕЦИФИКАЦИЮ ШАБЛОНА!!!
// ЧТО-ТО НА UNION!!!