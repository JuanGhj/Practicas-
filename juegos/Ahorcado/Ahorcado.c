#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define NCHAR 30
void pedirPalabra(char string[]) {
	printf("\nIngrese la palabra para el ahorcado: ");
	scanf("%s", string);
}
void dibujo(int cantidad, char ingreso, char palabra[], int *hallados) {
	int i = 0;
	int j = 0;
	static char copia[NCHAR]="\0";
	system("cls"); // Limpio la terminal para que no se vea sobrecargada
	printf("\n   ____              ");
	printf("\n  |    |             ");
	printf("\n  |                  ");
	printf("\n  |                  ");
	printf("\n  |                  ");
	printf("\n  |                  ");
	printf("\n__|__\n\nPalabra: ");
	for (i = 0;i < cantidad;i++) {
		if (tolower(palabra[i]) == ingreso) {
			copia[i] = palabra[i];
			printf("%c ", copia[i]);
			*hallados=*hallados +1;
			copia[i+1] = '\0';
		}
		else {
				if (copia[i] == palabra[i]) {
					printf("%c ", copia[i]);
				}
				else {
					printf("_ ");
				}
		}
	}
}
void hallarPalabra(char clave[]) {
	int cantidad = 0;
	int hallados = 0;
	char c='0';
	cantidad = strlen(clave); //nBusco la cantidad de caracteres de la clave,  para poder imprimir luego los espacios correspondientes
	while(hallados!=cantidad){
		printf("\nIngrese una letra: ");
		scanf("%c", &c);
		dibujo(cantidad, c, clave, &hallados);
	}
}
int main(void) {
	char palabra[NCHAR];
	pedirPalabra(palabra);
	getchar();
	system("cls"); // Limpio la terminal,  para que el segundo jugador no sepa la palabra
	hallarPalabra(palabra);

	return 0;
}