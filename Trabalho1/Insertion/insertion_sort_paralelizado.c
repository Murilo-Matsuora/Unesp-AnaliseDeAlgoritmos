#include <stdio.h>
#include <time.h>
#include <stdlib.h>

void print_array(int* A,int n){
    for(int i = 0;i < n;i++){
        printf("%d ",A[i]);
    }
    printf("\n");
}

void insertion_sort(int* A,int n, int *trocas, int *comparacoes){
    for(int j = 1;j < n;j++){
        int key = A[j];
        int i = j - 1;
        (*comparacoes)++;
        for(; i >= 0 && A[i] > key;i--){
            A[i+1] = A[i];
            (*trocas)++;
            (*comparacoes)++;
        }
        A[i+1] = key;
    }
}

void initialize_random(int* A,int n,int exec){
  srand(exec);
  for (int i = 0; i < n; i++) {
    A[i] = rand() % n + 1;
  }
}

void worst_case(int* A,int n){
    for(int i = 0;i < n;i++){
        A[i] = n-i;
    }
}

// Função principal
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

  #pragma omp parallel for
  for (int exec = 0; exec < 10; exec++) {
    int arr[tamanho];
    initialize_random(arr, tamanho, exec);
    int n = sizeof(arr) / sizeof(arr[0]);

    // Reinicializar contadores
    int trocas = 0;
    int comparacoes = 0;

    clock_t inicio = clock();
    insertion_sort(arr, n, &trocas, &comparacoes);
    clock_t fim = clock();

    double tempo_execucao = (double)(fim - inicio) / CLOCKS_PER_SEC;

    // Exibir os resultados para cada execução
    printf("%f ", tempo_execucao);
    printf("%d ", trocas);
    printf("%d\n", comparacoes);
  }
  return 0;

}
