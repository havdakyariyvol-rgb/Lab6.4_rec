#include <iostream>
#include <iomanip>
#include <ctime>
#include <cmath>
#include <Windows.h>

using namespace std;

void Create(double* a, const int size, const double Low, const double High, int i);
void Print(double* a, const int size, int i);
double ProdEvenIndex(double* a, const int size, int i);
void FindZeros(double* a, const int size, int i, int& firstZero, int& lastZero);
double SumSlice(double* a, int i, int end);
double SumBetweenZeros(double* a, const int size, bool& foundTwoZeros);
void CollectPos(double* a, double* temp, const int size, int i, int& k);
void CollectNonPos(double* a, double* temp, const int size, int i, int& k);
void CopyArray(double* a, double* temp, const int size, int i);
void TransformArray(double* a, const int size);

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    srand((unsigned)time(NULL));

    int n;
    cout << "Введіть кількість елементів масиву n: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Кількість елементів має бути додатною!" << endl;
        return 1;
    }

    double* a = new double[n];
    double Low = -10.0;
    double High = 10.0;

    Create(a, n, Low, High, 0);
    cout << "Сформований масив:" << endl;
    Print(a, n, 0);

    double prod = ProdEvenIndex(a, n, 0);
    cout << "1.1. Добуток елементів з парними номерами (0, 2, 4, ...): " << prod << endl;

    bool foundTwoZeros = false;
    double sumZeros = SumBetweenZeros(a, n, foundTwoZeros);
    if (foundTwoZeros)
        cout << "1.2. Сума елементів між першим і останнім нульовими елементами: " << sumZeros << endl;
    else
        cout << "1.2. У масиві менше двох нульових елементів (сума = 0)." << endl;

    TransformArray(a, n);
    cout << "2. Перетворений масив (спочатку додатні, потім решта):" << endl;
    Print(a, n, 0);

    delete[] a;
    return 0;
}

void Create(double* a, const int size, const double Low, const double High, int i)
{
    int steps = (int)((High - Low) * 2);
    a[i] = Low + (rand() % (steps + 1)) * 0.5;
    if (i < size - 1)
        Create(a, size, Low, High, i + 1);
}

void Print(double* a, const int size, int i)
{
    if (i == 0)
        cout << fixed << setprecision(1);
    cout << setw(7) << a[i];
    if (i < size - 1)
        Print(a, size, i + 1);
    else
        cout << endl;
}

double ProdEvenIndex(double* a, const int size, int i)
{
    if (i >= size)
        return 1.0;
    return a[i] * ProdEvenIndex(a, size, i + 2);
}

void FindZeros(double* a, const int size, int i, int& firstZero, int& lastZero)
{
    if (i >= size)
        return;
    const double eps = 1e-9;
    if (fabs(a[i]) < eps)
    {
        if (firstZero == -1)
            firstZero = i;
        lastZero = i;
    }
    FindZeros(a, size, i + 1, firstZero, lastZero);
}

double SumSlice(double* a, int i, int end)
{
    if (i >= end)
        return 0.0;
    return a[i] + SumSlice(a, i + 1, end);
}

double SumBetweenZeros(double* a, const int size, bool& foundTwoZeros)
{
    int firstZero = -1;
    int lastZero = -1;
    FindZeros(a, size, 0, firstZero, lastZero);

    if (firstZero == -1 || firstZero == lastZero)
    {
        foundTwoZeros = false;
        return 0.0;
    }

    foundTwoZeros = true;
    return SumSlice(a, firstZero + 1, lastZero);
}

void CollectPos(double* a, double* temp, const int size, int i, int& k)
{
    if (i >= size)
        return;
    if (a[i] > 0.0)
        temp[k++] = a[i];
    CollectPos(a, temp, size, i + 1, k);
}

void CollectNonPos(double* a, double* temp, const int size, int i, int& k)
{
    if (i >= size)
        return;
    if (a[i] <= 0.0)
        temp[k++] = a[i];
    CollectNonPos(a, temp, size, i + 1, k);
}

void CopyArray(double* a, double* temp, const int size, int i)
{
    if (i >= size)
        return;
    a[i] = temp[i];
    CopyArray(a, temp, size, i + 1);
}

void TransformArray(double* a, const int size)
{
    double* temp = new double[size];
    int k = 0;
    CollectPos(a, temp, size, 0, k);
    CollectNonPos(a, temp, size, 0, k);
    CopyArray(a, temp, size, 0);
    delete[] temp;
}