#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

//  MERGE DE DUAS LISTAS
void merge(int *a, int n1, int *b, int n2, int *result) {
    int i = 0, j = 0, k = 0;

    while (i < n1 && j < n2) {
        if (a[i] < b[j])
            result[k++] = a[i++];
        else
            result[k++] = b[j++];
    }

    while (i < n1)
        result[k++] = a[i++];

    while (j < n2)
        result[k++] = b[j++];
}

//  MERGE TREE PARALELO 
int* merge_tree(int **listas, int *sizes, int k, int *out_size) {

    if (k == 1) {
        *out_size = sizes[0];
        return listas[0];
    }

    int new_k = (k + 1) / 2;

    int **novas_listas = malloc(new_k * sizeof(int*));
    int *novos_sizes = malloc(new_k * sizeof(int));

    #pragma omp parallel
    {
        #pragma omp single
        {
            for (int i = 0; i < k; i += 2) {

                #pragma omp task
                {
                    if (i + 1 < k) {
                        int n1 = sizes[i];
                        int n2 = sizes[i+1];

                        int *res = malloc((n1 + n2) * sizeof(int));

                        merge(listas[i], n1, listas[i+1], n2, res);

                        novas_listas[i/2] = res;
                        novos_sizes[i/2] = n1 + n2;
                    } else {
                        novas_listas[i/2] = listas[i];
                        novos_sizes[i/2] = sizes[i];
                    }
                }
            }

            #pragma omp taskwait
        }
    }

    return merge_tree(novas_listas, novos_sizes, new_k, out_size);
}

// MAIN 
int main() {

    int k = 4;

    int a[] = {1, 5, 9};
    int b[] = {2, 6, 10};
    int c[] = {3, 7, 11};
    int d[] = {4, 8, 12};

    int *listas[] = {a, b, c, d};
    int sizes[] = {3, 3, 3, 3};

    int final_size;

    double start = omp_get_wtime();

    int *resultado = merge_tree(listas, sizes, k, &final_size);

    double end = omp_get_wtime();

    printf("Resultado:\n");
    for (int i = 0; i < final_size; i++)
        printf("%d ", resultado[i]);

    printf("\n\nTempo: %f segundos\n", end - start);

    return 0;
}