#include <stdio.h>
#include <stdlib.h>
#include <time.h>



void troca(int *a, int *b, double *trocas) {
  int temp = *a;
  *a = *b;
  *b = temp;
  (*trocas)++;
}

void selection_sort(int *A, int n, double *trocas, double *comparacoes) {
  for (int i = 0; i < n - 1; i++) {
    int min = i;
    for (int j = i; j < n; j++) {
      (*comparacoes)++;
      if (A[j] < A[min]) {
        min = j;
      }
    }
    troca(&A[i], &A[min], trocas);
  }
}

void initialize_random(int *A, int n, int exec) {
  srand(time(NULL) + exec);
  for (int i = 0; i < n; i++) {
    A[i] = rand() % n + 1;
  }
}

void imprimeArray(int arr[], int n) {
  for (int i = 0; i < n; i++)
    printf("%d ", arr[i]);
  printf("\n");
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

  #pragma omp parallel for
  for (int exec = 0; exec < 10; exec++) {
    double trocas = 0;
    double comparacoes = 0;
    int arr[tamanho];
    initialize_random(arr, tamanho, exec);
    int n = sizeof(arr) / sizeof(arr[0]);

    // printf("Array original:\n");

    clock_t inicio = clock();
    selection_sort(arr, n, &trocas, &comparacoes);
    clock_t fim = clock();

    double tempo_execucao = (double)(fim - inicio) / CLOCKS_PER_SEC;
    printf("Array ordenado:\n");
    imprimeArray(arr,tamanho);
    printf("%lf ", tempo_execucao);
    printf("%lf ", trocas);
    printf("%lf \n", comparacoes);
  }

  return 0;
}
