#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 5

//Exercicio 1 - le 5 pessoas e mostra em ordem alfabetica

struct TpPessoa{
	char nome[30], end[40], tel[15];
};

void CadPessoas(TpPessoa tabPessoa[TF], int &tl){
	while(tl<TF){
		printf("\n** Pessoa %d **\n", tl+1);
		printf("Nome: "); fflush(stdin);
		gets(tabPessoa[tl].nome);
		printf("Endereco: "); fflush(stdin);
		gets(tabPessoa[tl].end);
		printf("Telefone: "); fflush(stdin);
		gets(tabPessoa[tl].tel);
		tl++;
	}
}

void OrdenarPessoas(TpPessoa tabPessoa[TF], int tl){
	int a,b;
	TpPessoa aux;
	for(a=0; a<tl-1; a++){
		for(b=a+1; b<tl; b++){
			if(stricmp(tabPessoa[a].nome, tabPessoa[b].nome)>0){
				//troca
				aux = tabPessoa[a];
				tabPessoa[a] = tabPessoa[b];
				tabPessoa[b] = aux;
			}
		}
	}
}

void RelPessoas(TpPessoa tabPessoa[TF], int tl){
	int a;
	printf("\n** RELATORIO DE PESSOAS **\n");
	for(a=0; a<tl; a++){
		printf("Nome: %s | Endereco: %s | Telefone: %s\n", tabPessoa[a].nome, tabPessoa[a].end, tabPessoa[a].tel);
	}
}

int main(){
	TpPessoa pessoa[TF];
	int tl=0;
	CadPessoas(pessoa, tl);
	OrdenarPessoas(pessoa, tl);
	clrscr();
	RelPessoas(pessoa, tl);
	getch();
	return 0;
}
