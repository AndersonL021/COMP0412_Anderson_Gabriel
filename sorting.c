#include "sorting.h"
#include <stdlib.h>

// INSERTION SORT

void insertion(int *A, int n) {
    int i, j, key;
    for (i = 1; i < n; i++) {
        key = A[i];
        j = i - 1;
        
        // Move elementos maiores que key uma posição à frente
        while (j >= 0 && A[j] > key) {
            A[j + 1] = A[j];
            j = j - 1;
        }
        A[j + 1] = key;
    }
}


// MERGE SORT


// Função auxiliar para mesclar dois subarrays
void merge(int *A, int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    // Arrays temporários
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = A[left + i];
    for (j = 0; j < n2; j++)
        R[j] = A[mid + 1 + j];
    
    i = 0;
    j = 0;
    k = left;
    
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            A[k] = L[i];
            i++;
        } else {
            A[k] = R[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        A[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        A[k] = R[j];
        j++;
        k++;
    }
    
    free(L);
    free(R);
}

// Função auxiliar recursiva
void mergesort_recursive(int *A, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        // Ordena primeira e segunda metades
        mergesort_recursive(A, left, mid);
        mergesort_recursive(A, mid + 1, right);
        
        // Mescla as metades ordenadas
        merge(A, left, mid, right);
    }
}

void mergesort2(int *A, int n) {
    if (n > 1) {
        mergesort_recursive(A, 0, n - 1);
    }
}


// QUICK SORT


// Função auxiliar para trocar dois elementos
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Função para escolher pivô
int median_of_three(int *A, int low, int high) {
    int mid = low + (high - low) / 2;

    if (A[low] > A[mid])
        swap(&A[low], &A[mid]);
    if (A[low] > A[high])
        swap(&A[low], &A[high]);
    if (A[mid] > A[high])
        swap(&A[mid], &A[high]);

    swap(&A[mid], &A[high]);
    return high;
}

int partition(int *A, int low, int high) {

    median_of_three(A, low, high);

    int pivot = A[high];  
    int i = low - 1;      

    for (int j = low; j < high; j++) {

        if (A[j] <= pivot) {
            i++;
            swap(&A[i], &A[j]);
        }
    }
    swap(&A[i + 1], &A[high]);
    return i + 1;
}

void quicksort_recursive(int *A, int low, int high) {
    if (low < high) {
        int pi = partition(A, low, high);
        
        quicksort_recursive(A, low, pi - 1);
        quicksort_recursive(A, pi + 1, high);
    }
}

void quicksort(int *A, int n) {
    if (n > 1) {
        quicksort_recursive(A, 0, n - 1);
    }
}

