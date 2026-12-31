#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 5

//Exercicio 14 - nivel de cada aluno = parte inteira de 5*media/media da sala

struct TpAluno{
	char nome[16];
	float nota[3], media;
	int nivel;
};

void CadAlunos(TpAluno tabAluno[TF], int &tl){
	int i;
	while(tl<TF){
		printf("\nNome: "); fflush(stdin);
		gets(tabAluno[tl].nome);
		tabAluno[tl].media = 0;
		for(i=0; i<3; i++){
			printf("Nota %d: ", i+1);
			scanf("%f", &tabAluno[tl].nota[i]);
			tabAluno[tl].media = tabAluno[tl].media + tabAluno[tl].nota[i];
		}
		tabAluno[tl].media = tabAluno[tl].media/3;
		tl++;
	}
}

void CalcularNivel(TpAluno tabAluno[TF], int tl){
	int i;
	float sala=0;
	for(i=0; i<tl; i++){
		sala = sala + tabAluno[i].media;
	}
	sala = sala/tl;
	for(i=0; i<tl; i++){
		if(sala > 0)
			tabAluno[i].nivel = (int)(5*tabAluno[i].media/sala);
		else
			tabAluno[i].nivel = 0;
	}
}

int main(){
	TpAluno aluno[TF];
	int tl=0, i;
	CadAlunos(aluno, tl);
	CalcularNivel(aluno, tl);
	clrscr();
	for(i=0; i<tl; i++){
		printf("Nome: %s | Nivel: %d\n", aluno[i].nome, aluno[i].nivel);
	}
	getch();
	return 0;
}
