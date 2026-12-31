#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TFA 50
#define TFD 20
#define TFN 200

//Alunos, disciplinas e notas em tabelas de registros (vetores)

struct TpAluno{
	char ra[15], nome[40];
};

struct TpDisciplina{
	int cod;
	char nome[40];
};

struct TpNota{
	char ra[15];
	int cod;
	float nota;
};

//------------------------- BUSCAS -------------------------

int BuscaAluno(TpAluno tabAluno[TFA], int tl, char ra[15]){
	int i=0;
	while(i<tl && stricmp(tabAluno[i].ra, ra)!=0){
		i++;
	}
	if(i<tl)
		return i;
	else
		return -1;
}

int BuscaDisciplina(TpDisciplina tabDisc[TFD], int tl, int cod){
	int i=0;
	while(i<tl && tabDisc[i].cod!=cod){
		i++;
	}
	if(i<tl)
		return i;
	else
		return -1;
}

int BuscaNota(TpNota tabNota[TFN], int tl, char ra[15], int cod){
	int i=0;
	while(i<tl && (stricmp(tabNota[i].ra, ra)!=0 || tabNota[i].cod!=cod)){
		i++;
	}
	if(i<tl)
		return i;
	else
		return -1;
}

//------------------------- ALUNOS -------------------------

void CadAluno(TpAluno tabAluno[TFA], int &tl){
	char auxRA[15];
	clrscr();
	printf("** CADASTRO DE ALUNOS **\n");
	printf("\nRA (vazio para sair): "); fflush(stdin);
	gets(auxRA);
	while(tl<TFA && strcmp(auxRA, "\0") != 0){
		if(BuscaAluno(tabAluno, tl, auxRA) != -1)
			printf("RA ja cadastrado!\n");
		else{
			strcpy(tabAluno[tl].ra, auxRA);
			printf("Nome: "); fflush(stdin);
			gets(tabAluno[tl].nome);
			tl++;
			printf("Aluno cadastrado!\n");
		}
		if(tl<TFA){
			printf("\nRA (vazio para sair): "); fflush(stdin);
			gets(auxRA);
		}
	}
}

void AlterarAluno(TpAluno tabAluno[TFA], int tl){
	char auxRA[15];
	int pos;
	clrscr();
	printf("** ALTERACAO DE ALUNOS **\n");
	printf("\nRA: "); fflush(stdin);
	gets(auxRA);
	pos = BuscaAluno(tabAluno, tl, auxRA);
	if(pos == -1)
		printf("RA nao cadastrado!\n");
	else{
		printf("Nome atual: %s\n", tabAluno[pos].nome);
		printf("Nome novo: "); fflush(stdin);
		gets(tabAluno[pos].nome);
		printf("Aluno alterado!\n");
	}
	getch();
}

//quando exclui o aluno, as notas dele saem junto
void ExcluirAluno(TpAluno tabAluno[TFA], int &tl, TpNota tabNota[TFN], int &tln){
	char auxRA[15], op;
	int pos, i, j;
	clrscr();
	printf("** EXCLUSAO DE ALUNOS **\n");
	printf("\nRA: "); fflush(stdin);
	gets(auxRA);
	pos = BuscaAluno(tabAluno, tl, auxRA);
	if(pos == -1)
		printf("RA nao cadastrado!\n");
	else{
		printf("Excluir %s e as notas dele (S/N)? ", tabAluno[pos].nome);
		op = toupper(getche());
		if(op == 'S'){
			for(i=pos; i<tl-1; i++){
				tabAluno[i] = tabAluno[i+1];
			}
			tl--;
			j=0;
			for(i=0; i<tln; i++){
				if(stricmp(tabNota[i].ra, auxRA)!=0)
					tabNota[j++] = tabNota[i];
			}
			tln = j;
			printf("\nAluno excluido!\n");
		}
		else
			printf("\nExclusao cancelada!\n");
	}
	getch();
}

void RelAlunos(TpAluno tabAluno[TFA], int tl){
	int i;
	clrscr();
	printf("** RELATORIO DE ALUNOS **\n\n");
	for(i=0; i<tl; i++){
		printf("RA: %s   Nome: %s\n", tabAluno[i].ra, tabAluno[i].nome);
	}
	if(tl == 0)
		printf("Nenhum aluno cadastrado!\n");
	getch();
}

//------------------------- DISCIPLINAS -------------------------

void CadDisciplina(TpDisciplina tabDisc[TFD], int &tl){
	int auxCod;
	clrscr();
	printf("** CADASTRO DE DISCIPLINAS **\n");
	printf("\nCodigo (0 para sair): ");
	scanf("%d", &auxCod);
	while(tl<TFD && auxCod != 0){
		if(BuscaDisciplina(tabDisc, tl, auxCod) != -1)
			printf("Codigo ja cadastrado!\n");
		else{
			tabDisc[tl].cod = auxCod;
			printf("Nome: "); fflush(stdin);
			gets(tabDisc[tl].nome);
			tl++;
			printf("Disciplina cadastrada!\n");
		}
		if(tl<TFD){
			printf("\nCodigo (0 para sair): ");
			scanf("%d", &auxCod);
		}
	}
}

void AlterarDisciplina(TpDisciplina tabDisc[TFD], int tl){
	int auxCod, pos;
	clrscr();
	printf("** ALTERACAO DE DISCIPLINAS **\n");
	printf("\nCodigo: ");
	scanf("%d", &auxCod);
	pos = BuscaDisciplina(tabDisc, tl, auxCod);
	if(pos == -1)
		printf("Codigo nao cadastrado!\n");
	else{
		printf("Nome atual: %s\n", tabDisc[pos].nome);
		printf("Nome novo: "); fflush(stdin);
		gets(tabDisc[pos].nome);
		printf("Disciplina alterada!\n");
	}
	getch();
}

void ExcluirDisciplina(TpDisciplina tabDisc[TFD], int &tl, TpNota tabNota[TFN], int &tln){
	int auxCod, pos, i, j;
	char op;
	clrscr();
	printf("** EXCLUSAO DE DISCIPLINAS **\n");
	printf("\nCodigo: ");
	scanf("%d", &auxCod);
	pos = BuscaDisciplina(tabDisc, tl, auxCod);
	if(pos == -1)
		printf("Codigo nao cadastrado!\n");
	else{
		printf("Excluir %s e as notas dela (S/N)? ", tabDisc[pos].nome); fflush(stdin);
		op = toupper(getche());
		if(op == 'S'){
			for(i=pos; i<tl-1; i++){
				tabDisc[i] = tabDisc[i+1];
			}
			tl--;
			j=0;
			for(i=0; i<tln; i++){
				if(tabNota[i].cod != auxCod)
					tabNota[j++] = tabNota[i];
			}
			tln = j;
			printf("\nDisciplina excluida!\n");
		}
		else
			printf("\nExclusao cancelada!\n");
	}
	getch();
}

void RelDisciplinas(TpDisciplina tabDisc[TFD], int tl){
	int i;
	clrscr();
	printf("** RELATORIO DE DISCIPLINAS **\n\n");
	for(i=0; i<tl; i++){
		printf("Codigo: %d   Disciplina: %s\n", tabDisc[i].cod, tabDisc[i].nome);
	}
	if(tl == 0)
		printf("Nenhuma disciplina cadastrada!\n");
	getch();
}

//------------------------- NOTAS -------------------------

void LerNota(float &nota){
	do{
		printf("Nota (0 a 10): ");
		scanf("%f", &nota);
	}while(nota<0 || nota>10);
}

void CadNota(TpAluno tabAluno[TFA], int tla, TpDisciplina tabDisc[TFD], int tld, TpNota tabNota[TFN], int &tl){
	char auxRA[15];
	int auxCod;
	clrscr();
	printf("** CADASTRO DE NOTAS **\n");
	printf("\nRA (vazio para sair): "); fflush(stdin);
	gets(auxRA);
	while(tl<TFN && strcmp(auxRA, "\0") != 0){
		if(BuscaAluno(tabAluno, tla, auxRA) == -1)
			printf("RA nao cadastrado!\n");
		else{
			printf("Codigo da disciplina: ");
			scanf("%d", &auxCod);
			if(BuscaDisciplina(tabDisc, tld, auxCod) == -1)
				printf("Disciplina nao cadastrada!\n");
			else
			if(BuscaNota(tabNota, tl, auxRA, auxCod) != -1)
				printf("Esse aluno ja tem nota nessa disciplina!\n");
			else{
				strcpy(tabNota[tl].ra, auxRA);
				tabNota[tl].cod = auxCod;
				LerNota(tabNota[tl].nota);
				tl++;
				printf("Nota cadastrada!\n");
			}
		}
		if(tl<TFN){
			printf("\nRA (vazio para sair): "); fflush(stdin);
			gets(auxRA);
		}
	}
}

//serve para alterar e para excluir, muda so o final
void AlterarExcluirNota(TpNota tabNota[TFN], int &tl, char op){
	char auxRA[15];
	int auxCod, pos, i;
	clrscr();
	if(op == 'A')
		printf("** ALTERACAO DE NOTAS **\n");
	else
		printf("** EXCLUSAO DE NOTAS **\n");
	printf("\nRA: "); fflush(stdin);
	gets(auxRA);
	printf("Codigo da disciplina: ");
	scanf("%d", &auxCod);
	pos = BuscaNota(tabNota, tl, auxRA, auxCod);
	if(pos == -1)
		printf("Nota nao cadastrada!\n");
	else{
		printf("Nota atual: %.1f\n", tabNota[pos].nota);
		if(op == 'A'){
			LerNota(tabNota[pos].nota);
			printf("Nota alterada!\n");
		}
		else{
			for(i=pos; i<tl-1; i++){
				tabNota[i] = tabNota[i+1];
			}
			tl--;
			printf("Nota excluida!\n");
		}
	}
	getch();
}

void RelNotas(TpNota tabNota[TFN], int tl){
	int i;
	clrscr();
	printf("** RELATORIO DE NOTAS **\n\n");
	for(i=0; i<tl; i++){
		printf("RA: %s   Disciplina: %d   Nota: %.1f\n", tabNota[i].ra, tabNota[i].cod, tabNota[i].nota);
	}
	if(tl == 0)
		printf("Nenhuma nota cadastrada!\n");
	getch();
}

//------------------------- RELATORIOS -------------------------

void RelReprovados(TpAluno tabAluno[TFA], int tla, TpNota tabNota[TFN], int tln){
	int i, j, cont, total=0;
	clrscr();
	printf("** REPROVADOS EM 2 OU MAIS DISCIPLINAS **\n\n");
	for(i=0; i<tla; i++){
		cont = 0;
		for(j=0; j<tln; j++){
			if(stricmp(tabNota[j].ra, tabAluno[i].ra)==0 && tabNota[j].nota<6)
				cont++;
		}
		if(cont >= 2){
			printf("RA: %s   Nome: %s (%d disciplinas)\n", tabAluno[i].ra, tabAluno[i].nome, cont);
			total++;
		}
	}
	if(total == 0)
		printf("Nenhum aluno!\n");
	getch();
}

void RelLetra(TpAluno tabAluno[TFA], int tl, char letra){
	int i, total=0;
	clrscr();
	printf("** ALUNOS QUE COMECAM COM %c **\n\n", letra);
	for(i=0; i<tl; i++){
		if(toupper(tabAluno[i].nome[0]) == letra){
			printf("RA: %s   Nome: %s\n", tabAluno[i].ra, tabAluno[i].nome);
			total++;
		}
	}
	if(total == 0)
		printf("Nenhum aluno!\n");
	getch();
}

void RelMediaBaixa(TpDisciplina tabDisc[TFD], int tld, TpNota tabNota[TFN], int tln){
	int i, j, cont, total=0;
	float soma;
	clrscr();
	printf("** DISCIPLINAS COM MEDIA ABAIXO DE 6.0 **\n\n");
	for(i=0; i<tld; i++){
		cont = 0;
		soma = 0;
		for(j=0; j<tln; j++){
			if(tabNota[j].cod == tabDisc[i].cod){
				soma = soma + tabNota[j].nota;
				cont++;
			}
		}
		if(cont>0 && soma/cont<6){
			printf("%d - %s   Media: %.2f\n", tabDisc[i].cod, tabDisc[i].nome, soma/cont);
			total++;
		}
	}
	if(total == 0)
		printf("Nenhuma disciplina!\n");
	getch();
}

void RelGeral(TpAluno tabAluno[TFA], int tla, TpDisciplina tabDisc[TFD], int tld, TpNota tabNota[TFN], int tln){
	int i, j, pos, cont;
	clrscr();
	printf("** RELATORIO GERAL **\n");
	for(i=0; i<tla; i++){
		printf("\nRA: %s   Nome: %s\n", tabAluno[i].ra, tabAluno[i].nome);
		cont = 0;
		for(j=0; j<tln; j++){
			if(stricmp(tabNota[j].ra, tabAluno[i].ra) == 0){
				pos = BuscaDisciplina(tabDisc, tld, tabNota[j].cod);
				printf("Disciplina: %d - %s   Nota: %.1f   Situacao: ", tabNota[j].cod, tabDisc[pos].nome, tabNota[j].nota);
				if(tabNota[j].nota >= 6)
					printf("Aprovado\n");
				else
					printf("Reprovado\n");
				cont++;
			}
		}
		if(cont == 0)
			printf("Sem notas\n");
	}
	getch();
}

//------------------------- MENUS -------------------------

char menuPrincipal(){
	clrscr();
	printf("** ALUNOS E DISCIPLINAS **\n\n");
	printf("[A] Alunos\n");
	printf("[B] Disciplinas\n");
	printf("[C] Notas\n");
	printf("[D] Relatorios\n");
	printf("[ESC] Sair\n");
	printf("Opcao desejada: ");
	return toupper(getch());
}

char menuManutencao(char titulo[20]){
	clrscr();
	printf("** %s **\n\n", titulo);
	printf("[A] Cadastrar\n");
	printf("[B] Alterar\n");
	printf("[C] Excluir\n");
	printf("[D] Relatorio\n");
	printf("[ESC] Voltar\n");
	printf("Opcao desejada: ");
	return toupper(getch());
}

char menuRelatorios(){
	clrscr();
	printf("** RELATORIOS **\n\n");
	printf("[A] Reprovados em 2 ou mais disciplinas\n");
	printf("[B] Alunos por letra inicial\n");
	printf("[C] Disciplinas com media abaixo de 6.0\n");
	printf("[D] Relatorio geral\n");
	printf("[ESC] Voltar\n");
	printf("Opcao desejada: ");
	return toupper(getch());
}

int main(){
	TpAluno aluno[TFA];
	TpDisciplina disc[TFD];
	TpNota nota[TFN];
	int tla=0, tld=0, tln=0;
	char op, op2, letra;
	do{
		op = menuPrincipal();
		switch(op){
			case 'A': //Alunos
				do{
					op2 = menuManutencao("ALUNOS");
					switch(op2){
						case 'A': CadAluno(aluno, tla);
								  break;
						case 'B': AlterarAluno(aluno, tla);
								  break;
						case 'C': ExcluirAluno(aluno, tla, nota, tln);
								  break;
						case 'D': RelAlunos(aluno, tla);
								  break;
					}
				}while(op2 != 27);
				break;

			case 'B': //Disciplinas
				do{
					op2 = menuManutencao("DISCIPLINAS");
					switch(op2){
						case 'A': CadDisciplina(disc, tld);
								  break;
						case 'B': AlterarDisciplina(disc, tld);
								  break;
						case 'C': ExcluirDisciplina(disc, tld, nota, tln);
								  break;
						case 'D': RelDisciplinas(disc, tld);
								  break;
					}
				}while(op2 != 27);
				break;

			case 'C': //Notas
				do{
					op2 = menuManutencao("NOTAS");
					switch(op2){
						case 'A': CadNota(aluno, tla, disc, tld, nota, tln);
								  break;
						case 'B': AlterarExcluirNota(nota, tln, 'A');
								  break;
						case 'C': AlterarExcluirNota(nota, tln, 'E');
								  break;
						case 'D': RelNotas(nota, tln);
								  break;
					}
				}while(op2 != 27);
				break;

			case 'D': //Relatorios
				do{
					op2 = menuRelatorios();
					switch(op2){
						case 'A': RelReprovados(aluno, tla, nota, tln);
								  break;
						case 'B': printf("\nLetra: ");
								  letra = toupper(getche());
								  RelLetra(aluno, tla, letra);
								  break;
						case 'C': RelMediaBaixa(disc, tld, nota, tln);
								  break;
						case 'D': RelGeral(aluno, tla, disc, tld, nota, tln);
								  break;
					}
				}while(op2 != 27);
				break;
		}
	}while(op != 27);
	return 0;
}
