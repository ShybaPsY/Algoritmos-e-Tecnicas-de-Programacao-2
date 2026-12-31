#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TFL 20
#define TFC 15

//Exercicio 1 - reservas de um teatro com 20 filas de 15 poltronas
//1 = ocupada, 0 = livre

void Inicializar(int lugar[TFL][TFC]){
	int i, j;
	for(i=0; i<TFL; i++){
		for(j=0; j<TFC; j++){
			lugar[i][j] = 0;
		}
	}
}

int PosicaoValida(int fila, int poltrona){
	if(fila>=1 && fila<=TFL && poltrona>=1 && poltrona<=TFC)
		return 1;
	else
		return 0;
}

void Reservar(int lugar[TFL][TFC]){
	int fila, poltrona;
	clrscr();
	printf("** Reserva de Poltronas **\n");
	printf("\nFila (1 a %d, 0 para sair): ", TFL);
	scanf("%d", &fila);
	while(fila != 0){
		printf("Poltrona (1 a %d): ", TFC);
		scanf("%d", &poltrona);
		if(PosicaoValida(fila, poltrona) == 0)
			printf("Lugar invalido!\n");
		else{
			if(lugar[fila-1][poltrona-1] == 1)
				printf("Essa poltrona ja esta ocupada!\n");
			else{
				lugar[fila-1][poltrona-1] = 1;
				printf("Poltrona reservada!\n");
			}
		}
		printf("\nFila (1 a %d, 0 para sair): ", TFL);
		scanf("%d", &fila);
	}
}

void ContarPoltronas(int lugar[TFL][TFC], int &livres, int &ocupadas){
	int i, j;
	livres = 0;
	ocupadas = 0;
	for(i=0; i<TFL; i++){
		for(j=0; j<TFC; j++){
			if(lugar[i][j] == 1)
				ocupadas++;
			else
				livres++;
		}
	}
}

void ExibirMapa(int lugar[TFL][TFC]){
	int i, j;
	printf("\n** Mapa de Ocupacao **\n\n  ");
	for(j=0; j<TFC; j++){
		printf("%d ", j+1);
	}
	for(i=0; i<TFL; i++){
		printf("\n%d ", i+1);
		for(j=0; j<TFC; j++){
			printf("%d ", lugar[i][j]);
		}
	}
	printf("\n");
}

void ConsultarPoltrona(int lugar[TFL][TFC]){
	int fila, poltrona;
	printf("\n** Consulta de Poltrona **\n");
	printf("Fila: ");
	scanf("%d", &fila);
	printf("Poltrona: ");
	scanf("%d", &poltrona);
	if(PosicaoValida(fila, poltrona) == 0)
		printf("Lugar invalido!\n");
	else{
		if(lugar[fila-1][poltrona-1] == 1)
			printf("A poltrona esta OCUPADA\n");
		else
			printf("A poltrona esta LIVRE\n");
	}
}

int main(){
	int lugar[TFL][TFC], livres, ocupadas;
	Inicializar(lugar);
	Reservar(lugar);
	ContarPoltronas(lugar, livres, ocupadas);
	printf("\nPoltronas livres: %d\nPoltronas ocupadas: %d\n", livres, ocupadas);
	ExibirMapa(lugar);
	ConsultarPoltrona(lugar);
	getch();
	return 0;
}
