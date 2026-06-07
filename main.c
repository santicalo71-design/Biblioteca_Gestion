#include <stdio.h>
#include "biblioteca.h"
#include "validaciones.h"

int main() {
    Libro biblioteca[MAX_LIBROS];
    int totalLibros = 0;
    int opcion;

    do {
        printf("\n==========================================");
        printf("\n  SISTEMA DE ADMINISTRACION BIBLIOTECARIA  ");
        printf("\n==========================================");
        printf("\n 1. Registrar Nuevo Elemento");
        printf("\n 2. Desplegar Catalogo (Tabla)");
        printf("\n 3. Consultar Registro (Busqueda)");
        printf("\n 4. Alternar Disponibilidad (Prestamo)");
        printf("\n 5. Dar de Baja (Eliminar)");
        printf("\n 6. Terminar Ejecucion");
        printf("\n==========================================\n");
        
        opcion = leerEntero("Elija una opcion (1-6): ");

        switch (opcion) {
            case 1: registrarLibro(biblioteca, &totalLibros); break;
            case 2: mostrarLibros(biblioteca, totalLibros); break;
            case 3: buscarLibro(biblioteca, totalLibros); break;
            case 4: actualizarEstado(biblioteca, totalLibros); break;
            case 5: eliminarLibro(biblioteca, &totalLibros); break;
            case 6: printf("\nCerrando dependencias y liberando buffers. Fin del programa.\n\n"); break;
            default: printf("\n>>> Seleccion incorrecta. Ingrese un valor dentro del rango [1-6].\n");
        }
    } while (opcion != 6);

    return 0;
}