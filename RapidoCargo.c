

/*"Necesitamos un programa en C para controlar los envíos diarios de nuestra agencia, RápidoCargo. Como aún no manejamos estructuras complejas, queremos que todo se resuelva con arreglos, funciones y punteros.

Cada día procesamos como máximo 8 paquetes. De cada paquete nos interesa guardar:


Un código numérico único para identificarlo.

El peso en kilogramos (número decimal).

El estado del envío: 0 si está en bodega o 1 si ya salió a reparto.

Con eso necesitamos poder:

Registrar un nuevo paquete (cuidando no pasar de 8 y que el código no esté repetido).

Cambiar el estado de un paquete buscando su código (si está en 0, pasarlo a 1, o viceversa).

Calcular el peso total de todos los paquetes registrados y mostrar cuántos hay en bodega y cuántos en reparto.

Listar todos los paquetes registrados con su código, peso y estado."*/
#include <stdio.h>
#define MAX 8

int ID [MAX];
float peso[MAX];
int estado [MAX];
int Tpaquetes =0;

void Registrar (int *ID ,float *peso,int *estado,int *Tpaquetes ){
 int ID_nuevo = 0 ;
 int repetido = 0;
 int c;
    
    if (*Tpaquetes >= MAX)
    {
        printf("Bodega llena");
       return;
    }
    

    do
    {
        repetido=0;
        printf("Ingrese el codigo de el paquete");
        scanf("%d",&ID_nuevo);

        for (int i = 0; i < *Tpaquetes; i++)
        {
         if (ID_nuevo == *(ID + i) )
        {
        repetido=1;
        }  
        }

        if (repetido==1)
        {
        printf("Codigo Repetido: Ingrese de nuevo el codigo");
        scanf("%d",&ID_nuevo);
        }  
    
        } while (repetido==1);
    
    *(ID + *Tpaquetes) = ID_nuevo;
    
       do
       {
         printf("Ingrese el peso del paquete");
        scanf("%f",peso + *Tpaquetes);
        if (*(peso + *Tpaquetes) < 0 )
        {
            printf("Ingrese de nuevo: cantidaddes mayores a cero");
        }
       } while (*(peso + *Tpaquetes) < 0 );

       do
       {
        printf("Ingrese el estado del paquete 1 = ya vendido, 0 = en stock ");
        while (scanf("%d", estado + *Tpaquetes) != 1) {
        printf("Entrada no valida. Intenta de nuevo: ");
        while ((c = getchar()) != '\n' && c != EOF) {}}
       } while (*(estado + *Tpaquetes ) != 0 || *(estado + *Tpaquetes ) !=1  );
       
    
    (*Tpaquetes)++;
}




void Cambioestado (char *estado,int Tpaquetes,int*ID ){

    int buscar[20];
    int pos = -1 ;

    if (Tpaquetes == 0)
    {
        printf("No hay paquetes ingresados");
        return;
    }
    
    for (int i = 0; i < Tpaquetes; i++)
    {
        if (*(ID + i)== buscar)
        {
          pos = i;
          break;
         } 
    }
    if (pos != -1)
    {
     *(estado + pos);
    
    }
    
}   

int main(int argc, char const *argv[])
{
    

    
    return 0;
}
