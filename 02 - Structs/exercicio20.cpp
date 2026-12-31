#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 5
#define TFF 20

//Exercicio 20 - 5 diretores com os seus filmes, consulta por nome do diretor

struct TpFilme{
	char nome[30];
	int ano, duracao;
};

struct TpDiretor{
	char nome[21];
	int tlf;
	TpFilme filme[TFF];
};

void CadDiretores(TpDiretor tabDir[TF], int &tl){
	int i;
	while(tl<TF){
		printf("\n** Diretor %d **\n", tl+1);
		printf("Nome: "); fflush(stdin);
		gets(tabDir[tl].nome);
		do{
			printf("Quantidade de filmes (0 a %d): ", TFF);
			scanf("%d", &tabDir[tl].tlf);
		}while(tabDir[tl].tlf<0 || tabDir[tl].tlf>TFF);
		for(i=0; i<tabDir[tl].tlf; i++){
			printf("Filme %d: ", i+1); fflush(stdin);
			gets(tabDir[tl].filme[i].nome);
			printf("Ano: ");
			scanf("%d", &tabDir[tl].filme[i].ano);
			printf("Duracao em minutos: ");
			scanf("%d", &tabDir[tl].filme[i].duracao);
		}
		tl++;
	}
}

int BuscaDiretor(TpDiretor tabDir[TF], int tl, char nome[21]){
	int i=0;
	while(i<tl && stricmp(tabDir[i].nome, nome)!=0){
		i++;
	}
	if(i<tl)
		return i;
	else
		return -1;
}

int main(){
	TpDiretor diretor[TF];
	char auxNome[21];
	int tl=0, pos, i;
	CadDiretores(diretor, tl);
	clrscr();
	printf("Diretor a procurar (vazio para sair): "); fflush(stdin);
	gets(auxNome);
	while(strcmp(auxNome, "\0") != 0){
		pos = BuscaDiretor(diretor, tl, auxNome);
		if(pos == -1)
			printf("Diretor nao encontrado!\n");
		else{
			printf("** Filmes de %s **\n", diretor[pos].nome);
			for(i=0; i<diretor[pos].tlf; i++){
				printf("%s | %d | %d min\n", diretor[pos].filme[i].nome, diretor[pos].filme[i].ano, diretor[pos].filme[i].duracao);
			}
		}
		printf("\nDiretor a procurar (vazio para sair): "); fflush(stdin);
		gets(auxNome);
	}
	getch();
	return 0;
}
