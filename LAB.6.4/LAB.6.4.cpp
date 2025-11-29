#include <iostream>
using namespace std;

int* CreateArray(int n) {
    int* a = new int[n];
    for (int i = 0; i < n; i++) {
        cout << "a[" << i << "] = ";
        cin >> a[i];
    }
    return a;
}
void PrintArray(const int* a, int n) {
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
    cout << endl;
}

int MaxIndexRecursive(int* a, int n, int i = 0, int maxIdx = 0) {
    if (i == n) return maxIdx;
    if (a[i] > a[maxIdx]) maxIdx = i;
    return MaxIndexRecursive(a, n, i + 1, maxIdx);
}

int ProductBetweenZerosRecursive(int* a, int n, int i = 0, int zerosFound = 0, int product = 1) {
    if (i == n) return (zerosFound < 2 ? 0 : product);
    if (a[i] == 0) {
        zerosFound++;
        if (zerosFound == 2) return product;
        return ProductBetweenZerosRecursive(a, n, i + 1, zerosFound, product);
    }
    if (zerosFound == 1) product *= a[i];
    return ProductBetweenZerosRecursive(a, n, i + 1, zerosFound, product);
}

void RearrangeArrayRecursive(const int* a, int* result, int n, int i = 0, int idxOdd = 0, int idxEven = -1) {
    if (i == 0) idxEven = 0;
    if (i == n) return;

    int countOdd = 0;
    if (i == 0) { 
        for (int j = 0; j < n; j++)
            if (j % 2 != 0) countOdd++;
        idxEven = countOdd;
    }

    if (i % 2 != 0) result[idxOdd++] = a[i];   
    else result[idxEven++] = a[i];             

    RearrangeArrayRecursive(a, result, n, i + 1, idxOdd, idxEven);
}

int main() {
    int n;
    cout << "n = ";
    cin >> n;

    int* a = CreateArray(n);

    cout << "Original array: ";
    PrintArray(a, n);

    int maxIdx = MaxIndexRecursive(a, n);
    cout << "Index of max element: " << maxIdx << endl;

    int product = ProductBetweenZerosRecursive(a, n);
    cout << "Product between first and second zero: " << product << endl;

    int* rearranged = new int[n];
    RearrangeArrayRecursive(a, rearranged, n);
    cout << "Rearranged array: ";
    PrintArray(rearranged, n);

    delete[] a;
    delete[] rearranged;
    return 0;
}