#ifndef ESTUDIANTES_H
#define ESTUDIANTES_H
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
void imprimirEstudiantes(FILE* entrada); // prototipo de la funcion para imprimir estudiantes
void ordenarPorNombre(); // prototipo para ordenar los estudiantes

#endif