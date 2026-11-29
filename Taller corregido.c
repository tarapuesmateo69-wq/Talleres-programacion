#include <stdio.h>
#include <string.h>

#define PRODUCTOS 5
#define INV 5

char nombres[PRODUCTOS][20];
float tiempo[PRODUCTOS];
float recursos[PRODUCTOS];
int demanda[PRODUCTOS];
int TotalProductos = 0;
int opc;
char nomI[INV][50];
float cantI[INV];
int Inv = 0;
float Consumo[PRODUCTOS][INV];

void Ingreso_inv(char nomI[][50], float cantI[], int *Inv);
void CalcularInv(char nomI[][50], float cantI[], int Inv);
float tiempoDemanda(int demanda[], float tiempo[], int TotalProductos);
void CantidadRecursos(float recurso[], int demanda[], int TotalProductos, float Consumo[][INV], int Inv, float InR[]);
void validacion_demanda(float tiempo[], float tiempo_D, int TotalProductos, int demanda[], float Consumo[][INV], char nomI[][50], int Inv, float cantI[]);
void IngresoProductos(char nombres[][20], float tiempo[], float recursos[], int demanda[], int *TotalProductos, char nomI[][50], int Inv, float Consumo[][INV]);
void modificarVariables(char nombres[][20], float tiempo[], float Consumo[][INV], int demanda[], int TotalProductos, char nomI[][50], int Inv);
void EliminarProducto(char nombres[][20], float tiempo[], float Consumo[][INV], int demanda[], int *TotalProductos, char nomI[][50], int Inv);
void mostrarProductos(char nombres[][20], float tiempo[], float Consumo[][INV], int demanda[], int TotalProductos, char nomI[][50], int Inv);

void Ingreso_inv(char nomI[][50], float cantI[], int *Inv) {
    do {
        printf("Cuantos insumos se va a manejar (max %d): ", INV);
        scanf("%d", Inv);
        while (getchar() != '\n');
        if (*Inv < 0 || *Inv > INV) {
            printf("Error: max %d\n", INV);
        }
    } while (*Inv < 0 || *Inv > INV);

    for (int i = 0; i < *Inv; i++) {
        printf("Ingrese el nombre del insumo %d: ", i + 1);
        scanf("%49s", nomI[i]);
        while (getchar() != '\n');

        do {
            printf("Ingrese la cantidad de %s: ", nomI[i]);
            scanf("%f", &cantI[i]);
            while (getchar() != '\n');
            if (cantI[i] < 0) {
                printf("Error: ingrese un numero mayor o igual a 0.\n");
            }
        } while (cantI[i] < 0);
    }

    printf("\n#\t\tInsumo\t\tCantidad\n");
    for (int i = 0; i < *Inv; i++) {
        printf("%d\t\t%-15s\t%.2f\n", i + 1, nomI[i], cantI[i]);
    }
}

void CalcularInv(char nomI[][50], float cantI[], int Inv) {
    char buscar[50];
    float Agregado = 0.0f;
    int encontrado = -1;

    if (Inv == 0) {
        printf("\n[!] No se ha registrado ningun insumo.\n");
        return;
    }

    printf("\n--- INVENTARIO DISPONIBLE ---\n");
    printf("#\t\tNombre\t\tStock\n");
    for (int j = 0; j < Inv; j++) {
        printf("%d\t\t%-15s\t%.2f\n", j + 1, nomI[j], cantI[j]);
    }

    printf("\nQue insumo quieres reponer?: ");
    scanf("%49s", buscar);
    while (getchar() != '\n');

    for (int i = 0; i < Inv; i++) {
        if (strcmp(buscar, nomI[i]) == 0) {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1) {
        printf("\n[!] No existe ese insumo en el inventario.\n");
        return;
    }

    do {
        printf("Cuanto agregas a %s?: ", nomI[encontrado]);
        scanf("%f", &Agregado);
        while (getchar() != '\n');
        if (Agregado <= 0) {
            printf("Error: valor mayor que cero.\n");
        }
    } while (Agregado <= 0);

    cantI[encontrado] += Agregado;
    printf("%s ahora tiene %.2f unidades.\n", nomI[encontrado], cantI[encontrado]);
}

void IngresoProductos(char nombres[][20], float tiempo[], float recursos[], int demanda[], int *TotalProductos, char nomI[][50], int Inv, float Consumo[][INV]) {
    (void)recursos;

    if (*TotalProductos >= PRODUCTOS) {
        printf("\n[!] Error: limite de productos alcanzado (maximo %d).\n", PRODUCTOS);
        return;
    }

    int i = *TotalProductos;
    printf("\n--- INGRESAR PRODUCTO [%d/%d] ---\n", i + 1, PRODUCTOS);
    printf("Ingrese el nombre del producto (sin espacios): ");
    scanf("%19s", nombres[i]);
    while (getchar() != '\n');

    do {
        printf("Ingrese la demanda (cantidad): ");
        scanf("%d", &demanda[i]);
        while (getchar() != '\n');
        if (demanda[i] < 0) {
            printf("Error: la demanda no puede ser negativa.\n");
        }
    } while (demanda[i] < 0);

    do {
        printf("Ingrese el tiempo en fabricarse una unidad (horas): ");
        scanf("%f", &tiempo[i]);
        while (getchar() != '\n');
        if (tiempo[i] < 0) {
            printf("Error: el tiempo no puede ser negativo.\n");
        }
    } while (tiempo[i] < 0);

    for (int j = 0; j < Inv; j++) {
        do {
            printf("Ingrese el consumo de %s por unidad: ", nomI[j]);
            scanf("%f", &Consumo[i][j]);
            while (getchar() != '\n');
            if (Consumo[i][j] < 0) {
                printf("Error: no se permiten numeros negativos.\n");
            }
        } while (Consumo[i][j] < 0);
    }

    (*TotalProductos)++;
    printf("Producto registrado correctamente.\n");
}

float tiempoDemanda(int demanda[], float tiempo[], int TotalProductos) {
    float TiempoTacumulado = 0.0;
    for (int i = 0; i < TotalProductos; i++) {
        TiempoTacumulado += demanda[i] * tiempo[i];
    }
    return TiempoTacumulado;
}

void CantidadRecursos(float recurso[], int demanda[], int TotalProductos, float Consumo[][INV], int Inv, float InR[]) {
    (void)recurso;

    for (int j = 0; j < Inv; j++) {
        InR[j] = 0.0;
    }

    for (int i = 0; i < TotalProductos; i++) {
        for (int j = 0; j < Inv; j++) {
            InR[j] += Consumo[i][j] * demanda[i];
        }
    }
}

void validacion_demanda(float tiempo[], float tiempo_D, int TotalProductos, int demanda[], float Consumo[][INV], char nomI[][50], int Inv, float cantI[]) {
    float tiempo_R = tiempoDemanda(demanda, tiempo, TotalProductos);
    float InR[INV];
    CantidadRecursos(recursos, demanda, TotalProductos, Consumo, Inv, InR);

    int Icheck = 1;

    printf("\nTiempo requerido: %.2f hrs | Tiempo disponible: %.2f hrs\n", tiempo_R, tiempo_D);
    if (tiempo_R > tiempo_D) {
        printf("Falta tiempo: %.2f horas\n", tiempo_R - tiempo_D);
    }

    printf("\n--- Validacion de Insumos ---\n");
    for (int j = 0; j < Inv; j++) {
        printf("%s -> requiere: %.2f | disponible: %.2f\n", nomI[j], InR[j], cantI[j]);
        if (InR[j] > cantI[j]) {
            Icheck = 0;
            printf("Faltan %.2f de %s\n", InR[j] - cantI[j], nomI[j]);
        }
    }

    if (tiempo_R <= tiempo_D && Icheck) {
        for (int j = 0; j < Inv; j++) {
            cantI[j] -= InR[j];
        }
        printf("\nSe cumple la demanda y se descontaron los insumos del inventario.\n");
    } else {
        printf("\nNo se cumple la demanda.\n");
    }
}

void mostrarProductos(char nombres[][20], float tiempo[], float Consumo[][INV], int demanda[], int TotalProductos, char nomI[][50], int Inv) {
    if (TotalProductos == 0) {
        printf("\n[!] No hay productos registrados.\n");
        return;
    }

    printf("\n#\tProducto\tTiempo/U\tDemanda\t\tConsumo por unidad\n");
    for (int i = 0; i < TotalProductos; i++) {
        printf("%d\t%-12s\t%.2f\t\t%d\t\t", i + 1, nombres[i], tiempo[i], demanda[i]);
        for (int j = 0; j < Inv; j++) {
            printf("%s: %.2f  ", nomI[j], Consumo[i][j]);
        }
        printf("\n");
    }
}

void modificarVariables(char nombres[][20], float tiempo[], float Consumo[][INV], int demanda[], int TotalProductos, char nomI[][50], int Inv) {
    if (TotalProductos == 0) {
        printf("\n[!] No hay productos registrados para modificar.\n");
        return;
    }

    mostrarProductos(nombres, tiempo, Consumo, demanda, TotalProductos, nomI, Inv);

    char buscar[20];
    int pos = -1;

    printf("\nIngrese el nombre exacto del producto a modificar: ");
    scanf("%19s", buscar);
    while (getchar() != '\n');

    for (int i = 0; i < TotalProductos; i++) {
        if (strcmp(buscar, nombres[i]) == 0) {
            pos = i;
            break;
        }
    }

    if (pos != -1) {
        printf("\nProducto encontrado. Ingrese los nuevos datos:\n");
        printf("Nuevo nombre: ");
        scanf("%19s", nombres[pos]);
        while (getchar() != '\n');

        do {
            printf("Nuevo tiempo por unidad: ");
            scanf("%f", &tiempo[pos]);
            while (getchar() != '\n');
        } while (tiempo[pos] < 0);

        do {
            printf("Nueva demanda: ");
            scanf("%d", &demanda[pos]);
            while (getchar() != '\n');
        } while (demanda[pos] < 0);

        for (int j = 0; j < Inv; j++) {
            do {
                printf("Consumo de %s por unidad: ", nomI[j]);
                scanf("%f", &Consumo[pos][j]);
                while (getchar() != '\n');
                if (Consumo[pos][j] < 0) {
                    printf("Ingrese un valor positivo (puede ser cero).\n");
                }
            } while (Consumo[pos][j] < 0);
        }

        printf("\nDatos del producto actualizados correctamente.\n");
    } else {
        printf("\n[!] Producto no encontrado.\n");
    }
}

void EliminarProducto(char nombres[][20], float tiempo[], float Consumo[][INV], int demanda[], int *TotalProductos, char nomI[][50], int Inv) {
    if (*TotalProductos == 0) {
        printf("\n[!] No hay productos registrados para eliminar.\n");
        return;
    }

    mostrarProductos(nombres, tiempo, Consumo, demanda, *TotalProductos, nomI, Inv);
    char buscar[20];
    int pos = -1;

    printf("\nIngrese el nombre del producto que desea eliminar: ");
    scanf("%19s", buscar);
    while (getchar() != '\n');

    for (int i = 0; i < *TotalProductos; i++) {
        if (strcmp(buscar, nombres[i]) == 0) {
            pos = i;
            break;
        }
    }

    if (pos != -1) {
        for (int i = pos; i < *TotalProductos - 1; i++) {
            strcpy(nombres[i], nombres[i + 1]);
            tiempo[i] = tiempo[i + 1];
            demanda[i] = demanda[i + 1];
            for (int j = 0; j < Inv; j++) {
                Consumo[i][j] = Consumo[i + 1][j];
            }
        }
        (*TotalProductos)--;
        printf("\nProducto eliminado correctamente.\n");
    } else {
        printf("\n[!] Producto no encontrado.\n");
    }
}

int main(void) {
    Ingreso_inv(nomI, cantI, &Inv);

    do {
        printf("\n========================================\n");
        printf("      SISTEMA DE GESTION - FABRICA      \n");
        printf("========================================\n");
        printf("1. Ingresar nuevo producto\n");
        printf("2. Mostrar productos registrados\n");
        printf("3. Calcular tiempo total de fabricacion requerido\n");
        printf("4. Calcular recursos necesarios totales\n");
        printf("5. Verificar si es posible cumplir con la demanda\n");
        printf("6. Editar datos de un producto\n");
        printf("7. Eliminar un producto\n");
        printf("8. Reponer inventario de insumos\n");
        printf("9. Salir\n");
        printf("----------------------------------------\n");
        printf("Escoja una opcion (1-9): ");

        if (scanf("%d", &opc) != 1) {
            printf("Error: ingrese un numero valido.\n");
            while (getchar() != '\n');
            opc = 0;
            continue;
        }
        while (getchar() != '\n');

        switch (opc) {
            case 1:
                IngresoProductos(nombres, tiempo, recursos, demanda, &TotalProductos, nomI, Inv, Consumo);
                break;

            case 2:
                mostrarProductos(nombres, tiempo, Consumo, demanda, TotalProductos, nomI, Inv);
                break;

            case 3:
                if (TotalProductos == 0) {
                    printf("\n[!] No hay productos registrados aun.\n");
                } else {
                    float totalT = tiempoDemanda(demanda, tiempo, TotalProductos);
                    printf("\n--> Tiempo total de fabricacion requerido: %.2f horas\n", totalT);
                }
                break;

            case 4:
                if (TotalProductos == 0) {
                    printf("\n[!] No hay productos registrados aun.\n");
                } else {
                    float InR[INV];
                    CantidadRecursos(recursos, demanda, TotalProductos, Consumo, Inv, InR);
                    printf("\n--- Insumos requeridos para la demanda ---\n");
                    for (int j = 0; j < Inv; j++) {
                        printf("# %s: requiere %.2f | disponible %.2f\n", nomI[j], InR[j], cantI[j]);
                    }
                }
                break;

            case 5:
                if (TotalProductos == 0) {
                    printf("\n[!] No hay productos registrados aun.\n");
                } else {
                    float tiempo_D;
                    printf("\nIngrese el tiempo limite disponible en la fabrica (horas): ");
                    scanf("%f", &tiempo_D);
                    while (getchar() != '\n');

                    validacion_demanda(tiempo, tiempo_D, TotalProductos, demanda, Consumo, nomI, Inv, cantI);
                }
                break;

            case 6:
                modificarVariables(nombres, tiempo, Consumo, demanda, TotalProductos, nomI, Inv);
                break;

            case 7:
                EliminarProducto(nombres, tiempo, Consumo, demanda, &TotalProductos, nomI, Inv);
                break;

            case 8:
                CalcularInv(nomI, cantI, Inv);
                break;

            case 9:
                printf("\nSaliendo del sistema. Hasta luego!\n");
                return 0;

            default:
                printf("\n[X] Opcion invalida, intente otra vez.\n");
                break;
        }

        if (opc != 9) {
            int continuar = 0;
            printf("\nDesea realizar otra operacion? (Si: 1 / No: 0): ");
            if (scanf("%d", &continuar) != 1 || continuar != 1) {
                while (getchar() != '\n');
                printf("\nSaliendo del sistema. Hasta luego!\n");
                break;
            }
            while (getchar() != '\n');
        }

    } while (1);

    return 0;
}
