#include <stdio.h>
#include <string.h>
 
#define MAX 10
 
// Prototipos de funciones usando punteros
void registrar(int *ids, char (*titulos)[100], char (*autores)[50], int *anios, char (*estados)[15], int *n);
void mostrar(int *ids, char (*titulos)[100], char (*autores)[50], int *anios, char (*estados)[15], int n);
void buscar(int *ids, char (*titulos)[100], char (*autores)[50], int *anios, char (*estados)[15], int n);
void actualizar(int *ids, char (*estados)[15], int n);
void eliminar(int *ids, char (*titulos)[100], char (*autores)[50], int *anios, char (*estados)[15], int *n);
 
int main() {
    int ids[MAX];
    char titulos[MAX][100];
    char autores[MAX][50];
    int anios[MAX];
    char estados[MAX][15];
    int n = 0; // Cantidad actual de libros
    int op;
 
    do {
        printf("\n=== GESTION DE BIBLIOTECA ===\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar lista completa\n");
        printf("3. Buscar libro (ID o Titulo)\n");
        printf("4. Actualizar estado de libro\n");
        printf("5. Eliminar libro\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
       
        if (scanf("%d", &op) != 1) {
            while (getchar() != '\n'); // Limpia entrada no numérica
            op = 0;
        }
 
        switch (op) {
            case 1:
                registrar(ids, titulos, autores, anios, estados, &n);
                break;
            case 2:
                mostrar(ids, titulos, autores, anios, estados, n);
                break;
            case 3:
                buscar(ids, titulos, autores, anios, estados, n);
                break;
            case 4:
                actualizar(ids, estados, n);
                break;
            case 5:
                eliminar(ids, titulos, autores, anios, estados, &n);
                break;
            case 6:
                printf("Saliendo del sistema...\n");
                break;
            default:
                printf("Opcion invalida. Intente de nuevo.\n");
        }
    } while (op != 6);
 
    return 0;
}
 
void registrar(int *ids, char (*titulos)[100], char (*autores)[50], int *anios, char (*estados)[15], int *n) {
    if (*n >= MAX) {
        printf("Error: Limite maximo de %d libros alcanzado.\n", MAX);
        return;
    }
 
    int idTemp, repetido;
    do {
        repetido = 0;
        printf("Ingrese ID del libro (entero positivo): ");
        if (scanf("%d", &idTemp) != 1) {
            while (getchar() != '\n');
            idTemp = -1;
        }
       
        for (int i = 0; i < *n; i++) {
            if (*(ids + i) == idTemp) {
                repetido = 1;
                printf("Ese ID ya existe. Ingrese uno unico.\n");
            }
        }
    } while (idTemp <= 0 || repetido == 1);
 
    *(ids + *n) = idTemp;
 
    printf("Ingrese Titulo: ");
    scanf(" %[^\n]", *(titulos + *n));
 
    printf("Ingrese Autor: ");
    scanf(" %[^\n]", *(autores + *n));
 
    printf("Ingrese Anio de publicacion: ");
    while (scanf("%d", (anios + *n)) != 1 || *(anios + *n) < 0 || *(anios + *n) > 2026) {
        printf("Anio invalido. Ingrese un anio valido: ");
        while (getchar() != '\n');
    }
 
    int est;
    do {
        printf("Seleccione Estado (1. Disponible / 2. Prestado): ");
        if (scanf("%d", &est) != 1) {
            while (getchar() != '\n');
            est = 0;
        }
    } while (est != 1 && est != 2);
 
    strcpy(*(estados + *n), (est == 1) ? "Disponible" : "Prestado");
 
    (*n)++;
    printf("Libro registrado correctamente.\n");
}
 
void mostrar(int *ids, char (*titulos)[100], char (*autores)[50], int *anios, char (*estados)[15], int n) {
    if (n == 0) {
        printf("No hay libros registrados.\n");
        return;
    }
 
    printf("\n%-6s | %-30s | %-20s | %-6s | %-12s\n", "ID", "TITULO", "AUTOR", "ANIO", "ESTADO");
    printf("---------------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-6d | %-30s | %-20s | %-6d | %-12s\n",
               *(ids + i),
               *(titulos + i),
               *(autores + i),
               *(anios + i),
               *(estados + i));
    }
}
 
void buscar(int *ids, char (*titulos)[100], char (*autores)[50], int *anios, char (*estados)[15], int n) {
    if (n == 0) {
        printf("No hay libros registrados para buscar.\n");
        return;
    }
 
    int criterio, idBuscado, encontrado = 0;
    char titBuscado[100];
 
    printf("Buscar por: 1. ID | 2. Titulo: ");
    if (scanf("%d", &criterio) != 1) {
        while (getchar() != '\n');
        printf("Criterio invalido.\n");
        return;
    }
 
    if (criterio == 1) {
        printf("Ingrese el ID a buscar: ");
        scanf("%d", &idBuscado);
        for (int i = 0; i < n; i++) {
            if (*(ids + i) == idBuscado) {
                printf("\n--- Libro Encontrado ---\n");
                printf("ID: %d\nTitulo: %s\nAutor: %s\nAnio: %d\nEstado: %s\n",
                       *(ids + i), *(titulos + i), *(autores + i), *(anios + i), *(estados + i));
                encontrado = 1;
                break;
            }
        }
    } else if (criterio == 2) {
        printf("Ingrese el Titulo a buscar: ");
        scanf(" %[^\n]", titBuscado);
        for (int i = 0; i < n; i++) {
            if (strcmp(*(titulos + i), titBuscado) == 0) {
                printf("\n--- Libro Encontrado ---\n");
                printf("ID: %d\nTitulo: %s\nAutor: %s\nAnio: %d\nEstado: %s\n",
                       *(ids + i), *(titulos + i), *(autores + i), *(anios + i), *(estados + i));
                encontrado = 1;
            }
        }
    } else {
        printf("Opcion de busqueda invalida.\n");
        return;
    }
 
    if (!encontrado) {
        printf("No se encontro ningun libro con ese criterio.\n");
    }
}
 
void actualizar(int *ids, char (*estados)[15], int n) {
    if (n == 0) {
        printf("No hay libros registrados.\n");
        return;
    }
 
    int idBuscado;
    printf("Ingrese el ID del libro a actualizar: ");
    if (scanf("%d", &idBuscado) != 1) {
        while (getchar() != '\n');
        printf("Entrada invalida.\n");
        return;
    }
 
    for (int i = 0; i < n; i++) {
        if (*(ids + i) == idBuscado) {
            if (strcmp(*(estados + i), "Disponible") == 0) {
                strcpy(*(estados + i), "Prestado");
            } else {
                strcpy(*(estados + i), "Disponible");
            }
            printf("Estado actualizado a: %s\n", *(estados + i));
            return;
        }
    }
    printf("No se encontro un libro con el ID %d.\n", idBuscado);
}
 
void eliminar(int *ids, char (*titulos)[100], char (*autores)[50], int *anios, char (*estados)[15], int *n) {
    if (*n == 0) {
        printf("No hay libros para eliminar.\n");
        return;
    }
 
    int idBuscado;
    printf("Ingrese el ID del libro a eliminar: ");
    if (scanf("%d", &idBuscado) != 1) {
        while (getchar() != '\n');
        printf("Entrada invalida.\n");
        return;
    }
 
    for (int i = 0; i < *n; i++) {
        if (*(ids + i) == idBuscado) {
            for (int j = i; j < (*n) - 1; j++) {
                *(ids + j) = *(ids + j + 1);
                strcpy(*(titulos + j), *(titulos + j + 1));
                strcpy(*(autores + j), *(autores + j + 1));
                *(anios + j) = *(anios + j + 1);
                strcpy(*(estados + j), *(estados + j + 1));
            }
            (*n)--;
            printf("Libro eliminado exitosamente.\n");
            return;
        }
    }
    printf("No se encontro un libro con el ID %d.\n", idBuscado);
}
 