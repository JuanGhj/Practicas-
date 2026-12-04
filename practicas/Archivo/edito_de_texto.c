#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <math.h>
#define ENTRADA "entrada.txt"
#define COPIA "copia.txt"
#define LARGO 30
void escribirArchivo()
{
	FILE* entrada;
	entrada = fopen(ENTRADA,"w+");
	char ingreso[LARGO];
	if (entrada==NULL)
	{
		printf("\nError al abrir el archivo de entrada\n");
		exit(EXIT_FAILURE);
	}
	while (scanf("%29s", ingreso) == 1 && strcmp(ingreso, "FIN") != 0)
	{
		fprintf(entrada, "%s ", ingreso);
	}
	fclose(entrada);
	entrada = fopen(ENTRADA, "a+");
	if (entrada == NULL)
	{
		printf("\nError al abrir el archivo de entrada\n");
		exit(EXIT_FAILURE);
	}
	fprintf(entrada, "%s ", "FIN");

	fclose(entrada);
}
void borrarArchivo()
{
	FILE* entrada;
	entrada = fopen(ENTRADA, "w");
	if (entrada == NULL)
	{
		printf("\nError al abrir el archivo de entrada\n");
		exit(EXIT_FAILURE);
	}
	fclose(entrada);
}
void imprimirArhivo()
{
	FILE* entrada;
	char egreso[LARGO];
	entrada = fopen(ENTRADA, "r+");
	if (entrada == NULL)
	{
		printf("\nError al abrir el archivo de entrada\n");
		exit(EXIT_FAILURE);
	}
	while (fscanf(entrada, "%s", egreso)==1)
	{
		printf("%s ", egreso);
	}
	
	fclose(entrada);
}
void corregir(char clave[LARGO], char corrector[LARGO])
{
	FILE* entrada=NULL;
	FILE* temp=NULL;
	char egreso[LARGO];
	entrada = fopen(ENTRADA, "r+");
	if (entrada == NULL)
	{
		printf("\nError al abrir el archivo de entrada\n");
		exit(EXIT_FAILURE);
	}
	temp = fopen(COPIA, "w+");
	if (temp == NULL)
	{
		printf("\nError al abrir el archivo de entrada\n");
		exit(EXIT_FAILURE);
	}
	while (fscanf(entrada, "%s", egreso) == 1)
	{
		
		if (strcmp(egreso, clave) == 0)
		{
			fprintf(temp, "%s ", corrector);
		}
		else fprintf(temp, "%s ", egreso);
	}
	//  copio el archivo temporal al archivo entrada:

	fclose(entrada);
	entrada = fopen(ENTRADA, "w+");
	if (entrada == NULL)
	{
		printf("\nError al abrir el archivo de entrada\n");
		exit(EXIT_FAILURE);
	}
	rewind(temp);
	while (fscanf(temp, "%29s", egreso)==1)
	{
		fprintf(entrada, "%29s", egreso);
	}
	fclose(entrada);
	fclose(temp);
}
int main()
{
	int opcion = 0;
	do {
		printf("Desea: \n1_Ingresar texto\n2_imprimir contenido del archivo\n3_borrar archivo\n4_corrector ortografico\n");
		scanf("%d", &opcion);
		switch (opcion)
		{
		case 0: {
			printf("\nPrograma finalizado\n");
		};break;
		case 1: {
			printf("Ingrese las lineas de tecto, Finalice con \"FIN\" + enter\n");
			escribirArchivo();
		};break;
		case 2:
		{
			imprimirArhivo();
		};break;
		case 3:
		{
			borrarArchivo();
		};break;
		case 4: {
			char cambiar[LARGO];
			char cambio[LARGO];
			printf("\nIngrese la palabra a cambiar:  ");
			scanf("%29s", cambiar);
			printf("\nIngrese la palabra corregida:  ");
			scanf("%29s", cambio);
			corregir(cambiar, cambio);
		};break;
		default: printf("\nOpcion invalida\n");break;
		}
	} while (opcion != 0);

	return 0;
}
// Erroes:
// > colocar el mismo archivo: (abri un archivo con el mismo const string)
// > Al copiar y pegar utilice el mismo const por no corregir
// > prestar atecion a los permisos con lo que abro el archivo
// > usar rewind cuando sea necesario para no reabrir el archivo
//___________________________________________________


