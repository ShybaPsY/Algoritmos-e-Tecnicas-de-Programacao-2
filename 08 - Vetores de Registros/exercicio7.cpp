#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 50

//Exercicio 7 - traducao de palavras, I = a palavra esta em ingles, P = em portugues

struct TpPalavra{
	char ingles[20], portugues[20];
};

void CadPalavras(TpPalavra tab[TF], int &tl){
	char aux[20];
	printf("Palavra em ingles (vazio para sair): "); fflush(stdin);
	gets(aux);
	while(tl<TF && strcmp(aux, "\0") != 0){
		strcpy(tab[tl].ingles, aux);
		printf("Traducao: "); fflush(stdin);
		gets(tab[tl].portugues);
		tl++;
		if(tl<TF){
			printf("Palavra em ingles (vazio para sair): "); fflush(stdin);
			gets(aux);
		}
	}
}

//devolve 1 se achou, a traducao volta no ultimo parametro
int Traduzir(TpPalavra tab[TF], int tl, char idioma, char palavra[20], char traducao[20]){
	int i=0;
	if(idioma == 'I')
		while(i<tl && stricmp(tab[i].ingles, palavra)!=0){
			i++;
		}
	else
		while(i<tl && stricmp(tab[i].portugues, palavra)!=0){
			i++;
		}
	if(i<tl){
		if(idioma == 'I')
			strcpy(traducao, tab[i].portugues);
		else
			strcpy(traducao, tab[i].ingles);
		return 1;
	}
	else
		return 0;
}

int main(){
	TpPalavra tab[TF];
	char idioma, palavra[20], traducao[20];
	int tl=0;
	CadPalavras(tab, tl);
	do{
		printf("\n[I] Ingles  [P] Portugues  [ESC] Sair: ");
		idioma = toupper(getch());
		if(idioma=='I' || idioma=='P'){
			printf("\nPalavra: "); fflush(stdin);
			gets(palavra);
			if(Traduzir(tab, tl, idioma, palavra, traducao))
				printf("%s = %s\n", palavra, traducao);
			else
				printf("Palavra nao cadastrada!\n");
		}
	}while(idioma != 27);
	return 0;
}
