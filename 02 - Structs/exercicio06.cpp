#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 5

//Exercicio 6 - notas de 5 alunos (o exercicio 21 da lista pede a mesma coisa)

struct TpAluno{
	int matricula;
	char nome[30];
	float nota1, nota2, nota3;
};

void CadAlunos(TpAluno tabAluno[TF], int &tl){
	while(tl<TF){
		printf("\nMatricula: ");
		scanf("%d", &tabAluno[tl].matricula);
		printf("Nome: "); fflush(stdin);
		gets(tabAluno[tl].nome);
		printf("Notas das 3 provas: ");
		scanf("%f %f %f", &tabAluno[tl].nota1, &tabAluno[tl].nota2, &tabAluno[tl].nota3);
		tl++;
	}
}

float Media(TpAluno aluno){
	return (aluno.nota1 + aluno.nota2 + aluno.nota3)/3;
}

int MaiorNota1(TpAluno tabAluno[TF], int tl){
	int i, pos=0;
	for(i=1; i<tl; i++){
		if(tabAluno[i].nota1 > tabAluno[pos].nota1)
			pos = i;
	}
	return pos;
}

int MaiorMedia(TpAluno tabAluno[TF], int tl){
	int i, pos=0;
	for(i=1; i<tl; i++){
		if(Media(tabAluno[i]) > Media(tabAluno[pos]))
			pos = i;
	}
	return pos;
}

int MenorMedia(TpAluno tabAluno[TF], int tl){
	int i, pos=0;
	for(i=1; i<tl; i++){
		if(Media(tabAluno[i]) < Media(tabAluno[pos]))
			pos = i;
	}
	return pos;
}

void Situacao(TpAluno tabAluno[TF], int tl){
	int i;
	printf("\n** SITUACAO **\n");
	for(i=0; i<tl; i++){
		printf("%s - Media: %.2f - ", tabAluno[i].nome, Media(tabAluno[i]));
		if(Media(tabAluno[i]) >= 6)
			printf("APROVADO\n");
		else
			printf("REPROVADO\n");
	}
}

int main(){
	TpAluno aluno[TF];
	int tl=0;
	CadAlunos(aluno, tl);
	clrscr();
	printf("Maior nota na primeira prova: %s\n", aluno[MaiorNota1(aluno, tl)].nome);
	printf("Maior media geral: %s\n", aluno[MaiorMedia(aluno, tl)].nome);
	printf("Menor media geral: %s\n", aluno[MenorMedia(aluno, tl)].nome);
	Situacao(aluno, tl);
	getch();
	return 0;
}
