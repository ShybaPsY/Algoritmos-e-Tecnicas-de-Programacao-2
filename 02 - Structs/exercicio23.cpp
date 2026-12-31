#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

//Exercicio 23 - nome, idade e endereco de uma pessoa

struct TpPessoa{
	char nome[40], end[50];
	int idade;
};

int main(){
	TpPessoa p;
	printf("Nome: "); fflush(stdin);
	gets(p.nome);
	printf("Idade: ");
	scanf("%d", &p.idade);
	printf("Endereco: "); fflush(stdin);
	gets(p.end);
	clrscr();
	printf("Nome: %s\nIdade: %d\nEndereco: %s\n", p.nome, p.idade, p.end);
	getch();
	return 0;
}
