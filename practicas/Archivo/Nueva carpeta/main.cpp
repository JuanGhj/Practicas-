#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#define NCHAR 81
#define ENTRADA "estudiantes.bin"
#define SALIDA "estudiantes_ordenados.bin"
typedef struct
{
	int dia;
	int mes;
	int anio;
}Fecha;
typedef struct
{
	char nombre[NCHAR];
	char apellido[NCHAR];
	int nota;
	char carrera[NCHAR];
	Fecha egreso;
}Estudiante;
void imprimirEstudiantes(FILE*entrada)
{
	Estudiante alumno;
	int cantidad = 0;
	int i=0;
	//calculo la cantidad de alumnos
	fseek(entrada, 0l, SEEK_END); // posiciono el puntero al final del archivo
	cantidad = ftell(entrada) / sizeof(Estudiante);
	fseek(entrada, 0l, SEEK_SET); // posiciono el puntero al inicio del archivo
	printf("\n  Nombre     Apellido   Nota    carrera       egreso\n\n");
	for (i = 0;i < cantidad;i++)
	{
		
		fread(&alumno, sizeof(Estudiante), 1, entrada);
		printf("%10s %10s %4d %13s  %4d/%d/%d\n", alumno.nombre, alumno.apellido, alumno.nota,alumno.carrera, alumno.egreso.dia, alumno.egreso.mes, alumno.egreso.anio);
	}
}
void ordenarPorNombre()
{
	Estudiante* alumno; // le asigno el caracter de puntero para poder definir un arreglo dinamico, para ordenar en RAM
	FILE* entrada = NULL;
	FILE* salida = NULL;
	int cantidad = 0;
	int i = 0;
	entrada = fopen(ENTRADA, "rb");
	if (entrada == NULL)
	{
		printf("\nError al abrir el archivo de entrada\n");
		exit(EXIT_FAILURE);
	}

	//calculo la cantidad de alumnos
	fseek(entrada, 0l, SEEK_END); // posiciono el puntero al final del archivo
	cantidad = ftell(entrada) / sizeof(Estudiante);
	fseek(entrada, 0l, SEEK_SET); // posiciono el puntero al inicio del archivo
	//pedir de memoria
	//------------------------------------------------------------------------
	alumno = (Estudiante*)calloc(cantidad, sizeof(Estudiante));
	if (alumno == NULL)
	{
		printf("\nError al asignar memoria dinamica\n");
		exit(EXIT_FAILURE);
	}
	fread(alumno, sizeof(Estudiante), cantidad, entrada);
	//Ordenacion
	int j = 0;
	int pasada = 0;
	Estudiante temp;
	for (pasada = 0;pasada < cantidad;pasada++)
	{
		j = pasada - 1;
		temp = alumno[pasada];
		while (j >= 0 && strcmp(temp.nombre, alumno[j].nombre) < 0)
		{
			alumno[j+1] = alumno[j];
			j--;
		}
		alumno[j + 1] = temp;
	}
	//---------------------------------------->cargar los alumnos ordenados en un archivo nuevo
	 
	salida = fopen(SALIDA, "wb+");
	if (salida == NULL)
	{
		printf("\nError al abrir el archivo de entrada\n");
		exit(EXIT_FAILURE);
	}
	fwrite(alumno, sizeof(Estudiante), cantidad, salida);
	// ---------------------------------------> impresion de estudiantes ordenados
	printf("\nAlumnos ordenados alfabeticamente (A-Z)\n");
	imprimirEstudiantes(salida);
	//----------------------------> cierre de archicos y liberacion de memoria pedida
	free(alumno);
	fclose(entrada);
	fclose (salida);
}
int main()
{
	FILE* entrada;
	entrada = fopen(ENTRADA, "rb"); // Apertura del arcbhivo en modo lectura binaria
	if (entrada == NULL)
	{
		printf("\nError al abrir el achivo de entrada\n");
		exit(EXIT_FAILURE);
	}
	imprimirEstudiantes(entrada);
	fclose(entrada); // cierro el archivo de entrada
	ordenarPorNombre();
	return 0;
}