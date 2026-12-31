#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 50

//Exercicio 12 - le n carros e mostra os que custam menos que p, ate p = 0

struct TpCarro{
	char marca[16];
	int ano;
	float preco;
};

void CadCarros(TpCarro tabCarro[TF], int &tl, int n){
	while(tl<n){
		printf("\nMarca: "); fflush(stdin);
		gets(tabCarro[tl].marca);
		printf("Ano: ");
		scanf("%d", &tabCarro[tl].ano);
		printf("Preco: ");
		scanf("%f", &tabCarro[tl].preco);
		tl++;
	}
}

void CarrosAbaixo(TpCarro tabCarro[TF], int tl, float p){
	int i, cont=0;
	for(i=0; i<tl; i++){
		if(tabCarro[i].preco < p){
			printf("%s | %d | R$ %.2f\n", tabCarro[i].marca, tabCarro[i].ano, tabCarro[i].preco);
			cont++;
		}
	}
	if(cont == 0)
		printf("Nenhum carro abaixo desse preco!\n");
}

int main(){
	TpCarro carro[TF];
	int tl=0, n;
	float p;
	do{
		printf("Quantidade de carros (1 a %d): ", TF);
		scanf("%d", &n);
	}while(n<1 || n>TF);
	CadCarros(carro, tl, n);
	printf("\nPreco maximo (0 para sair): ");
	scanf("%f", &p);
	while(p != 0){
		CarrosAbaixo(carro, tl, p);
		printf("\nPreco maximo (0 para sair): ");
		scanf("%f", &p);
	}
	getch();
	return 0;
}
