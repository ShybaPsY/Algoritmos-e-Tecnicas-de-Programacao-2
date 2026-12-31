#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 10

//Exercicio 9 - separa 10 alunos em aprovados e reprovados (media 5)

struct TpAluno{
	char nome[30];
	int matricula;
	float media;
};

void CadAlunos(TpAluno tabAluno[TF], int &tl){
	while(tl<TF){
		printf("\nNome: "); fflush(stdin);
		gets(tabAluno[tl].nome);
		printf("Matricula: ");
		scanf("%d", &tabAluno[tl].matricula);
		printf("Media final: ");
		scanf("%f", &tabAluno[tl].media);
		tl++;
	}
}

void Separar(TpAluno tabAluno[TF], int tl, TpAluno aprov[TF], int &tla, TpAluno reprov[TF], int &tlr){
	int i;
	for(i=0; i<tl; i++){
		if(tabAluno[i].media >= 5)
			aprov[tla++] = tabAluno[i];
		else
			reprov[tlr++] = tabAluno[i];
	}
}

void RelAlunos(TpAluno tabAluno[TF], int tl){
	int a;
	if(tl == 0)
		printf("Nenhum aluno\n");
	else
		for(a=0; a<tl; a++){
			printf("%d - %s - %.2f\n", tabAluno[a].matricula, tabAluno[a].nome, tabAluno[a].media);
		}
}

int main(){
	TpAluno aluno[TF], aprov[TF], reprov[TF];
	int tl=0, tla=0, tlr=0;
	CadAlunos(aluno, tl);
	Separar(aluno, tl, aprov, tla, reprov, tlr);
	clrscr();
	printf("** APROVADOS **\n");
	RelAlunos(aprov, tla);
	printf("\n** REPROVADOS **\n");
	RelAlunos(reprov, tlr);
	getch();
	return 0;
}
