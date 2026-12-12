/*
Listas enlazada usando nodos
*/
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
typedef struct Nodo
{
	int valor;
	struct Nodo* siguiente; // Autoreferencia 
}Nodo;
void generaLista(Nodo** cabeza)
{
	*cabeza = NULL;
}
void imprimirLista(Nodo* lista)
{
	Nodo* actual = lista;
	while (actual != NULL)
	{
		printf("%d ->", actual->valor);
		actual = actual->siguiente;
	}
	printf(" NULL\n");
}
void agregarElemento(Nodo** p, int valor)
{
	Nodo* nuevo;
	nuevo = (Nodo*)malloc(sizeof(Nodo)); // Pido memeoria para 1 nodo con malloc
	if (nuevo == NULL) {
		printf("Error al asignar memoria\n");
		exit(EXIT_FAILURE);
	}
	nuevo->valor = valor;
	nuevo->siguiente = *p;

	*p = nuevo;
}
void pedirValor(int* a)
{
	scanf("%d", a);
}
void liberarMemoria(Nodo** p)
{
	Nodo* actual;

	actual = *p;
	while (actual != NULL) {
		Nodo* siguiente = actual->siguiente;
		free(actual); // libero memoria del nodo ya copiado
		actual = siguiente; // Luego de liberar el nodo al que apunta actual, la variable actual pocede a apuntar al siguiente elemnto
	}
	*p = NULL; // no es necesario pero es una buena practica
}

void agregarAlFinal(Nodo** p, int valor) {
	Nodo* temp;
	temp = (Nodo*)malloc(sizeof(Nodo)); // Pido memeoria para 1 nodo con malloc
	if (temp == NULL) {
		printf("Error al asignar memoria\n");
		exit(EXIT_FAILURE);
	}
	temp->siguiente = NULL;
	temp->valor = valor;
	Nodo* actual;
	actual = *p;

	if (*p == NULL) {
		*p = temp;
		return;
	} // Este condicional se da en caso de que la lista este vacia (por ejemplo recien vaciada)
	while (actual->siguiente != NULL) {
		actual = actual->siguiente;
	}
	actual->siguiente = temp;

}
void menu(){
	printf("\nDesea: \n");
	printf("0_Salir\n");
	printf("1_Agregar un elemento al inicio de la lista\n");
	printf("2_Imprimir\n");
	printf("3_Vaciar lista\n");
	printf("4_Agregar un elemento al final de la lista\n");
	printf("5_Contar nodos\n");
}
int contarNodos(Nodo**p) {
	Nodo* actual;
	int contador = 1;
	actual = *p;
	if (*p == NULL){ // se da en caso de que la lista este vacia (Por ejemplo recien vaciada)
		return 0;
		}
	while (actual->siguiente != NULL) {
		actual = actual->siguiente;
		contador++;
	}
	return contador;
}
int main(void)
{
	Nodo* cabeza;
	int valor;
	int opcion = 0;
	generaLista(&cabeza);


	do {
		menu();
		scanf("%d", &opcion);
		switch (opcion)
		{
		case 0:
		{
			printf("\nPrograma finalizado\n\n");
		};break;
		case 1:
		{
			printf("\nIngresar un nuevo valor: ");
			pedirValor(&valor);
			agregarElemento(&cabeza, valor);
		};break;
		case 2:
		{
			imprimirLista(cabeza);
		};break;
		case 3:
		{
			liberarMemoria(&cabeza);         // si bien uso esta funcion para liberar memoria,  lo que hace en si es 
			// liberar la memoria pedida elemento a elemento,  e igualar el primer 
			// elemento a NULL,  por lo que sirve para vaciar la lista enlazada


		};break;
		case 4:
		{
			printf("\nIngresar un nuevo valor: ");
			pedirValor(&valor);
			agregarAlFinal(&cabeza, valor);
		};break;
		case 5: {
			printf("Se tienen %d nodos", contarNodos(&cabeza));
		};break;
		default:
		{
			printf("\nOpcion invalida");
		};break;
		}
	} while (opcion != 0);
	printf("Lista generada: \n");
	imprimirLista(cabeza);

	liberarMemoria(&cabeza); // Libero memoria
	return 0;
}