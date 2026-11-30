#include <stdio.h>
#include <string.h>
#include "Libreria.h"

struct Libro libros[MAX];
int cantidad = 0;
float totalRecaudado = 0.0f;
int ventasRealizadas = 0;
int totalEjemplaresVendidos = 0;
int ejemplaresVendidosPorLibro[MAX] = {0};

void cargarLibrosIniciales(void) {
    struct Libro iniciales[] = {
        {1001, "Cien anios de soledad", "Garcia Marquez", 18.50f, 6, "Disponible"},
        {1002, "Huasipungo", "Jorge Icaza", 12.00f, 2, "Disponible"},
        {1003, "El principito", "Saint-Exupery", 9.75f, 10, "Disponible"},
        {1004, "Rayuela", "Cortazar", 21.00f, 4, "Disponible"},
        {1005, "Pedro Paramo", "Rulfo", 11.25f, 1, "Disponible"}
    };

    cantidad = (int)(sizeof(iniciales) / sizeof(iniciales[0]));
    memcpy(libros, iniciales, sizeof(iniciales));
}

int buscarPorId(int codigo) {
    for (int i = 0; i < cantidad; i++) {
        if (libros[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

void registrarLibro(void) {
    if (cantidad == MAX) {
        printf("La biblioteca esta llena (maximo %d libros).\n", MAX);
        return;
    }

    int codigo;
    printf("Ingrese el codigo del libro: ");
    scanf("%d", &codigo);
    while (codigo < 1000 || codigo > 9999 || buscarPorId(codigo) != -1) {
        printf("Codigo invalido (debe tener cuatro cifras) o repetido. Ingrese otro: ");
        scanf("%d", &codigo);
    }

    libros[cantidad].codigo = codigo;

    printf("Ingrese el titulo del libro: ");
    scanf(" %99[^\n]", libros[cantidad].titulo);

    printf("Ingrese el autor del libro: ");
    scanf(" %49[^\n]", libros[cantidad].autor);

    float precio;
    do {
        printf("Ingrese el precio: ");
        scanf("%f", &precio);
        if (precio <= 0) {
            printf("Error: el precio debe ser mayor que 0.\n");
        }
    } while (precio <= 0);
    libros[cantidad].precio = precio;

    int cantidadDisponible;
    do {
        printf("Ingrese la cantidad disponible: ");
        scanf("%d", &cantidadDisponible);
        if (cantidadDisponible < 0) {
            printf("Error: la cantidad debe ser mayor o igual a 0.\n");
        }
    } while (cantidadDisponible < 0);

    libros[cantidad].cantidad = cantidadDisponible;
    strcpy(libros[cantidad].estado, cantidadDisponible > 0 ? "Disponible" : "Agotado");
    cantidad++;
    printf("Libro registrado.\n");
}

void mostrarLibros(void) {
    if (cantidad == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    printf("Codigo\tTitulo\tAutor\tPrecio\tCantidad\tEstado\n");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%d\t%s\t%s\t%.2f\t%d\t%s\n",
               libros[i].codigo, libros[i].titulo, libros[i].autor,
               libros[i].precio, libros[i].cantidad, libros[i].estado);
    }
}

void venderLibro(int codigo, int cantidadVendida) {
    if (cantidadVendida <= 0) {
        printf("La cantidad a vender debe ser mayor que cero.\n");
        return;
    }

    int index = buscarPorId(codigo);
    if (index == -1) {
        printf("Libro no encontrado.\n");
        return;
    }
    if (libros[index].cantidad < cantidadVendida) {
        printf("No hay suficiente stock para vender %d unidades del libro con codigo %d.\n",
               cantidadVendida, codigo);
        return;
    }

    char profesor[10];
    printf("Es profesor? (S/N): ");
    scanf(" %9s", profesor);

    float subtotal = libros[index].precio * cantidadVendida;
    float descuento = 0.0f;
    if ((profesor[0] == 'S' || profesor[0] == 's') && cantidadVendida >= 3) {
        descuento = subtotal * 0.10f;
    }
    float total = subtotal - descuento;

    libros[index].cantidad -= cantidadVendida;
    if (libros[index].cantidad == 0) {
        strcpy(libros[index].estado, "Agotado");
    }

    totalRecaudado += total;
    ventasRealizadas++;
    totalEjemplaresVendidos += cantidadVendida;
    ejemplaresVendidosPorLibro[index] += cantidadVendida;

    printf("Subtotal: $%.2f\nDescuento: $%.2f\nTotal a pagar: $%.2f\n",
           subtotal, descuento, total);
    printf("Venta realizada. Quedan %d unidades del libro con codigo %d.\n",
           libros[index].cantidad, codigo);
}

void IngresarMercaderia(int codigo, int cantidadIngresada) {
    if (cantidadIngresada <= 0) {
        printf("La cantidad ingresada debe ser mayor que cero.\n");
        return;
    }

    int index = buscarPorId(codigo);
    if (index == -1) {
        printf("Libro no encontrado.\n");
        return;
    }
    libros[index].cantidad += cantidadIngresada;
    strcpy(libros[index].estado, "Disponible");
    printf("Mercaderia ingresada. Ahora hay %d unidades del libro con codigo %d.\n",
           libros[index].cantidad, codigo);
}

int alertaBajoStock(int codigo) {
    int index = buscarPorId(codigo);
    if (index == -1) {
        printf("Libro no encontrado.\n");
        return -1;
    }
    if (libros[index].cantidad <= 2) {
        printf("Alerta: el libro con codigo %d tiene bajo stock (%d unidades).\n",
               codigo, libros[index].cantidad);
        return 1;
    }
    return 0;
}

void resumenDelDia(void) {
    printf("\n===== RESUMEN DEL DIA =====\n");
    printf("Total recaudado: $%.2f\n", totalRecaudado);
    printf("Ventas realizadas: %d\n", ventasRealizadas);
    printf("Ejemplares vendidos: %d\n", totalEjemplaresVendidos);

    int mayorVenta = 0;
    for (int i = 0; i < cantidad; i++) {
        if (ejemplaresVendidosPorLibro[i] > mayorVenta) {
            mayorVenta = ejemplaresVendidosPorLibro[i];
        }
    }
    if (mayorVenta == 0) {
        printf("Libro mas vendido: no se han realizado ventas.\n");
    } else {
        printf("Libro(s) mas vendido(s):\n");
        for (int i = 0; i < cantidad; i++) {
            if (ejemplaresVendidosPorLibro[i] == mayorVenta) {
                printf("- %s (%d ejemplares)\n", libros[i].titulo, mayorVenta);
            }
        }
    }

    printf("Libros para reponer (2 ejemplares o menos):\n");
    int hayReposicion = 0;
    for (int i = 0; i < cantidad; i++) {
        if (libros[i].cantidad <= 2) {
            printf("- Codigo %d: %s (%d ejemplares)\n",
                   libros[i].codigo, libros[i].titulo, libros[i].cantidad);
            hayReposicion = 1;
        }
    }
    if (!hayReposicion) {
        printf("No hay libros que necesiten reposicion.\n");
    }
}
