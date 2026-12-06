#include <stdio.h>
#include "tarea.h"
void imprimirTarea(Tarea t)
{
	printf("%d - %s  (prioridad %d ) \n", t.id, t.descripcion, t.prioridad);
}