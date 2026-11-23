#include<stdio.h>
#define PRODUCTOS 5
#define NOMBRE 20

char nombres [PRODUCTOS][NOMBRE];
int ocupado [PRODUCTOS] = {0,0,0,0,0,};
float precio [PRODUCTOS];



void RegistrarPoducto(){
int pos;


do
{
   printf ("Ingresar la posicion\n ");
   scanf("%d",&pos);
   if (pos < 0 || pos > 4)
   {
    printf("solo posiciones de 0 a 4\n");
   } 

} while (pos < 0 || pos > 4);

   
if (ocupado[pos] == 1)
{
    
    printf("Producto ya ingresado en la posicion:%d\n",pos);


}else {

    printf("Ingresar el nombre del producto\n");
    scanf("%s",nombres[pos]);
    ocupado[pos] = 1;
    float precio = 0.0;


}

}

void mostrarinventario () {
    int registrados=0;
     printf("\nProductos\t\tposicion\t\tnombre\t\tprecio");

     for (int i = 0; i < PRODUCTOS; i++)
     {
        registrados=1;

         if (ocupado [i] == 1 )
        {
            registrados =1;
      
        }   

        if (precio [i] <= 0)
        {
            printf("\n%d\t\t%d\t\t%s",i+1,i,nombres[i]);
        
            }else{ 
        
                printf("\n%d\t\t%d\t\t%s\t\t%.2f",i+1,i,nombres[i],precio[i]);
        
                }

    }

    if (!registrados)
    {
        printf("No existen productos registrados");
    }
}

    
void IngresarPrecios() {

    int registrados=0;

  for (int  i = 0; i < PRODUCTOS; i++)
  {
    if (ocupado[i] == 1)
    {
        registrados= 1;
    
    
      float p;
   do
   {
    printf("Ingresar precio");
    scanf("%f",&p);
    if ( p<=0)
    {
        printf("Precio no valido ,debe ser mayor que cero ");
    }
    
   } while (p<=0);

      
    p= precio[i];
    }

if (!registrados)
{
    printf("No hay prodcutos registrados");
}

  }

}

void  Mostrarmascaro (){

float record= -1.0;
int registrado =0, pos=-1;

for (int i = 0; i < PRODUCTOS; i++)
{
    if (ocupado [i]== 1 && precio[i] > 0)
    {
        registrado = 1;
    }

 if (registrado==1)
 {
    if (precio[i] > record)
    {
        record = precio[i];
        pos= i;
    }
    
 }
}

if (pos !=-1)
{

    printf("El producto : %s ,es el mas caro\n",nombres[pos]);
    printf("precio : %.2f",precio[pos]);
}

}

  
int main(int argc, char const *argv[])
{
        int opc;
    
do
{
 printf("Ingrese una opcion\n");
 printf("1.Ingresar posicion de salida y placa del vehiculo\n")    ;
 printf("2.Mostrar vehiculos\n")    ;
 printf("3.Ingresar tiempo de vehiculos\n")    ;
 printf("4.Muestre la placa y tiempo del ganador\n")    ;
 scanf("%d",&opc);


 switch (opc)
 {
 case 1:
    RegistrarPoducto();
    break;
 
case 2:
    mostrarinventario();
    break;
case 3:
   IngresarPrecios();
    break;
case 4:
   Mostrarmascaro ();
    break;

 default:
 printf("No existe esa opcion");
   break;
 }

} while (opc <= 4);





    return 0;
}

 
  




