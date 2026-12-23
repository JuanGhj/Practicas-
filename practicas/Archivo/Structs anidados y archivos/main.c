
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
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define NCHAR 30
#define ENTRADA "alumnos.bin"
#define SALIDA "alumnos-ordenados.bin"
#define SALIDA2 "Alumnos.txt"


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
void exportarAtxt()
{
    FILE* salida;
    salida = fopen(SALIDA2, "w"); // aprwetura del archivo en modo escritura (permite la sobreescritura para podes esitar todos los alumnos)
    if (salida == NULL) {
        printf("\nError al abrir el archivo de salida txt en modo escritura\n");
        exit(EXIT_FAILURE);
    }

    //-----------------------------------------------------------------------------------------> Levanto el archivo binario
    Alumno* alumnos = NULL;
    FILE* entrada = NULL;
    int cantidad = 0;
    int i = 0;
    entrada = fopen(ENTRADA, "rb"); // apertura en modo lectura binaria
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario en modo ab\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_END); // coloco el puntero al final del archivo para calcular la cantidad de alumnos
    cantidad = ftell(entrada) / sizeof(Alumno);
    // pido memoria sabiendo la cantidad de contactos para levantarlos en RAM
    alumnos = (Alumno*)calloc(cantidad, sizeof(Alumno));
    if (alumnos == NULL) {
        printf("\nError al asiganar memoria dinamica\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_SET); // posiciono el puntero al inicio del archivo para leerlo
    fread(alumnos, sizeof(Alumno), cantidad, entrada);
    //-----------------------------------------------------------------------------------------
    fclose(entrada);
    for (i = 0;i < cantidad;i++) {
        fprintf(salida, "%d %s %.2f %d %d %d\n", alumnos[i].id, alumnos[i].nombre, alumnos[i].promedio, alumnos[i].ingreso.dia, alumnos[i].ingreso.mes, alumnos[i].ingreso.anio); // exporto en el txt los alumnos levantados en ram
    }
    printf("\nArchivo de texto creado con exito\n");
    fclose(salida);
    free(alumnos);
}
void imprimirAlumnos() // Como solo imprime,  no hace falta pasar doble puntero
{
    int i = 0;
    int cantidad = 0;
    FILE* entrada = NULL;
    Alumno* alumnos = NULL; // Variable de tipo alumno con caracter de puntero,  para posteriormente pedir memoria y que tenga el caracter de arreglo 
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
    //-------------------Imprimo--------------------//
    printf("\nAlumnos\n Id      Nombre     promedio     Ingreso   \n\n");
    for (i = 0;i < cantidad;i++) {
        printf("%3d   %9s   %7.2f       %d/%d/%d\n", alumnos[i].id, alumnos[i].nombre, alumnos[i].promedio, alumnos[i].ingreso.dia, alumnos[i].ingreso.mes, alumnos[i].ingreso.anio);
    }
    fclose(entrada);   //Cierro archivos y libero memoria
    free(alumnos);
}
int buscarPorId(int clave)
{
    int i = 0;
    int cantidad = 0;
    Alumno* alumnos = NULL;
    FILE* entrada = NULL;
    entrada = fopen(ENTRADA, "rb+"); // apertura en modo lectura binaria
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario en modo ab\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_END); // coloco el puntero al final del archivo para calcular la cantidad de alumnos
    cantidad = ftell(entrada) / sizeof(Alumno);
    // pido memoria sabiendo la cantidad de contactos para levantarlos en RAM
    alumnos = (Alumno*)calloc(cantidad, sizeof(Alumno));
    if (alumnos == NULL) {
        printf("\nError al asiganar memoria dinamica\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_SET); // posiciono el puntero al inicio del archivo para leerlo
    fread(alumnos, sizeof(Alumno), cantidad, entrada);
    for (i = 0;i < cantidad;i++) {
        if (alumnos[i].id == clave) {
            fclose(entrada); // en caso de ser encontrado el alumno, libero memoria y cierro los archivos
            free(alumnos);
            return i;
        }
    }
    fclose(entrada); // en caso de no ser encontrado el alumno, libero memoria y cierro los archivos
    free(alumnos);
    return -1;
}

void volverApedirId(int *id){
    printf("\nId repetido\nIngrese un nuevo Id: ");
    scanf("%d", id);

}
//------------------------------------------------------------------------------------------------
void agregarAlumno()
{
    FILE* entrada = NULL;
    int repetido = 0;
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
   repetido= buscarPorId(alumno.id);
   while (repetido != -1) { // mientras se halle un id (repetido) se vuelve a pedir id
       volverApedirId(&alumno.id);
       repetido = buscarPorId(alumno.id); // necesaria para alterar el valor de la variable "repetido",  sino nunca sale del bucle while
    }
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
int buscarPorNombre(char clave[NCHAR])
{
    int i = 0;
    int j = 0;
    int cantidad = 0;
    char copia1[NCHAR]; // -> variable auxiliar para pasar la clave a minusculas
    char copia2[NCHAR];
    Alumno* alumnos = NULL;
    FILE* entrada = NULL;
    entrada = fopen(ENTRADA, "rb"); // apertura en modo lectura binaria
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario en modo ab\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_END); // coloco el puntero al final del archivo para calcular la cantidad de alumnos
    cantidad = ftell(entrada) / sizeof(Alumno);
    // pido memoria sabiendo la cantidad de contactos para levantarlos en RAM
    alumnos = (Alumno*)calloc(cantidad, sizeof(Alumno));
    if (alumnos == NULL) {
        printf("\nError al asiganar memoria dinamica\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_SET); // posiciono el puntero al inicio del archivo para leerlo
    fread(alumnos, sizeof(Alumno), cantidad, entrada);

    strcpy(copia1, clave); // copio la clave
    i = 0;
    while (copia1[i] != '\0') {
        copia1[i] = tolower(copia1[i]);
        i++;
    }
    copia1[i] = '\0'; // Agrego el terminador a mano

    for (i = 0;i < cantidad;i++) {
        strcpy(copia2, alumnos[i].nombre); // Copia de los nombre de arreglo
        j = 0;
        while (copia2[j] != '\0') {
            copia2[j] = tolower(copia2[j]);
            j++;
        }
        copia2[j] = '\0'; // agrego el terminador a mano
        if (strcmp(copia2, copia1) == 0) {
            fclose(entrada);
            free(alumnos);
            return i;
        }
    }
    fclose(entrada);
    free(alumnos);
    return -1;
}
//------------------------------------------------------------------------------------------------
void iprimirCoincidencia(int hallado) {
    int i = 0;
    int cantidad = 0;
    FILE* entrada = NULL;
    Alumno* alumnos = NULL; // Variable de tipo alumno con caracter de puntero,  para posteriormente pedir memoria y que tenga el caracter de arreglo 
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
    printf("Concidencia: ");
    fread(alumnos, sizeof(Alumno), cantidad, entrada);
    //-------------------Imprimo--------------------//
    printf("%3d   %9s   %7.2f       %d/%d/%d\n", alumnos[hallado].id, alumnos[hallado].nombre, alumnos[hallado].promedio, alumnos[hallado].ingreso.dia, alumnos[hallado].ingreso.mes, alumnos[hallado].ingreso.anio);

    fclose(entrada);   //Cierro archivos y libero memoria
    free(alumnos);

}
void eliminarAlumno(int eliminar) {
    //-----------------------------------------------------------------------------------------> Levanto el archivo binario
    Alumno* alumnos = NULL;
    FILE* entrada = NULL;
    int cantidad = 0;
    int i = 0;
    entrada = fopen(ENTRADA, "rb"); // apertura en modo lectura binaria
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario en modo ab\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_END); // coloco el puntero al final del archivo para calcular la cantidad de alumnos
    cantidad = ftell(entrada) / sizeof(Alumno);
    // pido memoria sabiendo la cantidad de contactos para levantarlos en RAM
    alumnos = (Alumno*)calloc(cantidad, sizeof(Alumno));
    if (alumnos == NULL) {
        printf("\nError al asiganar memoria dinamica\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_SET); // posiciono el puntero al inicio del archivo para leerlo
    fread(alumnos, sizeof(Alumno), cantidad, entrada);
    //-----------------------------------------------------------------------------------------

    for (i = eliminar; i < cantidad; i++) {
        alumnos[i] = alumnos[i + 1];
    }
    cantidad = cantidad - 1; // los ultimos elementos son iguales,  debo restar un elemento para que estos nos se repitan,  ademas de que al eliminar un elemnto de la lista,  debe haber una reduccion
    fclose(entrada);
    entrada = fopen(ENTRADA, "wb");
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario de entrada en odo escritura binaria\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_SET);
    fwrite(alumnos, sizeof(Alumno), cantidad, entrada); // Sobreescritura del archivo binario
    //-----------Cierro el archivo y librero memoria-------//
    free(alumnos);
    fclose(entrada);
    printf("\nAlumno eliminado con exito\n");
}

volatile ordenarPorId() { // Esta funcion sirve para mantener un orden (1-99),  al eliminar o agregar un nuevo alumno
    //-----------------------------------------------------------------------------------------> Levanto el archivo binario
    Alumno* alumnos = NULL;
    FILE* entrada = NULL;
    int cantidad = 0;
    int i = 0;
    entrada = fopen(ENTRADA, "rb"); // apertura en modo lectura binaria
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario en modo ab\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_END); // coloco el puntero al final del archivo para calcular la cantidad de alumnos
    cantidad = ftell(entrada) / sizeof(Alumno);
    // pido memoria sabiendo la cantidad de contactos para levantarlos en RAM
    alumnos = (Alumno*)calloc(cantidad, sizeof(Alumno));
    if (alumnos == NULL) {
        printf("\nError al asiganar memoria dinamica\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_SET); // posiciono el puntero al inicio del archivo para leerlo
    fread(alumnos, sizeof(Alumno), cantidad, entrada);
    //-----------------------------------------------------------------------------------------> Ordenación
    int pasada = 0;
    int j = 0;
    Alumno temp;
    for (pasada = 0;pasada < cantidad;pasada++) {
        temp = alumnos[pasada];
        j = pasada - 1;
        while (j >= 0 && temp.id < alumnos[j].id) {
            alumnos[j + 1] = alumnos[j];
            j--;
        }
        alumnos[j + 1] = temp;
    }
    fclose(entrada);
    entrada = fopen(ENTRADA, "wb");
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario de entrada en modo escritura\n");
        exit(EXIT_FAILURE);
    }
    fwrite(alumnos, sizeof(Alumno), cantidad, entrada);

    fclose(entrada);
    free(alumnos);
}

volatile ordenarPorNotas() { // Esta funcion sirve para mantener un orden (1-99),  al eliminar o agregar un nuevo alumno
    //-----------------------------------------------------------------------------------------> Levanto el archivo binario
    Alumno* alumnos = NULL;
    FILE* salida = NULL;
    FILE* entrada = NULL;
    int cantidad = 0;
    int i = 0;
    entrada = fopen(ENTRADA, "rb"); // apertura en modo lectura binaria
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario en modo ab\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_END); // coloco el puntero al final del archivo para calcular la cantidad de alumnos
    cantidad = ftell(entrada) / sizeof(Alumno);
    // pido memoria sabiendo la cantidad de contactos para levantarlos en RAM
    alumnos = (Alumno*)calloc(cantidad, sizeof(Alumno));
    if (alumnos == NULL) {
        printf("\nError al asiganar memoria dinamica\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_SET); // posiciono el puntero al inicio del archivo para leerlo
    fread(alumnos, sizeof(Alumno), cantidad, entrada);
    //-----------------------------------------------------------------------------------------> Ordenación
    int pasada = 0;
    int j = 0;
    Alumno temp;
    for (pasada = 0;pasada < cantidad;pasada++) {
        temp = alumnos[pasada];
        j = pasada - 1;
        while (j >= 0 && temp.promedio > alumnos[j].promedio) {
            alumnos[j + 1] = alumnos[j];
            j--;
        }
        alumnos[j + 1] = temp;
    }
    fclose(entrada);
    salida = fopen(SALIDA, "wb");
    if (salida == NULL) {
        printf("\nError al abrir el archivo binario de entrada en modo escritura\n");
        exit(EXIT_FAILURE);
    }
    fwrite(alumnos, sizeof(Alumno), cantidad, salida);

    fclose(salida);
    free(alumnos);
}


void editarConatctos(int editar)
{

    // levanto los contactos existentes
    int cantidad=0;
    int i = 0;
    Alumno *alumnos=NULL; // caracter de puntero, para poder hacer un arreglo
    FILE* entrada=NULL;
    entrada = fopen(ENTRADA, "rb"); // apertura en modo lectura binaria
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario\n");
        exit(EXIT_FAILURE);
    }
    fseek(entrada, 0l, SEEK_END);
    cantidad = ftell(entrada) / sizeof(Alumno); 
    //fseek(entrada, 0l, SEEK_END);
    // pido memoria para el areglo dinamico
    alumnos = (Alumno*)calloc(cantidad, sizeof(Alumno));
    if (alumnos == NULL) {
        printf("\nError al asignar memoria dinamica\n");
        exit(EXIT_FAILURE);
    }
    // levanto el archivo binario en Ram 
    fseek(entrada, 0l, SEEK_SET); // muevo el puntero al inicio del archivo para poder leer todos los elementos
    fread(alumnos, sizeof(Alumno), cantidad, entrada);
   
    fclose(entrada); // cierro y vuelvo a abrir el archivo, pero en modo escritura,  para sobreescribir su contenido
    entrada = fopen(ENTRADA, "wb"); // apertura en modo escritura binaria para sobreeescribir el archivo ya existente
    if (entrada == NULL) {
        printf("\nError al abrir el archivo binario\n");
        exit(EXIT_FAILURE);
    }
    // edito el contacto pasador por parametro
    printf("\nNuevo Id:  ");
    scanf("%d", &alumnos[editar].id);
    printf("\nNuevo Nombre:  ");
    scanf("%29s",alumnos[editar].nombre);
    printf("\nNuevo Promedio:  ");
    scanf("%f", &alumnos[editar].promedio);
    printf("\nNuevo ingreso:\nDia:   ");
    scanf("%d", &alumnos[editar].ingreso.dia);
    printf("\nMes: ");
    scanf("%d", &alumnos[editar].ingreso.mes);
    printf("\nA%co ", 164);
    scanf("%d", &alumnos[editar].ingreso.anio);
    // paso los alumnos editados en ram, al archivo binario
    fwrite(alumnos, sizeof(Alumno), cantidad, entrada);

    // librero memoria y cierro los archivso
    free(alumnos);
    fclose (entrada);
}
int main(void) {
    int opcion = 0;
    do {
        {
            printf("\nSellecione:\n");
            printf("0 para salir\n");
            printf("1 para agregar un alumno\n");
            printf("2 para imprimir los alumnos existentes\n");
            printf("3 para buscar un alumno\n");
            printf("4 para eliminar un alumno\n");
            printf("5 para ordenar por notas y pasar a otro archivo binario\n");
            printf("6 para exportar a txt\n");
            printf("7 para editar un contacto existente\n");
        }
        scanf("%d", &opcion);
        switch (opcion) {
        case 0: {
            printf("\nPrograma finalizado\n");
        };break;
        case 1: {
            agregarAlumno();
            ordenarPorId();
        };break;

        case 2: {
            imprimirAlumnos();
        };break;
        case 3: {
            int opcion1 = 0;
            int buscar = 0;
            int hallado = 0;
            char clave[NCHAR];
            printf("Desea buscar un alumno por Id(1) o por nombre (2)\n");
            scanf("%d", &opcion1);
            switch (opcion1) {
            case 1: {
                printf("Ingrese un id para comenzar la busqueda:  ");
                scanf("%d", &buscar);
                hallado = buscarPorId(buscar);
                if (hallado != -1) {
                    iprimirCoincidencia(hallado);
                }
                else {
                    printf("\nAlumno con Id: %d no encontrado", buscar);
                }
            };break;
            case 2: {
                printf("Ingrese un nombre para comenzar la busqueda:  ");
                scanf("%29s", clave);
                hallado = buscarPorNombre(clave);
                if (hallado != -1) {
                    iprimirCoincidencia(hallado);
                }
                else {
                    printf("\nAlumno \"%s\" no encontrado", clave);
                }
            }
            };break;
        case 4: {
            int opcion2 = 0;
            int eliminado = 0;
            char nombre[NCHAR];
            int eliminar = 0;
            printf("Eliminar Por nombre (0) o por Id (1)\n");
            scanf("%d", &opcion2);
            switch (opcion2) {
            case 0: {
                printf("\nIngrese un nombre para eliminar el alumno:  ");
                scanf("%29s", nombre);
                eliminado = buscarPorNombre(nombre);
                if (eliminado != -1) {
                    eliminarAlumno(eliminado);
                    ordenarPorId();
                }
                else {
                    printf("\nAlumno %s no encontrado\n", nombre);
                }
            };break;
            case 1: {
                printf("\nIngrese un id para eliminar el alumno:  ");
                scanf("%d", &eliminar);
                eliminado = buscarPorId(eliminar);
                if (eliminado != -1) {
                    eliminarAlumno(eliminado);
                    ordenarPorId();
                }
                else {
                    printf("Alumno con Id: %d no encontrado", eliminar);
                }
            };break;
            default: {
                printf("\nOpcion invalida\n");
            };break;
            }
        };break;
        case 5: {
            ordenarPorNotas();
        };break;
        case 6: {
            exportarAtxt();
        };break;
        case 7: {
            int editar=0;
            int hallado = 0;
            printf("\nQue contacto desa editar\ningrese un id\n");
            scanf("%d", &editar);
           hallado= buscarPorId(editar); // verifico que el alumno a editar exista
           if (hallado != -1) {
               editarConatctos(hallado); // -> le paso por parametro la ubicacion en el arreglo del contacto a editar
           }
           else {
               printf("\Alumno con Id: %d no hallado\n", editar);
           }
        };break;
        default: {
            printf("\nOpcion invalida\n");
        };break;
        }
        }
    } while (opcion != 0);
    //  agregarAlumno();
    return 0;
}


// Notas a tener en cuenta:
/*
# considerar hacer una funcion para no tener que escibir siempre lo mismo en cada fucion

# no es nesesario pero considerar editar por nombre

*/