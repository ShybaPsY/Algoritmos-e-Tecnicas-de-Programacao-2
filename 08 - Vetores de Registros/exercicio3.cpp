#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 80

//Exercicio 3 - nota final e conceito de ate 80 alunos

struct TpAluno{
	int numero, nota[4], prova, final;
};

//soma dos 3 maiores = soma de todos menos o menor
int MAIOR(int a, int b, int c, int d){
	int menor=a;
	if(b<menor)
		menor = b;
	if(c<menor)
		menor = c;
	if(d<menor)
		menor = d;
	return a+b+c+d-menor;
}

char CONCEITO(int nota){
	if(nota>=90)
		return 'A';
	else
	if(nota>=80)
		return 'B';
	else
	if(nota>=70)
		return 'C';
	else
	if(nota>=60)
		return 'D';
	else
	if(nota>=40)
		return 'E';
	else
		return 'F';
}

int LerNota(char texto[25], int maximo){
	int nota;
	do{
		printf("%s (0 a %d): ", texto, maximo);
		scanf("%d", &nota);
	}while(nota<0 || nota>maximo);
	return nota;
}

void CadAlunos(TpAluno tabAluno[TF], int &tl){
	int i, numero;
	printf("Numero do aluno (0 para sair): ");
	scanf("%d", &numero);
	while(tl<TF && numero!=0){
		tabAluno[tl].numero = numero;
		for(i=0; i<4; i++){
			tabAluno[tl].nota[i] = LerNota("Nota mensal", 20);
		}
		tabAluno[tl].prova = LerNota("Prova final", 40);
		tl++;
		if(tl<TF){
			printf("\nNumero do aluno (0 para sair): ");
			scanf("%d", &numero);
		}
	}
}

int main(){
	TpAluno aluno[TF];
	int tl=0, i;
	CadAlunos(aluno, tl);
	clrscr();
	for(i=0; i<tl; i++){
		aluno[i].final = MAIOR(aluno[i].nota[0], aluno[i].nota[1], aluno[i].nota[2], aluno[i].nota[3]) + aluno[i].prova;
		printf("Aluno: %d | Nota final: %d | Conceito: %c\n", aluno[i].numero, aluno[i].final, CONCEITO(aluno[i].final));
	}
	getch();
	return 0;
}
