#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char nomeArquivo[100];
    int largura, altura, maxValor;
    printf("Digite o nome da imagem PPM: ");
    scanf("%s", nomeArquivo);

    FILE *img = fopen(nomeArquivo, "rb");

    if (img == NULL){
        printf("Erro ao abrir arquivo.\n");
        return 1;
    }
    char formato[3];
    fscanf(img, "%2s", formato);

    if (strcmp(formato, "P6") != 0) {
        printf("Arquivo nao e um PPM binario (P6).\n");
        fclose(img);
        return 1;
    }

    fscanf(img, "%d %d", &largura, &altura);
    fscanf(img, "%d", &maxValor);
    fgetc(img);

    char nomeSaida[100];
    strcpy(nomeSaida, nomeArquivo);

    char *ponto = strrchr(nomeSaida, '.');

    if (ponto != NULL)
        strcpy(ponto, ".txt");
    else
        strcat(nomeSaida, ".txt");

    FILE *saida = fopen(nomeSaida, "w");

    if (saida == NULL) {
        printf("Erro ao criar arquivo texto.\n");
        fclose(img);
        return 1;
    }

    char ascii[] = "@%#*+=-:. ";

    unsigned char r, g, b;
    int cinza, indice;

    for (int i = 0; i < altura; i++) {

        for (int j = 0; j < largura; j++) {

            fread(&r, 1, 1, img);
            fread(&g, 1, 1, img);
            fread(&b, 1, 1, img);

            cinza = (r + g + b) / 3;

            indice = (cinza * 9) / 255;

            printf("%c", ascii[indice]);
            fprintf(saida, "%c", ascii[indice]);
        }

        printf("\n");
        fprintf(saida, "\n");
    }

    fclose(img);
    fclose(saida);

    printf("\nASCII Art salvo em %s\n", nomeSaida);

    return 0;
}