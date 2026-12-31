#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 100

//Exercicio 2 - agenda de telefones, sempre guardada em ordem alfabetica

struct TpEndereco{
	char rua[40], complemento[20], bairro[30], cep[10], cidade[30], estado[3], pais[20];
	int numero;
};

struct TpTelefone{
	int ddd;
	char numero[12];
};

struct TpData{
	int d, m, a;
};

struct TpPessoa{
	char nome[40], email[40], obs[80];
	TpEndereco end;
	TpTelefone tel;
	TpData aniversario;
};

void ExibirPessoa(TpPessoa p){
	printf("\nNome: %s\n", p.nome);
	printf("E-mail: %s\n", p.email);
	printf("Endereco: %s, %d %s - %s - %s - %s/%s - %s\n", p.end.rua, p.end.numero, p.end.complemento, p.end.bairro, p.end.cep, p.end.cidade, p.end.estado, p.end.pais);
	printf("Telefone: (%d) %s\n", p.tel.ddd, p.tel.numero);
	printf("Aniversario: %d/%d/%d\n", p.aniversario.d, p.aniversario.m, p.aniversario.a);
	printf("Obs: %s\n", p.obs);
}

int BuscaNome(TpPessoa agenda[TF], int tl, char nome[40]){
	int i=0;
	while(i<tl && stricmp(agenda[i].nome, nome)!=0){
		i++;
	}
	if(i<tl)
		return i;
	else
		return -1;
}

//separa so o primeiro nome
void PrimeiroNome(char nome[40], char primeiro[40]){
	int i=0;
	while(nome[i]!='\0' && nome[i]!=' '){
		primeiro[i] = nome[i];
		i++;
	}
	primeiro[i] = '\0';
}

void Inserir(TpPessoa agenda[TF], int &tl){
	TpPessoa aux;
	int i;
	clrscr();
	printf("** Inserir Pessoa **\n");
	if(tl == TF)
		printf("Agenda cheia!\n");
	else{
		printf("Nome: "); fflush(stdin);
		gets(aux.nome);
		if(BuscaNome(agenda, tl, aux.nome) != -1)
			printf("Essa pessoa ja esta na agenda!\n");
		else{
			printf("E-mail: "); fflush(stdin);
			gets(aux.email);
			printf("Rua: "); fflush(stdin);
			gets(aux.end.rua);
			printf("Numero: ");
			scanf("%d", &aux.end.numero);
			printf("Complemento: "); fflush(stdin);
			gets(aux.end.complemento);
			printf("Bairro: "); fflush(stdin);
			gets(aux.end.bairro);
			printf("CEP: "); fflush(stdin);
			gets(aux.end.cep);
			printf("Cidade: "); fflush(stdin);
			gets(aux.end.cidade);
			printf("Estado (sigla): "); fflush(stdin);
			gets(aux.end.estado);
			printf("Pais: "); fflush(stdin);
			gets(aux.end.pais);
			printf("DDD: ");
			scanf("%d", &aux.tel.ddd);
			printf("Telefone: "); fflush(stdin);
			gets(aux.tel.numero);
			printf("Aniversario (dd mm aaaa): ");
			scanf("%d %d %d", &aux.aniversario.d, &aux.aniversario.m, &aux.aniversario.a);
			printf("Observacao: "); fflush(stdin);
			gets(aux.obs);
			//vai empurrando ate achar o lugar em ordem alfabetica
			i = tl;
			while(i>0 && stricmp(agenda[i-1].nome, aux.nome)>0){
				agenda[i] = agenda[i-1];
				i--;
			}
			agenda[i] = aux;
			tl++;
			printf("Pessoa inserida!\n");
		}
	}
	getch();
}

void Retirar(TpPessoa agenda[TF], int &tl){
	char auxNome[40];
	int i, pos;
	clrscr();
	printf("** Retirar Pessoa **\n");
	printf("Nome completo: "); fflush(stdin);
	gets(auxNome);
	pos = BuscaNome(agenda, tl, auxNome);
	if(pos == -1)
		printf("Nome nao encontrado!\n");
	else{
		for(i=pos; i<tl-1; i++){
			agenda[i] = agenda[i+1];
		}
		tl--;
		printf("Pessoa retirada!\n");
	}
	getch();
}

void ConsultarNome(TpPessoa agenda[TF], int tl){
	char auxNome[40], primeiro[40];
	int i, cont=0;
	clrscr();
	printf("** Busca por Primeiro Nome **\n");
	printf("Primeiro nome: "); fflush(stdin);
	gets(auxNome);
	for(i=0; i<tl; i++){
		PrimeiroNome(agenda[i].nome, primeiro);
		if(stricmp(primeiro, auxNome) == 0){
			ExibirPessoa(agenda[i]);
			cont++;
		}
	}
	if(cont == 0)
		printf("Ninguem encontrado!\n");
	getch();
}

void ConsultarMes(TpPessoa agenda[TF], int tl){
	int i, mes, cont=0;
	clrscr();
	printf("** Aniversariantes do Mes **\n");
	printf("Mes: ");
	scanf("%d", &mes);
	for(i=0; i<tl; i++){
		if(agenda[i].aniversario.m == mes){
			ExibirPessoa(agenda[i]);
			cont++;
		}
	}
	if(cont == 0)
		printf("Ninguem encontrado!\n");
	getch();
}

void ConsultarDiaMes(TpPessoa agenda[TF], int tl){
	int i, dia, mes, cont=0;
	clrscr();
	printf("** Aniversariantes do Dia **\n");
	printf("Dia e mes (dd mm): ");
	scanf("%d %d", &dia, &mes);
	for(i=0; i<tl; i++){
		if(agenda[i].aniversario.d == dia && agenda[i].aniversario.m == mes){
			ExibirPessoa(agenda[i]);
			cont++;
		}
	}
	if(cont == 0)
		printf("Ninguem encontrado!\n");
	getch();
}

void Imprimir(TpPessoa agenda[TF], int tl){
	int i;
	char op;
	clrscr();
	printf("** Imprimir Agenda **\n");
	printf("[A] Nome, telefone e e-mail\n");
	printf("[B] Todos os dados\n");
	op = toupper(getch());
	if(tl == 0)
		printf("Agenda vazia!\n");
	else
		for(i=0; i<tl; i++){
			if(op == 'A')
				printf("%s | (%d) %s | %s\n", agenda[i].nome, agenda[i].tel.ddd, agenda[i].tel.numero, agenda[i].email);
			else
				ExibirPessoa(agenda[i]);
		}
	getch();
}

char Menu(){
	clrscr();
	printf("** AGENDA **\n\n");
	printf("[A] Inserir pessoa\n");
	printf("[B] Retirar pessoa\n");
	printf("[C] Buscar por primeiro nome\n");
	printf("[D] Buscar por mes de aniversario\n");
	printf("[E] Buscar por dia e mes de aniversario\n");
	printf("[F] Imprimir agenda\n");
	printf("[ESC] Sair\n");
	printf("Opcao desejada: ");
	return toupper(getch());
}

int main(){
	TpPessoa agenda[TF];
	int tl=0;
	char op;
	do{
		op = Menu();
		switch(op){
			case 'A': Inserir(agenda, tl);
					  break;
			case 'B': Retirar(agenda, tl);
					  break;
			case 'C': ConsultarNome(agenda, tl);
					  break;
			case 'D': ConsultarMes(agenda, tl);
					  break;
			case 'E': ConsultarDiaMes(agenda, tl);
					  break;
			case 'F': Imprimir(agenda, tl);
					  break;
		}
	}while(op != 27);
	return 0;
}
