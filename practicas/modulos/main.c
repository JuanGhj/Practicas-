#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "estudiantes.h"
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