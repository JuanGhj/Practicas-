#ifndef TAREA_H // si tarea no esta fefinida, definir;
#define TAREA_H
#define LARGO 60
typedef struct {
	int id;
	char descripcion[LARGO];
	int prioridad; // 1 a 3
}Tarea;

void imprimirTarea(Tarea t); // prototipo de funcion
#endif