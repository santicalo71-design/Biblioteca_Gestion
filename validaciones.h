#ifndef VALIDACIONES_H
#define VALIDACIONES_H

// Lee un entero garantizando que no contenga letras ni caracteres especiales
int leerEntero(const char *mensaje);

// Lee una cadena asegurando que posea únicamente letras del alfabeto y espacios
void leerCadenaLetras(const char *mensaje, char *destino, int longitudMax);

// Lee una cadena alfanumérica general (títulos) evitando entradas vacías
void leerCadenaTexto(const char *mensaje, char *destino, int longitudMax);

#endif