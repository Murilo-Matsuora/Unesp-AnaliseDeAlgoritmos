#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define TAM 99

int quant_trocas = 0;
int quant_comparacoes = 0;

void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int leftArr[n1], rightArr[n2];

    for (i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        rightArr[j] = arr[mid + 1 + j];
    
   

    i = 0;
    j = 0;
    k = left;
    while (i < n1 && j < n2) {
        if (leftArr[i] <= rightArr[j]) {
            arr[k] = leftArr[i];
            quant_trocas++;
            quant_comparacoes++;
            i++;
        }
        else {
            arr[k] = rightArr[j];
            quant_trocas++;
            quant_comparacoes++;
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = leftArr[i];
        quant_trocas++;
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = rightArr[j];
        quant_trocas++;
        j++;
        k++;
    }
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        quant_comparacoes++;
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

void initialize_random(int* A,int n){
    srand(time(NULL));
    for(int i = 0;i < n;i++){
        A[i] = rand()%n + 1;
    }
}

void initialize_best(int *A, int n){
    for(int i=0; i<n; i++){
        A[i] = i;
    }
}


int join(int arr[], int left[], int right[],
         int l, int m, int r)
{
    int i;
    for(i = 0; i <= m - l; i++)
        arr[i] = left[i];
 
    for(int j = 0; j < r - m; j++)
    {
        arr[i + j] = right[j];
    }
}
 
// Function to store alternate elements in
// left and right subarray
int split(int arr[], int left[], int right[],
          int l, int m, int r)
{
    for(int i = 0; i <= m - l; i++)
        left[i] = arr[i * 2];
 
    for(int i = 0; i < r - m; i++)
        right[i] = arr[i * 2 + 1];
}
 
// Function to generate Worst Case 
// of Merge Sort
int generateWorstCase(int arr[], int l,
                      int r)
{
    if (l < r)
    {
        int m = l + (r - l) / 2;
 
        // Create two auxiliary arrays
        int left[m - l + 1];
        int right[r - m];
 
        // Store alternate array elements 
        // in left and right subarray
        split(arr, left, right, l, m, r);
 
        // Recurse first and second halves
        generateWorstCase(left, l, m);
        generateWorstCase(right, m + 1, r);
 
        // Join left and right subarray
        join(arr, left, right, l, m, r);
    }
}
 

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Uso: %s <tamanho_do_array> <best/worst/random>\n", argv[0]);
        return 1;
    }


    // Converte o argumento para inteiro
    int tamanho = atoi(argv[1]);

    char sort_case[6];
    strcpy(sort_case, argv[2]);

    //printf("SORT_CASE: %s e dif: %d e dif: %d e dif: %d\n\n",sort_case,strcmp(sort_case,"random"),strcmp(sort_case,"worst"),strcmp(sort_case,"best"));

    // if((strcmp(sort_case,"random")) != 0){
    //     if(strcmp(sort_case,"worst")!=0){
    //         if(strcmp(sort_case,"best")!=0)
    //         {
    //             printf("Casos do sort: <best/worst/random>\n");
    //             return 1;
    //         }
    //     }
    // }
    // // Verifica se o tamanho é válido
    // if (tamanho <= 0) {
    //     printf("Por favor, insira um tamanho válido para o array.\n");
    //     return 1;
    // }


    int arr[tamanho];

    // //printf("SORT_CASE: %s\n\n",sort_case);

    // if(strcmp(sort_case,"random")==0){
    //     printf("RANDOM\n");
    //     initialize_random(arr, tamanho);
    // }
    // if(strcmp(sort_case,"worst")==0){
    //     printf("WORST\n");
    //     initialize_best(arr, tamanho);
    //     generateWorstCase(arr, 0, tamanho - 1);
    // }
    // if(strcmp(sort_case,"best")==0){
    //     printf("BEST\n");
    //     initialize_best(arr, tamanho);
    // }

    //int n = sizeof(arr) / sizeof(arr[0]);


    for(int i=0; i<10; i++){
        initialize_random(arr, tamanho);

        clock_t begin = clock();
    
        mergeSort(arr, 0, tamanho - 1);

        clock_t end = clock();

        double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;

        quant_comparacoes = 0;
        quant_trocas = 0;

        printf("%lf %d %d\n", time_spent, quant_trocas, quant_comparacoes);
    }
    
    

    // for (int i = 0; i < n; i++)
    //     printf("%d ", arr[i]);

    //printf("\nTempo gasto: %lf \nQuantidade de trocas: %d\nQuantidade de comparações: %d", time_spent, quant_trocas, quant_comparacoes);
    

    return 0;
}