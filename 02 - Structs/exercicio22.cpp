#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 5

//Exercicio 22 - cadastro de 5 pessoas com varias consultas

struct TpEndereco{
	char rua[40], bairro[30], cidade[30], estado[3], cep[10];
};

struct TpCadastro{
	char nome[40], identidade[15], cpf[15], estadoCivil[15], telefone[15], sexo;
	TpEndereco end;
	float salario;
	int idade;
};

void Cadastrar(TpCadastro tabCad[TF], int &tl){
	while(tl<TF){
		clrscr();
		printf("** Cadastro %d **\n", tl+1);
		printf("Nome: "); fflush(stdin);
		gets(tabCad[tl].nome);
		printf("Rua: "); fflush(stdin);
		gets(tabCad[tl].end.rua);
		printf("Bairro: "); fflush(stdin);
		gets(tabCad[tl].end.bairro);
		printf("Cidade: "); fflush(stdin);
		gets(tabCad[tl].end.cidade);
		printf("Estado (sigla): "); fflush(stdin);
		gets(tabCad[tl].end.estado);
		printf("CEP: "); fflush(stdin);
		gets(tabCad[tl].end.cep);
		printf("Salario: ");
		scanf("%f", &tabCad[tl].salario);
		printf("Identidade: "); fflush(stdin);
		gets(tabCad[tl].identidade);
		printf("CPF: "); fflush(stdin);
		gets(tabCad[tl].cpf);
		printf("Estado civil: "); fflush(stdin);
		gets(tabCad[tl].estadoCivil);
		printf("Telefone: "); fflush(stdin);
		gets(tabCad[tl].telefone);
		printf("Idade: ");
		scanf("%d", &tabCad[tl].idade);
		printf("Sexo (M/F): "); fflush(stdin);
		tabCad[tl].sexo = toupper(getche());
		tl++;
	}
}

void Exibir(TpCadastro c){
	printf("\nNome: %s\nEndereco: %s - %s - %s/%s - %s\n", c.nome, c.end.rua, c.end.bairro, c.end.cidade, c.end.estado, c.end.cep);
	printf("Salario: R$ %.2f\nIdentidade: %s\nCPF: %s\n", c.salario, c.identidade, c.cpf);
	printf("Estado civil: %s\nTelefone: %s\nIdade: %d\nSexo: %c\n", c.estadoCivil, c.telefone, c.idade, c.sexo);
}

int MaiorIdade(TpCadastro tabCad[TF], int tl){
	int i, pos=0;
	for(i=1; i<tl; i++){
		if(tabCad[i].idade > tabCad[pos].idade)
			pos = i;
	}
	return pos;
}

void SexoMasculino(TpCadastro tabCad[TF], int tl){
	int i;
	printf("\n** Sexo masculino **\n");
	for(i=0; i<tl; i++){
		if(tabCad[i].sexo == 'M')
			printf("%s\n", tabCad[i].nome);
	}
}

void SalarioMaior(TpCadastro tabCad[TF], int tl, float valor){
	int i;
	printf("\n** Salario maior que %.2f **\n", valor);
	for(i=0; i<tl; i++){
		if(tabCad[i].salario > valor)
			printf("%s - R$ %.2f\n", tabCad[i].nome, tabCad[i].salario);
	}
}

int BuscaIdentidade(TpCadastro tabCad[TF], int tl, char identidade[15]){
	int i=0;
	while(i<tl && strcmp(tabCad[i].identidade, identidade)!=0){
		i++;
	}
	if(i<tl)
		return i;
	else
		return -1;
}

int main(){
	TpCadastro cad[TF];
	char auxId[15];
	int tl=0, pos;
	Cadastrar(cad, tl);
	clrscr();
	pos = MaiorIdade(cad, tl);
	printf("Pessoa com maior idade: %s (%d anos)\n", cad[pos].nome, cad[pos].idade);
	SexoMasculino(cad, tl);
	SalarioMaior(cad, tl, 1000);
	printf("\nIdentidade a procurar: "); fflush(stdin);
	gets(auxId);
	pos = BuscaIdentidade(cad, tl, auxId);
	if(pos == -1)
		printf("Identidade nao cadastrada!\n");
	else
		Exibir(cad[pos]);
	getch();
	return 0;
}
