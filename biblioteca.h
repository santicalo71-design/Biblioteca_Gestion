#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#define MAX_LIBROS 10
#define MAX_TITULO 100
#define MAX_AUTOR 50
#define MAX_ESTADO 15

typedef struct {
    int id;
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    int anio;
    char estado[MAX_ESTADO];
} Libro;

void registrarLibro(Libro biblioteca[], int *totalLibros);
void mostrarLibros(const Libro biblioteca[], int totalLibros);
void buscarLibro(const Libro biblioteca[], int totalLibros);
void actualizarEstado(Libro biblioteca[], int totalLibros);
void eliminarLibro(Libro biblioteca[], int *totalLibros);
int buscarPorId(const Libro biblioteca[], int totalLibros, int id);

#endif