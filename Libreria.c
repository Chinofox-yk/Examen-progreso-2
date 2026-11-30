#include <stdio.h>
#include "Libreria.h"

int main(void) {
    cargarLibrosIniciales();

    int opcion;
    do {
        printf("\n1. Registrar libros\n");
        printf("2. Consultar libros\n");
        printf("3. Vender libros\n");
        printf("4. Resumen general\n");
        printf("5. Salir\n");
        printf("Ingrese una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                registrarLibro();
                break;
            case 2:
                mostrarLibros();
                break;
            case 3: {
                int codigo;
                int cantidadVendida;
                printf("\nLibros disponibles para la venta:\n");
                mostrarLibros();
                printf("Ingrese el codigo del libro a vender: ");
                scanf("%d", &codigo);
                printf("Ingrese la cantidad a vender: ");
                scanf("%d", &cantidadVendida);
                venderLibro(codigo, cantidadVendida);
                break;
            }
            case 4:
                resumenDelDia();
                break;
            case 5:
                printf("Saliendo\n");
                break;
            default:
                printf("Opcion invalida. Intente de nuevo.\n");
        }
    } while (opcion != 5);

    return 0;
}
