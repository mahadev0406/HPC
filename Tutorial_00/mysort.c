#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 18250

// Swap two elements
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Bubble Sort
void bubbleSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// Partition function for Quick Sort
int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);

    return i + 1;
}

// Quick Sort
void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main()
{
    int *arr1 = (int *)malloc(SIZE * sizeof(int));
    int *arr2 = (int *)malloc(SIZE * sizeof(int));

    if (arr1 == NULL || arr2 == NULL)
    {
        printf("Memory Allocation Failed\n");
        return 1;
    }

    srand(time(NULL));

    // Generate random temperature values
    for (int i = 0; i < SIZE; i++)
    {
        arr1[i] = rand() % 100;   // Temperature values from 0 to 99
        arr2[i] = arr1[i];        // Copy the same data
    }

    clock_t start, end;
    double bubbleTime, quickTime;

    // Bubble Sort
    start = clock();

    bubbleSort(arr1, SIZE);

    end = clock();

    bubbleTime = (double)(end - start) / CLOCKS_PER_SEC;

    // Quick Sort
    start = clock();

    quickSort(arr2, 0, SIZE - 1);

    end = clock();

    quickTime = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Number of Elements : %d\n\n", SIZE);

    printf("Bubble Sort Time : %.6f seconds\n", bubbleTime);

    printf("Quick Sort Time  : %.6f seconds\n", quickTime);

    free(arr1);
    free(arr2);

    return 0;
}
