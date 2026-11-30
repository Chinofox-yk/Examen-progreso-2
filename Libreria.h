#ifndef LIBRERIA_H
#define LIBRERIA_H

#define MAX 50

struct Libro {
    int codigo;
    char titulo[100];
    char autor[50];
    float precio;
    int cantidad;
    char estado[20];
};

extern struct Libro libros[MAX];
extern int cantidad;
extern float totalRecaudado;
extern int ventasRealizadas;
extern int totalEjemplaresVendidos;
extern int ejemplaresVendidosPorLibro[MAX];

void cargarLibrosIniciales(void);
int buscarPorId(int codigo);
void registrarLibro(void);
void mostrarLibros(void);
void venderLibro(int codigo, int cantidadVendida);
void IngresarMercaderia(int codigo, int cantidadIngresada);
int alertaBajoStock(int codigo);
void resumenDelDia(void);

#endif
