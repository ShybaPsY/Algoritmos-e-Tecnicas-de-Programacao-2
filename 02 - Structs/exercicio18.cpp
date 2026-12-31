#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TFV 5
#define TFA 5

//Exercicio 18 - fluxo de voos, os aeroportos tem codigo de 0 a 4

struct TpVoo{
	int origem, destino;
};

struct TpAeroporto{
	int codigo, saem, chegam;
};

int LerAeroporto(char texto[20]){
	int cod;
	do{
		printf("%s (0 a %d): ", texto, TFA-1);
		scanf("%d", &cod);
		if(cod<0 || cod>=TFA)
			printf("Aeroporto nao existe!\n");
	}while(cod<0 || cod>=TFA);
	return cod;
}

void CadVoos(TpVoo tabVoo[TFV], int &tl){
	while(tl<TFV){
		printf("\n** Voo %d **\n", tl+1);
		tabVoo[tl].origem = LerAeroporto("Origem");
		tabVoo[tl].destino = LerAeroporto("Destino");
		tl++;
	}
}

void ContarVoos(TpVoo tabVoo[TFV], int tl, TpAeroporto tabAero[TFA]){
	int i;
	for(i=0; i<TFA; i++){
		tabAero[i].codigo = i;
		tabAero[i].saem = 0;
		tabAero[i].chegam = 0;
	}
	for(i=0; i<tl; i++){
		tabAero[tabVoo[i].origem].saem++;
		tabAero[tabVoo[i].destino].chegam++;
	}
}

int main(){
	TpVoo voo[TFV];
	TpAeroporto aero[TFA];
	int tl=0, i;
	CadVoos(voo, tl);
	ContarVoos(voo, tl, aero);
	clrscr();
	for(i=0; i<TFA; i++){
		printf("Aeroporto %d | Saem: %d | Chegam: %d\n", aero[i].codigo, aero[i].saem, aero[i].chegam);
	}
	getch();
	return 0;
}
