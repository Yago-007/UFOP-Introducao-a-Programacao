#include<stdio.h> //Libera printff e scanf

#define TAM_MAX 50 // nome para o limite de 50 passeios
int main() //o programa comeca a rodar aqui
{
    int inscritos[TAM_MAX]; // vetor com 50 vagas (posição 0 a 49)
    int n;  // quantos passeios existem de verdade
    printf("Digite o número de passeios: ");
    scanf("%d", &n); // lê o número e guarda em n
    printf("Digite os inscritos: ");
    int i; // contador dos laços
    for(i = 0; i < n; i++){
        scanf("%d", &inscritos[i]); // guarda cada número em uma vaga do vetor
    }
    int meta;   // meta mínima de inscritos
    printf("Digite a meta de inscritos: ");
    scanf("%d", &meta);
    int viaveis = 0;    //contador: começa zerado
    printf("Passeios abaixo da meta de %d inscritos:\n", meta);
    for(i = 0; i < n;i++){
        if(inscritos[i] < meta){    //abaixo da meta?
            printf("Passeio %d: %d inscritos\n", i + 1, inscritos[i]);
        }else{  //senão, atingiu a meta
            viaveis++;
        }
    }
    printf("Quantidade de pessoas viavies: %d\n", viaveis);
    return 0;   //termina o programa
    }