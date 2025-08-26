#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100
#define MAX_TRANS 500

typedef struct {
    char origen[MAX];
    char simbolo[MAX];
    char destino[MAX];
} Transicion;

int main() {
    FILE *conf = fopen("Conf.txt", "r");
    if (!conf) {
        printf(" No se pudo abrir Conf.txt (debe estar en la misma carpeta que el ejecutable)\n");
        return 1;
    }

    char linea[200];
    char estados[MAX][MAX], sigma[MAX][MAX], inicial[MAX], finales[MAX][MAX];
    int num_estados = 0, num_sigma = 0, num_finales = 0;
    Transicion transiciones[MAX_TRANS];
    int num_trans = 0;

    fgets(linea, sizeof(linea), conf); // Q =
    sscanf(linea, "Q = %[^\n]", linea);
    char *tok = strtok(linea, ",");
    while (tok) { strcpy(estados[num_estados++], tok); tok = strtok(NULL, ","); }

    fgets(linea, sizeof(linea), conf); // Sigma =
    sscanf(linea, "Sigma = %[^\n]", linea);
    tok = strtok(linea, ",");
    while (tok) { strcpy(sigma[num_sigma++], tok); tok = strtok(NULL, ","); }

    fgets(linea, sizeof(linea), conf); // inicial
    sscanf(linea, "%s", inicial);

    fgets(linea, sizeof(linea), conf); // F =
    sscanf(linea, "F = %[^\n]", linea);
    tok = strtok(linea, ",");
    while (tok) { strcpy(finales[num_finales++], tok); tok = strtok(NULL, ","); }

    // Leer transiciones
    while (fgets(linea, sizeof(linea), conf)) {
        char izq[100], dest[100];
        sscanf(linea, "%[^-]->%s", izq, dest);
        char ori[50], simb[50];
        sscanf(izq, "%[^,],%s", ori, simb);
        strcpy(transiciones[num_trans].origen, ori);
        strcpy(transiciones[num_trans].simbolo, simb);
        strcpy(transiciones[num_trans].destino, dest);
        num_trans++;
    }
    fclose(conf);

    FILE *cad = fopen("Cadenas.txt", "r");
    if (!cad) {
        printf("⚠️ No se pudo abrir Cadenas.txt (debe estar en la misma carpeta que el ejecutable)\n");
        return 1;
    }

    printf("\n=== Resultados ===\n");
    while (fgets(linea, sizeof(linea), cad)) {
        linea[strcspn(linea, "\n")] = 0; // quitar salto
        if (strlen(linea) == 0) continue;

        char estado[MAX];
        strcpy(estado, inicial);
        int aceptada = 1;

        for (int i = 0; i < strlen(linea); i++) {
            char simbolo[2] = {linea[i], '\0'};
            int encontrada = 0;
            for (int t = 0; t < num_trans; t++) {
                if (strcmp(transiciones[t].origen, estado) == 0 &&
                    strcmp(transiciones[t].simbolo, simbolo) == 0) {
                    strcpy(estado, transiciones[t].destino);
                    encontrada = 1;
                    break;
                }
            }
            if (!encontrada) { aceptada = 0; break; }
        }

        int es_final = 0;
        for (int f = 0; f < num_finales; f++) {
            if (strcmp(estado, finales[f]) == 0) { es_final = 1; break; }
        }

        if (aceptada && es_final)
            printf("%s ->  Aceptada\n", linea);
        else
            printf("%s ->  Rechazada\n", linea);
    }

    fclose(cad);
    return 0;
}
