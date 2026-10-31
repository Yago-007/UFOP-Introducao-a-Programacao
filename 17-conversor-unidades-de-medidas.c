#include <stdio.h>
void converterDistancias(float metros, float *jardas, float *pes, float *polegadas)
{
    *jardas = 1.094 * metros;
    *pes = 3.281 * metros;
    *polegadas = 39.3701 * metros;
}
int main()
{
    float metros, jardas, pes, polegadas;
    printf("Digite o valor em Metros: ");
    scanf("%f", &metros);

    converterDistancias(metros, &jardas, &pes, &polegadas);

    printf("\nJardas: %.3f", jardas);
    printf("\n\nPés: %.3f", pes);
    printf("\n\nPolegadas: %.3f", polegadas);

return 0;
}












