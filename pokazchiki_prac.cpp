#include <iostream>

int largest(int* a, int* b)
{
    if (*a > *b)
        return *a;
    return *b;
}

void swap(int* a, int* b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sum_product(const int* arr, int size, long long* sum, long long* product)
{
    *sum = 0;
    *product = 1;

    for (int i = 0; i < size; i++)
    {
        *sum += *(arr + i);
        *product *= *(arr + i);
    }
}

void count_numbers(const int* arr, int size, int* negative, int* positive, int* zeros)
{
    *negative = 0;
    *positive = 0;
    *zeros = 0;

    for (int i = 0; i < size; i++)
    {
        if (*(arr + i) < 0)
            (*negative)++;
        else if (*(arr + i) > 0)
            (*positive)++;
        else
            (*zeros)++;
    }
}

const int* find_fragment(const int* a, int size_a, const int* b, int size_b)
{
    if (size_b == 0)
        return a;

    for (int i = 0; i <= size_a - size_b; i++)
    {
        int j = 0;
        while (j < size_b && *(a + i + j) == *(b + j))
            j++;

        if (j == size_b)
            return a + i;
    }

    return 0;
}

int main()
{
    int x, y;
    std::cout << "enter two numbers: ";
    if (!(std::cin >> x >> y))
        return 0;

    std::cout << "largest: " << largest(&x, &y) << '\n';
    swap(&x, &y);
    std::cout << "after swap: " << x << ' ' << y << '\n';

    int a[] = {2, -3, 0, 4, 5};
    int b[] = {4, 5};
    int size_a = sizeof(a) / sizeof(a[0]);
    int size_b = sizeof(b) / sizeof(b[0]);

    long long sum, product;
    sum_product(a, size_a, &sum, &product);
    std::cout << "sum: " << sum << '\n';
    std::cout << "product: " << product << '\n';

    int negative, positive, zeros;
    count_numbers(a, size_a, &negative, &positive, &zeros);
    std::cout << "negative: " << negative << '\n';
    std::cout << "positive: " << positive << '\n';
    std::cout << "zeros: " << zeros << '\n';

    const int* found = find_fragment(a, size_a, b, size_b);
    if (found)
        std::cout << "fragment index: " << found - a << '\n';
    else
        std::cout << "fragment not found\n";
}
