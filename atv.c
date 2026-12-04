#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i;
    int qtd_par = 0, qtd_impar = 0;
    int *vet1, *vet_par = NULL, *vet_impar = NULL;

    printf("Digite o valor de n: ");
    scanf("%d", &n);

    vet1 = (int *) malloc(n * sizeof(int));
    if (vet1 == NULL) {
        return 1;
    }

    printf("Digite os valores do vetor: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &vet1[i]);
        if (vet1[i] % 2 == 0)
            qtd_par++;
        else
            qtd_impar++;
    }

    if (qtd_par > 0)
        vet_par = (int *) malloc(qtd_par * sizeof(int));
    if (qtd_impar > 0)
        vet_impar = (int *) malloc(qtd_impar * sizeof(int));

    int ip = 0, ii = 0;
    for (i = 0; i < n; i++) {
        if (vet1[i] % 2 == 0)
            vet_par[ip++] = vet1[i];
        else
            vet_impar[ii++] = vet1[i];
    }

    printf("Vetor com os valores pares: ");
    if (qtd_par == 0) {
        printf("Vazio\n");
    } else {
        printf("[ ");
        for (i = 0; i < qtd_par; i++)
            printf("%d ", vet_par[i]);
        printf("]\n");
    }

    printf("Vetor com os valores ímpares: ");
    if (qtd_impar == 0) {
        printf("Vazio\n");
    } else {
        printf("[ ");
        for (i = 0; i < qtd_impar; i++)
            printf("%d ", vet_impar[i]);
        printf("]\n");
    }

    free(vet1);
    free(vet_par);
    free(vet_impar);

    return 0;
}