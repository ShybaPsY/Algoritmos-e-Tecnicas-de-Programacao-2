#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 50

//Exercicio 13 - le n livros e procura pelo titulo

struct TpLivro{
	char titulo[31], autor[16];
	int ano;
};

void CadLivros(TpLivro tabLivro[TF], int &tl, int n){
	while(tl<n){
		printf("\nTitulo: "); fflush(stdin);
		gets(tabLivro[tl].titulo);
		printf("Autor: "); fflush(stdin);
		gets(tabLivro[tl].autor);
		printf("Ano: ");
		scanf("%d", &tabLivro[tl].ano);
		tl++;
	}
}

void ConsultarTitulo(TpLivro tabLivro[TF], int tl, char titulo[31]){
	int i, cont=0;
	for(i=0; i<tl; i++){
		if(stricmp(tabLivro[i].titulo, titulo) == 0){
			printf("Titulo: %s | Autor: %s | Ano: %d\n", tabLivro[i].titulo, tabLivro[i].autor, tabLivro[i].ano);
			cont++;
		}
	}
	if(cont == 0)
		printf("Livro nao encontrado!\n");
}

int main(){
	TpLivro livro[TF];
	char auxTitulo[31];
	int tl=0, n;
	do{
		printf("Quantidade de livros (1 a %d): ", TF);
		scanf("%d", &n);
	}while(n<1 || n>TF);
	CadLivros(livro, tl, n);
	printf("\nTitulo a procurar: "); fflush(stdin);
	gets(auxTitulo);
	ConsultarTitulo(livro, tl, auxTitulo);
	getch();
	return 0;
}
