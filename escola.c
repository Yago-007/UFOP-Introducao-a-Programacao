#include <stdio.h>

#define TAM_MAX 30

int main()
{
    int alunos;
    int notas[TAM_MAX];
    int notaMinima;
    int i;

    printf("Digite o numero de alunos: ");
    scanf("%d", alunos);
    
    printf("Digite as notas: ", notas[i]);
        for(i = 0; i < 30; i++);
    
    printf("Digite a nota minima: ");
    scanf("%d", &notaMinima);

    printf("Alunos abaixo da nota minima de %d", notaMinima);
        for(i = 0; i < notaMinima; i++){
            printf("Aluno %d: %d", i + 1, notas[i]);
        }

