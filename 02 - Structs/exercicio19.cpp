#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 5
#define TFI 20

//Exercicio 19 - livro com 5 receitas, consulta por nome ate digitar vazio

struct TpIngrediente{
	char nome[25], qtde[15];
};

struct TpReceita{
	char nome[26];
	int tli;
	TpIngrediente ingr[TFI];
};

void CadReceitas(TpReceita tabRec[TF], int &tl){
	int i;
	while(tl<TF){
		printf("\n** Receita %d **\n", tl+1);
		printf("Nome: "); fflush(stdin);
		gets(tabRec[tl].nome);
		do{
			printf("Quantidade de ingredientes (1 a %d): ", TFI);
			scanf("%d", &tabRec[tl].tli);
		}while(tabRec[tl].tli<1 || tabRec[tl].tli>TFI);
		for(i=0; i<tabRec[tl].tli; i++){
			printf("Ingrediente %d: ", i+1); fflush(stdin);
			gets(tabRec[tl].ingr[i].nome);
			printf("Quantidade: "); fflush(stdin);
			gets(tabRec[tl].ingr[i].qtde);
		}
		tl++;
	}
}

int BuscaReceita(TpReceita tabRec[TF], int tl, char nome[26]){
	int i=0;
	while(i<tl && stricmp(tabRec[i].nome, nome)!=0){
		i++;
	}
	if(i<tl)
		return i;
	else
		return -1;
}

int main(){
	TpReceita receita[TF];
	char auxNome[26];
	int tl=0, pos, i;
	CadReceitas(receita, tl);
	clrscr();
	printf("Receita a procurar (vazio para sair): "); fflush(stdin);
	gets(auxNome);
	while(strcmp(auxNome, "\0") != 0){
		pos = BuscaReceita(receita, tl, auxNome);
		if(pos == -1)
			printf("Receita nao encontrada!\n");
		else{
			printf("** %s **\n", receita[pos].nome);
			for(i=0; i<receita[pos].tli; i++){
				printf("- %s de %s\n", receita[pos].ingr[i].qtde, receita[pos].ingr[i].nome);
			}
		}
		printf("\nReceita a procurar (vazio para sair): "); fflush(stdin);
		gets(auxNome);
	}
	getch();
	return 0;
}
