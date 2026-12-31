#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 5

//Exercicio 5 - cadastro de 5 alunos com nome, matricula e curso

struct TpAluno{
	char nome[30], curso[30];
	int matricula;
};

void CadAlunos(TpAluno tabAluno[TF], int &tl){
	while(tl<TF){
		printf("\nNome: "); fflush(stdin);
		gets(tabAluno[tl].nome);
		printf("Matricula: ");
		scanf("%d", &tabAluno[tl].matricula);
		printf("Curso: "); fflush(stdin);
		gets(tabAluno[tl].curso);
		tl++;
	}
}

void RelAlunos(TpAluno tabAluno[TF], int tl){
	int a;
	printf("\n** RELATORIO DE ALUNOS **\n");
	for(a=0; a<tl; a++){
		printf("Matricula: %d | Nome: %s | Curso: %s\n", tabAluno[a].matricula, tabAluno[a].nome, tabAluno[a].curso);
	}
}

int main(){
	TpAluno aluno[TF];
	int tl=0;
	CadAlunos(aluno, tl);
	clrscr();
	RelAlunos(aluno, tl);
	getch();
	return 0;
}
