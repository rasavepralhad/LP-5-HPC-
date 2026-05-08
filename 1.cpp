#include <iostream>
#include <omp.h>
using namespace std;

void bubblesort(int a[], int n)
{
    for (int i = 0; i < n; i++)
    {
        int first = i % 2;

        #pragma omp parallel for shared(a, first)
        for (int j = first; j < n - 1; j += 2)
        {
            if (a[j] > a[j + 1])
            {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }

    cout << "Bubble Sort:\n";

    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
}

void merge(int arr[], int l, int m, int r)
{
    int n1 = m - l + 1;
    int n2 = r - m;

    int *L = new int[n1];
    int *R = new int[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];
}

void mergesort(int arr[], int l, int r)
{
    if (l < r)
    {
        int m = (l + r) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section
            mergesort(arr, l, m);

            #pragma omp section
            mergesort(arr, m + 1, r);
        }

        merge(arr, l, m, r);
    }
}

int main()
{
    int n = 10;

    int arr[] = {10,9,8,7,6,5,4,3,2,1};
    int arr2[] = {10,9,8,7,6,5,4,3,2,1};

    bubblesort(arr, n);

    cout << "\n\nMerge Sort:\n";

    mergesort(arr2, 0, n - 1);

    for (int i = 0; i < n; i++)
        cout << arr2[i] << " ";

    return 0;
}