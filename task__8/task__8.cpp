#include <iostream>
#include <vector>
#include <ctime>
#include <iomanip>
#include <windows.h>
#include <algorithm>

using namespace std;

long long comparisons = 0;
long long assignments = 0;

int partition(vector<int>& arr, int p, int r) {
    int x = arr[r];
    assignments++;

    int i = p - 1;

    for (int j = p; j <= r - 1; j++) {
        comparisons++;
        if (arr[j] <= x) {
            i++;
            swap(arr[i], arr[j]);
            assignments += 3;
        }
    }
    swap(arr[i + 1], arr[r]);
    assignments += 3;

    return i + 1;
}

void quickSort(vector<int>& arr, int p, int r) {
    if (p < r) {
        int q = partition(arr, p, r);
        quickSort(arr, p, q - 1);
        quickSort(arr, q + 1, r);
    }
}

void generateRandom(vector<int>& arr, int n) {
    arr.clear();
    for (int i = 0; i < n; i++) {
        arr.push_back(rand() % 10000);
    }
}

void generateAscending(vector<int>& arr, int n) {
    arr.clear();
    for (int i = 0; i < n; i++) {
        arr.push_back(i);
    }
}

void generateDescending(vector<int>& arr, int n) {
    arr.clear();
    for (int i = 0; i < n; i++) {
        arr.push_back(n - i);
    }
}

void runTest(int n, string type) {
    vector<int> arr;

    if (type == "Random") generateRandom(arr, n);
    else if (type == "Sorted") generateAscending(arr, n);
    else if (type == "Reverse") generateDescending(arr, n);

    comparisons = 0;
    assignments = 0;

    clock_t start = clock();
    quickSort(arr, 0, arr.size() - 1);
    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;

    cout << "|" << setw(8) << n << " | "
        << setw(10) << type << " | "
        << setw(10) << fixed << setprecision(5) << seconds << " | "
        << setw(15) << comparisons << " | "
        << setw(15) << assignments << " |" << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(time(NULL));

    int sizes[] = { 10, 100, 1000, 5000, 10000 };

    cout << "Дослідження алгоритму швидкого сортування (Quick Sort)\n" << endl;

    cout << "-----------------------------------------------------------------------" << endl;
    cout << "| Size (N) |    Type    |  Time (s)  |   Comparisons   |   Assignments   |" << endl;
    cout << "-----------------------------------------------------------------------" << endl;

    for (int n : sizes) {
        runTest(n, "Random");
        runTest(n, "Sorted");
        runTest(n, "Reverse");
        cout << "-----------------------------------------------------------------------" << endl;
    }

    cout << "\nЕксперименти завершено." << endl;
    system("pause");
    return 0;
}