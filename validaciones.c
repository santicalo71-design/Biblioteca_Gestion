#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "validaciones.h"

int leerEntero(const char *mensaje) {
    char buffer[128];
    int valido, valor;
    do {
        valido = 1;
        printf("%s", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) continue;
        
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == 0) valido = 0;

        for (int i = 0; buffer[i] != '\0'; i++) {
            if (!isdigit((unsigned char)buffer[i])) { valido = 0; break; }
        }

        if (!valido) {
            printf(">>> Error: Entrada invalida. Por favor, ingrese solo digitos numericos.\n");
        } else {
            valor = atoi(buffer);
            if (valor < 0) {
                printf(">>> Error: El valor numerico no puede ser negativo.\n");
                valido = 0;
            }
        }
    } while (!valido);
    return valor;
}

void leerCadenaLetras(const char *mensaje, char *destino, int longitudMax) {
    char buffer[256];
    int valido;
    do {
        valido = 1;
        printf("%s", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) continue;
        
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == 0) valido = 0;

        for (int i = 0; buffer[i] != '\0'; i++) {
            if (!isalpha((unsigned char)buffer[i]) && buffer[i] != ' ') {
                valido = 0;
                break;
            }
        }

        if (!valido) {
            printf(">>> Error: Campo restringido. No se permiten numeros ni simbolos especiales.\n");
        } else if ((int)strlen(buffer) >= longitudMax) {
            printf(">>> Error: El texto ingresado excede el limite de %d caracteres.\n", longitudMax - 1);
            valido = 0;
        }
    } while (!valido);
    strcpy(destino, buffer);
}

void leerCadenaTexto(const char *mensaje, char *destino, int longitudMax) {
    char buffer[256];
    int valido;
    do {
        valido = 1;
        printf("%s", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) continue;
        
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == 0) {
            printf(">>> Error: Este campo es obligatorio y no puede quedar vacio.\n");
            valido = 0;
        } else if ((int)strlen(buffer) >= longitudMax) {
            printf(">>> Error: Texto demasiado largo (Maximo %d caracteres).\n", longitudMax - 1);
            valido = 0;
        }
    } while (!valido);
    strcpy(destino, buffer);
}