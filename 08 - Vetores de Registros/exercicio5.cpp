#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

//Exercicio 5 - validacao de CPF

struct TpPessoa{
	char nome[40], cpf[15];
};

//deixa so os numeros, assim aceita com ponto e traco
int SoNumeros(char cpf[15], int num[11]){
	int i, tl=0;
	for(i=0; cpf[i]!='\0'; i++){
		if(cpf[i]>='0' && cpf[i]<='9'){
			if(tl<11)
				num[tl] = cpf[i]-'0';
			tl++;
		}
	}
	return tl;
}

//recebe os primeiros digitos e devolve o digito verificador
int VALIDA(int num[11], int qtde){
	int i, peso=2, soma=0, resto;
	for(i=qtde-1; i>=0; i--){
		soma = soma + num[i]*peso;
		peso++;
	}
	resto = soma%11;
	if(resto<2)
		return 0;
	else
		return 11-resto;
}

int ValidaCPF(char cpf[15]){
	int num[11], i;
	if(SoNumeros(cpf, num) != 11)
		return 0;
	else{
		//111.111.111-11 passa na conta mas nao vale
		i=1;
		while(i<11 && num[i]==num[0]){
			i++;
		}
		if(i<11 && VALIDA(num, 9)==num[9] && VALIDA(num, 10)==num[10])
			return 1;
		else
			return 0;
	}
}

int main(){
	TpPessoa p;
	printf("Nome (vazio para sair): "); fflush(stdin);
	gets(p.nome);
	while(strcmp(p.nome, "\0") != 0){
		printf("CPF: "); fflush(stdin);
		gets(p.cpf);
		if(ValidaCPF(p.cpf))
			printf("%s - %s - CPF VALIDO\n", p.nome, p.cpf);
		else
			printf("%s - %s - CPF INVALIDO\n", p.nome, p.cpf);
		printf("\nNome (vazio para sair): "); fflush(stdin);
		gets(p.nome);
	}
	getch();
	return 0;
}
