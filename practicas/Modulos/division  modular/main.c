#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tarea.h"
int main(void)
{
	Tarea t; // declaro el elemento struct t
	char c;
	printf("Ingrese el numero de tarea:  ");
	scanf("%d", &t.id);
	c=getchar(); // limpio el buffer del \n
	printf("Ingrese la descripcion de la tarea:  ");
	gets_s(t.descripcion, LARGO);
	//strcpy(t.descripcion, "Estudiar punteros");
	printf("Ingrese la prioridad de la tarea:  ");
	scanf("%d", &t.prioridad);
	imprimirTarea(t);

	return 0;
}