#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

//Exercicio 8 - dados de um funcionario

struct TpData{
	int d, m, a;
};

struct TpFuncionario{
	char nome[40], sexo, cpf[15], cargo[31];
	int idade, setor;
	TpData nascimento;
	float salario;
};

void CadFuncionario(TpFuncionario &f){
	printf("Nome: "); fflush(stdin);
	gets(f.nome);
	printf("Idade: ");
	scanf("%d", &f.idade);
	do{
		printf("Sexo (M/F): "); fflush(stdin);
		f.sexo = toupper(getche());
		printf("\n");
	}while(f.sexo!='M' && f.sexo!='F');
	printf("CPF: "); fflush(stdin);
	gets(f.cpf);
	printf("Data de nascimento (dd mm aaaa): ");
	scanf("%d %d %d", &f.nascimento.d, &f.nascimento.m, &f.nascimento.a);
	do{
		printf("Codigo do setor (0 a 99): ");
		scanf("%d", &f.setor);
	}while(f.setor<0 || f.setor>99);
	printf("Cargo: "); fflush(stdin);
	gets(f.cargo);
	printf("Salario: ");
	scanf("%f", &f.salario);
}

void ExibirFuncionario(TpFuncionario f){
	printf("\n** DADOS DO FUNCIONARIO **\n");
	printf("Nome: %s\n", f.nome);
	printf("Idade: %d\n", f.idade);
	printf("Sexo: %c\n", f.sexo);
	printf("CPF: %s\n", f.cpf);
	printf("Nascimento: %d/%d/%d\n", f.nascimento.d, f.nascimento.m, f.nascimento.a);
	printf("Setor: %d\n", f.setor);
	printf("Cargo: %s\n", f.cargo);
	printf("Salario: R$ %.2f\n", f.salario);
}

int main(){
	TpFuncionario func;
	CadFuncionario(func);
	clrscr();
	ExibirFuncionario(func);
	getch();
	return 0;
}
