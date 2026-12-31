#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

//Exercicio 11 - le os dados pessoais e confere data, CEP e e-mail

struct TpData{
	int d, m, a;
};

struct TpPessoa{
	char nome[40], end[40], cidade[30], cep[15], email[40];
	TpData nascimento;
};

int Bissexto(int ano){
	if((ano%4==0 && ano%100!=0) || ano%400==0)
		return 1;
	else
		return 0;
}

int ValidaData(TpData data){
	int dias[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
	if(data.m<1 || data.m>12 || data.a<1900)
		return 0;
	else{
		if(Bissexto(data.a))
			dias[1] = 29;
		if(data.d>=1 && data.d<=dias[data.m-1])
			return 1;
		else
			return 0;
	}
}

//aceita 19000000 ou 19000-000
int ValidaCep(char cep[15]){
	int i, num=0, traco=0, outro=0;
	for(i=0; cep[i]!='\0'; i++){
		if(cep[i]>='0' && cep[i]<='9')
			num++;
		else
			if(cep[i]=='-' && i==5)
				traco++;
			else
				outro++;
	}
	if(num==8 && traco<=1 && outro==0)
		return 1;
	else
		return 0;
}

//tem que ter um @ so, com alguma coisa antes, e um ponto depois dele
int ValidaEmail(char email[40]){
	int i, arroba=0, pos=-1, ponto=-1, espaco=0, tam=strlen(email);
	for(i=0; i<tam; i++){
		if(email[i] == '@'){
			arroba++;
			pos = i;
		}
		if(email[i] == '.')
			ponto = i;
		if(email[i] == ' ')
			espaco++;
	}
	if(arroba==1 && pos>0 && ponto>pos+1 && ponto<tam-1 && espaco==0)
		return 1;
	else
		return 0;
}

int main(){
	TpPessoa p;
	int erros=0;
	printf("Nome: "); fflush(stdin);
	gets(p.nome);
	printf("Endereco: "); fflush(stdin);
	gets(p.end);
	printf("Data de nascimento (dd mm aaaa): ");
	scanf("%d %d %d", &p.nascimento.d, &p.nascimento.m, &p.nascimento.a);
	printf("Cidade: "); fflush(stdin);
	gets(p.cidade);
	printf("CEP: "); fflush(stdin);
	gets(p.cep);
	printf("E-mail: "); fflush(stdin);
	gets(p.email);
	clrscr();
	if(ValidaData(p.nascimento) == 0){
		printf("Data de nascimento errada!\n");
		erros++;
	}
	if(ValidaCep(p.cep) == 0){
		printf("CEP errado!\n");
		erros++;
	}
	if(ValidaEmail(p.email) == 0){
		printf("E-mail errado!\n");
		erros++;
	}
	if(erros == 0){
		printf("** DADOS CORRETOS **\n");
		printf("Nome: %s\nEndereco: %s\nNascimento: %d/%d/%d\nCidade: %s\nCEP: %s\nE-mail: %s\n", p.nome, p.end, p.nascimento.d, p.nascimento.m, p.nascimento.a, p.cidade, p.cep, p.email);
	}
	getch();
	return 0;
}
