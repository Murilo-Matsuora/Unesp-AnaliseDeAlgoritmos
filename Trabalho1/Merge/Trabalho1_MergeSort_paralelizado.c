#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>



void merge(int arr[], int left, int mid, int right, int *quant_trocas, int *quant_comparacoes) {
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
            (*quant_trocas)++;
            (*quant_comparacoes)++;
            i++;
        }
        else {
            arr[k] = rightArr[j];
            (*quant_trocas)++;
            (*quant_comparacoes)++;
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = leftArr[i];
        (*quant_trocas)++;
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = rightArr[j];
        (*quant_trocas)++;
        j++;
        k++;
    }
}

void mergeSort(int arr[], int left, int right, int *quant_trocas, int *quant_comparacoes) {
    if (left < right) {
        (*quant_comparacoes)++;
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid, quant_trocas, quant_comparacoes);
        mergeSort(arr, mid + 1, right, quant_trocas, quant_comparacoes);

        merge(arr, left, mid, right, quant_trocas, quant_comparacoes);
    }
}

void initialize_random(int* A,int n, int i){
    srand(time(NULL)+i);
    for(int i = 0;i < n;i++){
        A[i] = rand()%n + 1;
    }
}

void imprimeArray(int *A, int n){
    for(int i=0; i<n; i++){
        printf("%d ",A[i]);
    }
}
 

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Uso: %s <tamanho_do_array>\n", argv[0]);
        return 1;
    }


    // Converte o argumento para inteiro
    int tamanho = atoi(argv[1]);

    
    // Verifica se o tamanho é válido
    if (tamanho <= 0) {
        printf("Por favor, insira um tamanho válido para o array.\n");
        return 1;
    }

    #pragma omp parallel
    #pragma omp for
    for(int i=0; i<10; i++){
        int arr[tamanho];
        int quant_trocas = 0;
        int quant_comparacoes = 0;
        initialize_random(arr, tamanho, i);

        int n = sizeof(arr) / sizeof(arr[0]);

        printf("\n");
        
        clock_t begin = clock();
        
        mergeSort(arr, 0, n - 1, &quant_trocas, &quant_comparacoes);

        clock_t end = clock();
        double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;
        
        printf("Array ordenado:\n");
        imprimeArray(arr,tamanho);
        printf("\n");

        printf("%lf %d %d\n", time_spent, quant_trocas, quant_comparacoes);
    
    }

    return 0;
}