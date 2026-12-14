
/*
# Autor: < Juan Gonzále >
# Ejercicio: practica
# Laboratorio: -
*/

// Consigna:
/*

Completa un programa en C que lea los registros de alumnos.dat y muestre cada alumno. 
Después, agrega un alumno nuevo al final del archivo sin borrar los registros existentes.

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<stdlib.h>
#include <string.h>
#include <ctype.h>
#define NCHAR 30
#define ENTRADA "alumnos.bin"
#define SALIDA "alumnos-ordenados.bin"


typedef struct {
    int dia;
    int mes;
    int anio;
} Fecha;

typedef struct {
    int id;
    char nombre[NCHAR];
    float promedio;
    Fecha ingreso;
} Alumno;
void imprimirAlumnos(Alumno* p, int cantidad) // Como solo imprime,  no hace falta pasar doble puntero
{
    int i = 0;
    printf("\nAlumnos\n Id      Nombre     promedio     Ingreso   \n\n");
    for (i = 0;i < cantidad;i++) {
        printf("%3d   %9s   %7.2f       %d/%d/%d\n", p[i].id, p[i].nombre, p[i].promedio, p[i].ingreso.dia, p[i].ingreso.mes, p[i].ingreso.anio);
    }
}
void extraerAlumnos() {
    FILE* entrada=NULL;
    Alumno* alumnos=NULL; // Variable de tipo alumno con caracter de puntero,  para posteriormente pedir memoria y que tenga el caracter de arreglo 
    int cantidad = 0;
    entrada = fopen(ENTRADA, "rb"); // -> Apertura del archivo en modo lecttura para levantar el contenido en RAM e imprimir por consola
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario de entrada\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_END); // Coloco el puntero en el final para calcular la cantidad de elemntos
    cantidad = ftell(entrada) / sizeof(Alumno);
    fseek(entrada, 0l, SEEK_SET); // Coloco el puntero al inicio
    // ---------- Pido Memoria--------//
    alumnos = (Alumno*)calloc(cantidad, sizeof(Alumno));
    if (alumnos == NULL) {
        printf("\nError al asignar memoria dinamica\n");
        exit(EXIT_FAILURE);
    }
    //-------------Levanto el archivo en RAM--------//
    fread(alumnos, sizeof(Alumno), cantidad, entrada);
    imprimirAlumnos(alumnos, cantidad);
                            
    fclose(entrada);   //Cierro archivos y libero memoria
    free(alumnos);
}
void agregarAlumno()
{
    FILE* entrada = NULL;
    Alumno alumno; // eleemnto de tipo <Alumno> para levantar en RAM un nuevo alumno y agregarlo al archivo binario
    entrada = fopen(ENTRADA, "ab+"); // apertura en modo apend binaria
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario en modo ab\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_END);
    printf("\nIngresar datos del nuevo alumno\n");
    printf("\nId:  ");
    scanf("%d", &alumno.id);
    printf("\nNombre:  ");
    scanf("%29s", alumno.nombre);
    printf("\nPromedio:  ");
    scanf("%f", &alumno.promedio);
    printf("\nIngreso\nDia:  ");
    scanf("%d", &alumno.ingreso.dia);
    printf("\nMes:  ");
    scanf("%d", &alumno.ingreso.mes);
    printf("\nA%co:  ", 164);
    scanf("%d", &alumno.ingreso.anio);

    fwrite(&alumno, sizeof(Alumno), 1, entrada);
    fclose(entrada);
}
int main(void) {
    extraerAlumnos();
    agregarAlumno();
    return 0;
}