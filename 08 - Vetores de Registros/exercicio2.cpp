#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 30
#define LAMPADA 60

//Exercicio 2 - quantidade de lampadas de 60 W em cada comodo da casa

struct TpComodo{
	char nome[20];
	int classe, lampadas;
	float largura, comprimento, area, potencia;
};

int PotenciaClasse(int classe){
	switch(classe){
		case 1: return 15;
		case 2: return 18;
		default: return 20;
	}
}

void CadComodos(TpComodo tabCom[TF], int &tl){
	char auxNome[20];
	printf("Comodo (vazio para sair): "); fflush(stdin);
	gets(auxNome);
	while(tl<TF && strcmp(auxNome, "\0") != 0){
		strcpy(tabCom[tl].nome, auxNome);
		do{
			printf("Classe (1 a 3): ");
			scanf("%d", &tabCom[tl].classe);
		}while(tabCom[tl].classe<1 || tabCom[tl].classe>3);
		printf("Largura e comprimento (m): ");
		scanf("%f %f", &tabCom[tl].largura, &tabCom[tl].comprimento);
		tl++;
		if(tl<TF){
			printf("\nComodo (vazio para sair): "); fflush(stdin);
			gets(auxNome);
		}
	}
}

void Calcular(TpComodo &c){
	c.area = c.largura*c.comprimento;
	c.potencia = c.area*PotenciaClasse(c.classe);
	c.lampadas = (int)(c.potencia/LAMPADA);
	//se sobrou um pedaco precisa de mais uma lampada
	if(c.lampadas*LAMPADA < c.potencia)
		c.lampadas++;
}

int main(){
	TpComodo comodo[TF];
	int tl=0, i, totlamp=0;
	float totpot=0;
	CadComodos(comodo, tl);
	clrscr();
	for(i=0; i<tl; i++){
		Calcular(comodo[i]);
		printf("%s | Area: %.2f m2 | Potencia: %.2f W | Lampadas: %d\n", comodo[i].nome, comodo[i].area, comodo[i].potencia, comodo[i].lampadas);
		totlamp = totlamp + comodo[i].lampadas;
		totpot = totpot + comodo[i].potencia;
	}
	printf("\nTotal de lampadas: %d\nTotal de potencia: %.2f W\n", totlamp, totpot);
	getch();
	return 0;
}
