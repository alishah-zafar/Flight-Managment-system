#include <iostream>
using namespace std;

void Heapify(int A[], int i, int heapSize)
{
    int L = 2 * i;
    int R = 2 * i + 1;
    int largest = i;

    if (L <= heapSize && A[L] > A[i])
    {
        largest = L;
    }
    if (R <= heapSize && A[R] > A[largest])
    {
        largest = R;
    }
    if (largest != i)
    {
        int temp = A[i];
        A[i] = A[largest];
        A[largest] = temp;

        Heapify(A, largest, heapSize);
    }
}

void BuildHeap(int A[], int n, int &heapSize)
{
    heapSize = n;
    for (int i = n / 2; i >= 1; i--)
    {
        Heapify(A, i, heapSize);
    }
}

void HeapSort(int A[], int n)
{
    int heapSize;
    BuildHeap(A, n, heapSize);
    for (int i = n; i >= 2; i--)
    {
        int temp = A[i];
        A[i] = A[1];
        A[1] = temp;
        heapSize--;
        Heapify(A, 1, heapSize);
    }
}

int main()
{
    int n;
    cout << "Enter number of patients: ";
    cin >> n;

    int A[101];

    cout << "Enter emergency scores (1 to 10):" << endl;
    for (int i = 1; i <= n; i++)
    {
        cin >> A[i];
    }
    HeapSort(A, n);

    cout << "Emergency scores in ascending order:" << endl;
    for (int i = 1; i <= n; i++)
    {
        cout << A[i] << " ";
    }

    return 0;
}