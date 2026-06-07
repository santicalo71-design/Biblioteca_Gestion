#include <stdio.h>
#include <string.h>
#include "biblioteca.h"
#include "validaciones.h"

int buscarPorId(const Libro biblioteca[], int totalLibros, int id) {
    for (int i = 0; i < totalLibros; i++) {
        if (biblioteca[i].id == id) return i;
    }
    return -1;
}

void registrarLibro(Libro biblioteca[], int *totalLibros) {
    if (*totalLibros >= MAX_LIBROS) {
        printf("\n[!] Error del Sistema: Capacidad maxima superada (%d registros).\n", MAX_LIBROS);
        return;
    }

    Libro nuevoLibro;
    int idIngresado;
    printf("\n==== FORMULARIO DE REGISTRO ====\n");
    
    do {
        idIngresado = leerEntero("Asigne un ID numerico al libro: ");
        if (buscarPorId(biblioteca, *totalLibros, idIngresado) != -1) {
            printf(">>> Error: Violacion de unicidad. El ID %d ya se encuentra registrado.\n", idIngresado);
        } else {
            nuevoLibro.id = idIngresado;
            break;
        }
    } while (1);

    leerCadenaTexto("Ingrese el titulo de la obra: ", nuevoLibro.titulo, MAX_TITULO);
    leerCadenaLetras("Ingrese el nombre del autor: ", nuevoLibro.autor, MAX_AUTOR);
    nuevoLibro.anio = leerEntero("Ingrese el año de publicacion: ");
    strcpy(nuevoLibro.estado, "Disponible");

    biblioteca[*totalLibros] = nuevoLibro;
    (*totalLibros)++;
    printf("\n>> ¡Libro indexado exitosamente con estado inicial 'Disponible'!\n");
}

void mostrarLibros(const Libro biblioteca[], int totalLibros) {
    if (totalLibros == 0) {
        printf("\n[i] Informacion: No existen registros almacenados en la base de datos.\n");
        return;
    }
    printf("\n=========================================================================================\n");
    printf("%-6s | %-32s | %-22s | %-6s | %-12s\n", "ID", "TITULO DEL LIBRO", "AUTOR", "AÑO", "ESTADO");
    printf("=========================================================================================\n");
    for (int i = 0; i < totalLibros; i++) {
        printf("%-6d | %-32.32s | %-22.22s | %-6d | %-12s\n", 
               biblioteca[i].id, biblioteca[i].titulo, biblioteca[i].autor, biblioteca[i].anio, biblioteca[i].estado);
    }
    printf("=========================================================================================\n");
}

void buscarLibro(const Libro biblioteca[], int totalLibros) {
    if (totalLibros == 0) {
        printf("\n[i] Inventario vacio. Operacion cancelada.\n");
        return;
    }
    printf("\nCriterios de Busqueda:\n1. Por identificador (ID)\n2. Por titulo (Coincidencia parcial)\n");
    int op = leerEntero("Seleccione una opcion: ");
    
    if (op == 1) {
        int idBuscar = leerEntero("Ingrese el ID a buscar: ");
        int idx = buscarPorId(biblioteca, totalLibros, idBuscar);
        if (idx != -1) {
            printf("\n[Registro Encontrado]\nID: %d\nTitulo: %s\nAutor: %s\nAño: %d\nEstado: %s\n", 
                   biblioteca[idx].id, biblioteca[idx].titulo, biblioteca[idx].autor, biblioteca[idx].anio, biblioteca[idx].estado);
        } else printf("\n>>> No se encontro ningun libro con el ID proporcionado.\n");
    } else if (op == 2) {
        char txtBuscar[MAX_TITULO];
        int hallado = 0;
        leerCadenaTexto("Ingrese texto a buscar: ", txtBuscar, MAX_TITULO);
        for (int i = 0; i < totalLibros; i++) {
            if (strstr(biblioteca[i].titulo, txtBuscar) != NULL) {
                printf("\n[Coincidencia Detectada] ID: %d | Titulo: %s | Autor: %s | %s\n", 
                       biblioteca[i].id, biblioteca[i].titulo, biblioteca[i].autor, biblioteca[i].estado);
                hallado = 1;
            }
        }
        if (!hallado) printf("\n>>> No se localizaron coincidencias de texto.\n");
    } else printf("\n>>> Opcion de filtrado inexistente.\n");
}

void actualizarEstado(Libro biblioteca[], int totalLibros) {
    if (totalLibros == 0) {
        printf("\n[i] Operacion no viable. Biblioteca sin registros.\n");
        return;
    }
    int idBuscar = leerEntero("\nIngrese el ID del libro a conmutar: ");
    int idx = buscarPorId(biblioteca, totalLibros, idBuscar);
    
    if (idx != -1) {
        if (strcmp(biblioteca[idx].estado, "Disponible") == 0) {
            strcpy(biblioteca[idx].estado, "Prestado");
        } else {
            strcpy(biblioteca[idx].estado, "Disponible");
        }
        printf("\n>> Transicion exitosa. El libro ahora se encuentra: %s\n", biblioteca[idx].estado);
    } else printf("\n>>> El ID especificado no coincide con ningun elemento activo.\n");
}

void eliminarLibro(Libro biblioteca[], int *totalLibros) {
    if (*totalLibros == 0) {
        printf("\n[i] Control de flujo: Nada que eliminar.\n");
        return;
    }
    int idBuscar = leerEntero("\nIngrese el ID del libro a remover permanente: ");
    int idx = buscarPorId(biblioteca, *totalLibros, idBuscar);
    
    if (idx != -1) {
        for (int i = idx; i < *totalLibros - 1; i++) {
            biblioteca[i] = biblioteca[i + 1];
        }
        (*totalLibros)--;
        printf("\n>> Registro eliminado. Memoria reordenada de manera optima.\n");
    } else printf("\n>>> Error: No se encontro el identificador solicitado.\n");
}