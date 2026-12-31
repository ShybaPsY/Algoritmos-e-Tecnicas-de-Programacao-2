#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

//Alunos, disciplinas e notas em arquivos binarios
//status: A = ativo, I = inativo (excluido logicamente)

struct TpAluno{
	char ra[15], nome[40], status;
};

struct TpDisciplina{
	int cod;
	char nome[40], status;
};

struct TpNota{
	char ra[15];
	int cod;
	float nota;
	char status;
};

//------------------------- BUSCAS -------------------------
//devolvem a posicao em bytes do registro ativo, ou -1

int BuscaExaustivaAluno(FILE * ptrArq, char ra[15]){
	TpAluno reg;
	fseek(ptrArq, 0, 0);
	fread(&reg, sizeof(TpAluno), 1, ptrArq);
	while(!feof(ptrArq) && !(stricmp(reg.ra, ra)==0 && reg.status=='A')){
		fread(&reg, sizeof(TpAluno), 1, ptrArq);
	}
	if(!feof(ptrArq))
		return ftell(ptrArq)-sizeof(TpAluno);
	else
		return -1;
}

int BuscaExaustivaNota(FILE * ptrArq, char ra[15], int cod){
	TpNota reg;
	fseek(ptrArq, 0, 0);
	fread(&reg, sizeof(TpNota), 1, ptrArq);
	while(!feof(ptrArq) && !(stricmp(reg.ra, ra)==0 && reg.cod==cod && reg.status=='A')){
		fread(&reg, sizeof(TpNota), 1, ptrArq);
	}
	if(!feof(ptrArq))
		return ftell(ptrArq)-sizeof(TpNota);
	else
		return -1;
}

//o arquivo de disciplinas fica ordenado pelo codigo, entao da para usar a binaria
//quando tem codigo repetido (um inativo e um ativo) o ativo fica depois
int BuscaBinariaDisciplina(FILE * ptrArq, int cod){
	int inicio=0, fim, meio, qtde, pos=-1;
	TpDisciplina reg;
	fseek(ptrArq, 0, 2);
	qtde = ftell(ptrArq)/sizeof(TpDisciplina);
	fim = qtde-1;
	while(inicio<=fim){
		meio = (inicio+fim)/2;
		fseek(ptrArq, meio*sizeof(TpDisciplina), 0);
		fread(&reg, sizeof(TpDisciplina), 1, ptrArq);
		if(reg.cod<=cod){
			if(reg.cod==cod && reg.status=='A')
				pos = meio*sizeof(TpDisciplina);
			inicio = meio+1;
		}
		else
			fim = meio-1;
	}
	return pos;
}

//------------------------- ORDENACAO -------------------------

//o registro novo esta no fim do arquivo, vai trocando ate chegar no lugar dele
void InsDiretaDisciplina(FILE * ptrArq){
	int p, ordenado=0;
	TpDisciplina regA, regB;
	fseek(ptrArq, 0, 2);
	p = ftell(ptrArq)/sizeof(TpDisciplina)-1;
	while(p>0 && ordenado==0){
		fseek(ptrArq, (p-1)*sizeof(TpDisciplina), 0);
		fread(&regA, sizeof(TpDisciplina), 1, ptrArq);
		fread(&regB, sizeof(TpDisciplina), 1, ptrArq);
		if(regB.cod < regA.cod){
			//troca
			fseek(ptrArq, (p-1)*sizeof(TpDisciplina), 0);
			fwrite(&regB, sizeof(TpDisciplina), 1, ptrArq);
			fwrite(&regA, sizeof(TpDisciplina), 1, ptrArq);
			p--;
		}
		else
			ordenado = 1;
	}
}

void OrdenarAlunos(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	int a, b, qtde;
	TpAluno regA, regB;
	fseek(ptrArq, 0, 2);
	qtde = ftell(ptrArq)/sizeof(TpAluno);
	for(a=0; a<qtde-1; a++){
		for(b=a+1; b<qtde; b++){
			fseek(ptrArq, a*sizeof(TpAluno), 0);
			fread(&regA, sizeof(TpAluno), 1, ptrArq);
			fseek(ptrArq, b*sizeof(TpAluno), 0);
			fread(&regB, sizeof(TpAluno), 1, ptrArq);
			if(stricmp(regA.nome, regB.nome)>0){
				//troca
				fseek(ptrArq, a*sizeof(TpAluno), 0);
				fwrite(&regB, sizeof(TpAluno), 1, ptrArq);
				fseek(ptrArq, b*sizeof(TpAluno), 0);
				fwrite(&regA, sizeof(TpAluno), 1, ptrArq);
			}
		}
	}
	fclose(ptrArq);
}

//------------------------- ALUNOS -------------------------

void CadAlunos(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpAluno reg;
	clrscr();
	printf("** CADASTRO DE ALUNOS **\n");
	printf("\nRA (vazio para sair): "); fflush(stdin);
	gets(reg.ra);
	while(strcmp(reg.ra, "\0") != 0){
		if(BuscaExaustivaAluno(ptrArq, reg.ra) != -1)
			printf("RA ja cadastrado!\n");
		else{
			printf("Nome: "); fflush(stdin);
			gets(reg.nome);
			reg.status = 'A';
			fseek(ptrArq, 0, 2);
			fwrite(&reg, sizeof(TpAluno), 1, ptrArq);
			printf("Aluno cadastrado!\n");
		}
		printf("\nRA (vazio para sair): "); fflush(stdin);
		gets(reg.ra);
	}
	fclose(ptrArq);
	OrdenarAlunos(nomeArq);
}

void ConsultarAluno(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb");
	TpAluno reg;
	int pos;
	clrscr();
	printf("** CONSULTA DE ALUNOS **\n");
	printf("\nRA: "); fflush(stdin);
	gets(reg.ra);
	pos = BuscaExaustivaAluno(ptrArq, reg.ra);
	if(pos == -1)
		printf("RA nao cadastrado!\n");
	else{
		fseek(ptrArq, pos, 0);
		fread(&reg, sizeof(TpAluno), 1, ptrArq);
		printf("RA: %s\nNome: %s\n", reg.ra, reg.nome);
	}
	fclose(ptrArq);
	getch();
}

void AlterarAluno(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpAluno reg;
	int pos;
	clrscr();
	printf("** ALTERACAO DE ALUNOS **\n");
	printf("\nRA: "); fflush(stdin);
	gets(reg.ra);
	pos = BuscaExaustivaAluno(ptrArq, reg.ra);
	if(pos == -1)
		printf("RA nao cadastrado!\n");
	else{
		fseek(ptrArq, pos, 0);
		fread(&reg, sizeof(TpAluno), 1, ptrArq);
		printf("Nome atual: %s\n", reg.nome);
		printf("Nome novo: "); fflush(stdin);
		gets(reg.nome);
		fseek(ptrArq, pos, 0);
		fwrite(&reg, sizeof(TpAluno), 1, ptrArq);
		printf("Aluno alterado!\n");
	}
	fclose(ptrArq);
	OrdenarAlunos(nomeArq);
	getch();
}

//inativa todas as notas do aluno ou da disciplina que foi excluida
//se Cod for 0 procura pelo RA
void InativarNotas(char nomeArq[50], char ra[15], int cod){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpNota reg;
	int i, qtde;
	fseek(ptrArq, 0, 2);
	qtde = ftell(ptrArq)/sizeof(TpNota);
	for(i=0; i<qtde; i++){
		fseek(ptrArq, i*sizeof(TpNota), 0);
		fread(&reg, sizeof(TpNota), 1, ptrArq);
		if((cod==0 && stricmp(reg.ra, ra)==0) || (cod!=0 && reg.cod==cod)){
			reg.status = 'I';
			fseek(ptrArq, i*sizeof(TpNota), 0);
			fwrite(&reg, sizeof(TpNota), 1, ptrArq);
		}
	}
	fclose(ptrArq);
}

void ExclusaoLogicaAluno(char nomeArq[50], char arqNotas[50]){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpAluno reg;
	int pos;
	clrscr();
	printf("** EXCLUSAO LOGICA DE ALUNOS **\n");
	printf("\nRA: "); fflush(stdin);
	gets(reg.ra);
	pos = BuscaExaustivaAluno(ptrArq, reg.ra);
	if(pos == -1)
		printf("RA nao cadastrado!\n");
	else{
		fseek(ptrArq, pos, 0);
		fread(&reg, sizeof(TpAluno), 1, ptrArq);
		printf("Excluir %s e as notas dele (S/N)? ", reg.nome);
		if(toupper(getche()) == 'S'){
			reg.status = 'I';
			fseek(ptrArq, pos, 0);
			fwrite(&reg, sizeof(TpAluno), 1, ptrArq);
			InativarNotas(arqNotas, reg.ra, 0);
			printf("\nAluno excluido!\n");
		}
		else
			printf("\nExclusao cancelada!\n");
	}
	fclose(ptrArq);
	getch();
}

void RelAlunos(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb");
	TpAluno reg;
	clrscr();
	printf("** RELATORIO DE ALUNOS **\n\n");
	fread(&reg, sizeof(TpAluno), 1, ptrArq);
	while(!feof(ptrArq)){
		if(reg.status == 'A')
			printf("RA: %s   Nome: %s\n", reg.ra, reg.nome);
		fread(&reg, sizeof(TpAluno), 1, ptrArq);
	}
	fclose(ptrArq);
	getch();
}

//------------------------- DISCIPLINAS -------------------------

void CadDisciplinas(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpDisciplina reg;
	clrscr();
	printf("** CADASTRO DE DISCIPLINAS **\n");
	printf("\nCodigo (0 para sair): ");
	scanf("%d", &reg.cod);
	while(reg.cod != 0){
		if(BuscaBinariaDisciplina(ptrArq, reg.cod) != -1)
			printf("Codigo ja cadastrado!\n");
		else{
			printf("Nome: "); fflush(stdin);
			gets(reg.nome);
			reg.status = 'A';
			fseek(ptrArq, 0, 2);
			fwrite(&reg, sizeof(TpDisciplina), 1, ptrArq);
			InsDiretaDisciplina(ptrArq);
			printf("Disciplina cadastrada!\n");
		}
		printf("\nCodigo (0 para sair): ");
		scanf("%d", &reg.cod);
	}
	fclose(ptrArq);
}

void ConsultarDisciplina(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb");
	TpDisciplina reg;
	int pos;
	clrscr();
	printf("** CONSULTA DE DISCIPLINAS **\n");
	printf("\nCodigo: ");
	scanf("%d", &reg.cod);
	pos = BuscaBinariaDisciplina(ptrArq, reg.cod);
	if(pos == -1)
		printf("Codigo nao cadastrado!\n");
	else{
		fseek(ptrArq, pos, 0);
		fread(&reg, sizeof(TpDisciplina), 1, ptrArq);
		printf("Codigo: %d\nDisciplina: %s\n", reg.cod, reg.nome);
	}
	fclose(ptrArq);
	getch();
}

void AlterarDisciplina(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpDisciplina reg;
	int pos;
	clrscr();
	printf("** ALTERACAO DE DISCIPLINAS **\n");
	printf("\nCodigo: ");
	scanf("%d", &reg.cod);
	pos = BuscaBinariaDisciplina(ptrArq, reg.cod);
	if(pos == -1)
		printf("Codigo nao cadastrado!\n");
	else{
		fseek(ptrArq, pos, 0);
		fread(&reg, sizeof(TpDisciplina), 1, ptrArq);
		printf("Nome atual: %s\n", reg.nome);
		printf("Nome novo: "); fflush(stdin);
		gets(reg.nome);
		fseek(ptrArq, pos, 0);
		fwrite(&reg, sizeof(TpDisciplina), 1, ptrArq);
		printf("Disciplina alterada!\n");
	}
	fclose(ptrArq);
	getch();
}

void ExclusaoLogicaDisciplina(char nomeArq[50], char arqNotas[50]){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpDisciplina reg;
	int pos;
	clrscr();
	printf("** EXCLUSAO LOGICA DE DISCIPLINAS **\n");
	printf("\nCodigo: ");
	scanf("%d", &reg.cod);
	pos = BuscaBinariaDisciplina(ptrArq, reg.cod);
	if(pos == -1)
		printf("Codigo nao cadastrado!\n");
	else{
		fseek(ptrArq, pos, 0);
		fread(&reg, sizeof(TpDisciplina), 1, ptrArq);
		printf("Excluir %s e as notas dela (S/N)? ", reg.nome); fflush(stdin);
		if(toupper(getche()) == 'S'){
			reg.status = 'I';
			fseek(ptrArq, pos, 0);
			fwrite(&reg, sizeof(TpDisciplina), 1, ptrArq);
			InativarNotas(arqNotas, "", reg.cod);
			printf("\nDisciplina excluida!\n");
		}
		else
			printf("\nExclusao cancelada!\n");
	}
	fclose(ptrArq);
	getch();
}

void RelDisciplinas(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb");
	TpDisciplina reg;
	clrscr();
	printf("** RELATORIO DE DISCIPLINAS **\n\n");
	fread(&reg, sizeof(TpDisciplina), 1, ptrArq);
	while(!feof(ptrArq)){
		if(reg.status == 'A')
			printf("Codigo: %d   Disciplina: %s\n", reg.cod, reg.nome);
		fread(&reg, sizeof(TpDisciplina), 1, ptrArq);
	}
	fclose(ptrArq);
	getch();
}

//------------------------- NOTAS -------------------------

void LerNota(float &nota){
	do{
		printf("Nota (0 a 10): ");
		scanf("%f", &nota);
	}while(nota<0 || nota>10);
}

void CadNotas(char arqAlunos[50], char arqDisc[50], char nomeArq[50]){
	FILE * ptrAluno = fopen(arqAlunos, "rb");
	FILE * ptrDisc = fopen(arqDisc, "rb");
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpNota reg;
	clrscr();
	printf("** CADASTRO DE NOTAS **\n");
	printf("\nRA (vazio para sair): "); fflush(stdin);
	gets(reg.ra);
	while(strcmp(reg.ra, "\0") != 0){
		if(BuscaExaustivaAluno(ptrAluno, reg.ra) == -1)
			printf("RA nao cadastrado!\n");
		else{
			printf("Codigo da disciplina: ");
			scanf("%d", &reg.cod);
			if(BuscaBinariaDisciplina(ptrDisc, reg.cod) == -1)
				printf("Disciplina nao cadastrada!\n");
			else
			if(BuscaExaustivaNota(ptrArq, reg.ra, reg.cod) != -1)
				printf("Esse aluno ja tem nota nessa disciplina!\n");
			else{
				LerNota(reg.nota);
				reg.status = 'A';
				fseek(ptrArq, 0, 2);
				fwrite(&reg, sizeof(TpNota), 1, ptrArq);
				printf("Nota cadastrada!\n");
			}
		}
		printf("\nRA (vazio para sair): "); fflush(stdin);
		gets(reg.ra);
	}
	fclose(ptrAluno);
	fclose(ptrDisc);
	fclose(ptrArq);
}

//op: C = consultar, A = alterar, E = excluir (logica)
void MexerNota(char nomeArq[50], char op){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpNota reg;
	int pos;
	clrscr();
	switch(op){
		case 'C': printf("** CONSULTA DE NOTAS **\n");
				  break;
		case 'A': printf("** ALTERACAO DE NOTAS **\n");
				  break;
		case 'E': printf("** EXCLUSAO LOGICA DE NOTAS **\n");
				  break;
	}
	printf("\nRA: "); fflush(stdin);
	gets(reg.ra);
	printf("Codigo da disciplina: ");
	scanf("%d", &reg.cod);
	pos = BuscaExaustivaNota(ptrArq, reg.ra, reg.cod);
	if(pos == -1)
		printf("Nota nao cadastrada!\n");
	else{
		fseek(ptrArq, pos, 0);
		fread(&reg, sizeof(TpNota), 1, ptrArq);
		printf("Nota atual: %.1f\n", reg.nota);
		if(op == 'A'){
			LerNota(reg.nota);
			printf("Nota alterada!\n");
		}
		if(op == 'E'){
			reg.status = 'I';
			printf("Nota excluida!\n");
		}
		fseek(ptrArq, pos, 0);
		fwrite(&reg, sizeof(TpNota), 1, ptrArq);
	}
	fclose(ptrArq);
	getch();
}

void RelNotas(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb");
	TpNota reg;
	clrscr();
	printf("** RELATORIO DE NOTAS **\n\n");
	fread(&reg, sizeof(TpNota), 1, ptrArq);
	while(!feof(ptrArq)){
		if(reg.status == 'A')
			printf("RA: %s   Disciplina: %d   Nota: %.1f\n", reg.ra, reg.cod, reg.nota);
		fread(&reg, sizeof(TpNota), 1, ptrArq);
	}
	fclose(ptrArq);
	getch();
}

//------------------------- EXCLUSAO FISICA -------------------------
//copia so os ativos para um arquivo novo e troca pelo antigo

int ExclusaoFisicaAlunos(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb");
	FILE * ptrNovo = fopen("Novo.dat", "wb");
	TpAluno reg;
	int cont=0;
	fread(&reg, sizeof(TpAluno), 1, ptrArq);
	while(!feof(ptrArq)){
		if(reg.status == 'A')
			fwrite(&reg, sizeof(TpAluno), 1, ptrNovo);
		else
			cont++;
		fread(&reg, sizeof(TpAluno), 1, ptrArq);
	}
	fclose(ptrArq);
	fclose(ptrNovo);
	remove(nomeArq);
	rename("Novo.dat", nomeArq);
	return cont;
}

int ExclusaoFisicaDisciplinas(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb");
	FILE * ptrNovo = fopen("Novo.dat", "wb");
	TpDisciplina reg;
	int cont=0;
	fread(&reg, sizeof(TpDisciplina), 1, ptrArq);
	while(!feof(ptrArq)){
		if(reg.status == 'A')
			fwrite(&reg, sizeof(TpDisciplina), 1, ptrNovo);
		else
			cont++;
		fread(&reg, sizeof(TpDisciplina), 1, ptrArq);
	}
	fclose(ptrArq);
	fclose(ptrNovo);
	remove(nomeArq);
	rename("Novo.dat", nomeArq);
	return cont;
}

int ExclusaoFisicaNotas(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb");
	FILE * ptrNovo = fopen("Novo.dat", "wb");
	TpNota reg;
	int cont=0;
	fread(&reg, sizeof(TpNota), 1, ptrArq);
	while(!feof(ptrArq)){
		if(reg.status == 'A')
			fwrite(&reg, sizeof(TpNota), 1, ptrNovo);
		else
			cont++;
		fread(&reg, sizeof(TpNota), 1, ptrArq);
	}
	fclose(ptrArq);
	fclose(ptrNovo);
	remove(nomeArq);
	rename("Novo.dat", nomeArq);
	return cont;
}

//------------------------- RELATORIOS -------------------------

void RelReprovados(char arqAlunos[50], char arqNotas[50]){
	FILE * ptrAluno = fopen(arqAlunos, "rb");
	FILE * ptrNota = fopen(arqNotas, "rb");
	TpAluno regA;
	TpNota regN;
	int cont, total=0;
	clrscr();
	printf("** REPROVADOS EM 2 OU MAIS DISCIPLINAS **\n\n");
	fread(&regA, sizeof(TpAluno), 1, ptrAluno);
	while(!feof(ptrAluno)){
		if(regA.status == 'A'){
			cont = 0;
			fseek(ptrNota, 0, 0);
			fread(&regN, sizeof(TpNota), 1, ptrNota);
			while(!feof(ptrNota)){
				if(regN.status=='A' && stricmp(regN.ra, regA.ra)==0 && regN.nota<6)
					cont++;
				fread(&regN, sizeof(TpNota), 1, ptrNota);
			}
			if(cont >= 2){
				printf("RA: %s   Nome: %s (%d disciplinas)\n", regA.ra, regA.nome, cont);
				total++;
			}
		}
		fread(&regA, sizeof(TpAluno), 1, ptrAluno);
	}
	if(total == 0)
		printf("Nenhum aluno!\n");
	fclose(ptrAluno);
	fclose(ptrNota);
	getch();
}

void RelLetra(char nomeArq[50], char letra){
	FILE * ptrArq = fopen(nomeArq, "rb");
	TpAluno reg;
	int total=0;
	clrscr();
	printf("** ALUNOS QUE COMECAM COM %c **\n\n", letra);
	fread(&reg, sizeof(TpAluno), 1, ptrArq);
	while(!feof(ptrArq)){
		if(reg.status=='A' && toupper(reg.nome[0])==letra){
			printf("RA: %s   Nome: %s\n", reg.ra, reg.nome);
			total++;
		}
		fread(&reg, sizeof(TpAluno), 1, ptrArq);
	}
	if(total == 0)
		printf("Nenhum aluno!\n");
	fclose(ptrArq);
	getch();
}

void RelMediaBaixa(char arqDisc[50], char arqNotas[50]){
	FILE * ptrDisc = fopen(arqDisc, "rb");
	FILE * ptrNota = fopen(arqNotas, "rb");
	TpDisciplina regD;
	TpNota regN;
	int cont, total=0;
	float soma;
	clrscr();
	printf("** DISCIPLINAS COM MEDIA ABAIXO DE 6.0 **\n\n");
	fread(&regD, sizeof(TpDisciplina), 1, ptrDisc);
	while(!feof(ptrDisc)){
		if(regD.status == 'A'){
			cont = 0;
			soma = 0;
			fseek(ptrNota, 0, 0);
			fread(&regN, sizeof(TpNota), 1, ptrNota);
			while(!feof(ptrNota)){
				if(regN.status=='A' && regN.cod==regD.cod){
					soma = soma + regN.nota;
					cont++;
				}
				fread(&regN, sizeof(TpNota), 1, ptrNota);
			}
			if(cont>0 && soma/cont<6){
				printf("%d - %s   Media: %.2f\n", regD.cod, regD.nome, soma/cont);
				total++;
			}
		}
		fread(&regD, sizeof(TpDisciplina), 1, ptrDisc);
	}
	if(total == 0)
		printf("Nenhuma disciplina!\n");
	fclose(ptrDisc);
	fclose(ptrNota);
	getch();
}

void RelGeral(char arqAlunos[50], char arqDisc[50], char arqNotas[50]){
	FILE * ptrAluno = fopen(arqAlunos, "rb");
	FILE * ptrDisc = fopen(arqDisc, "rb");
	FILE * ptrNota = fopen(arqNotas, "rb");
	TpAluno regA;
	TpDisciplina regD;
	TpNota regN;
	int cont, pos;
	clrscr();
	printf("** RELATORIO GERAL **\n");
	fread(&regA, sizeof(TpAluno), 1, ptrAluno);
	while(!feof(ptrAluno)){
		if(regA.status == 'A'){
			printf("\nRA: %s   Nome: %s\n", regA.ra, regA.nome);
			cont = 0;
			fseek(ptrNota, 0, 0);
			fread(&regN, sizeof(TpNota), 1, ptrNota);
			while(!feof(ptrNota)){
				if(regN.status=='A' && stricmp(regN.ra, regA.ra)==0){
					pos = BuscaBinariaDisciplina(ptrDisc, regN.cod);
					fseek(ptrDisc, pos, 0);
					fread(&regD, sizeof(TpDisciplina), 1, ptrDisc);
					printf("Disciplina: %d - %s   Nota: %.1f   Situacao: ", regD.cod, regD.nome, regN.nota);
					if(regN.nota >= 6)
						printf("Aprovado\n");
					else
						printf("Reprovado\n");
					cont++;
				}
				fread(&regN, sizeof(TpNota), 1, ptrNota);
			}
			if(cont == 0)
				printf("Sem notas\n");
		}
		fread(&regA, sizeof(TpAluno), 1, ptrAluno);
	}
	fclose(ptrAluno);
	fclose(ptrDisc);
	fclose(ptrNota);
	getch();
}

//------------------------- MENUS -------------------------

char menuPrincipal(){
	clrscr();
	printf("** ALUNOS E DISCIPLINAS (ARQUIVOS) **\n\n");
	printf("[A] Alunos\n");
	printf("[B] Disciplinas\n");
	printf("[C] Notas\n");
	printf("[D] Relatorios\n");
	printf("[E] Exclusao fisica\n");
	printf("[ESC] Sair\n");
	printf("Opcao desejada: ");
	return toupper(getch());
}

char menuManutencao(char titulo[20]){
	clrscr();
	printf("** %s **\n\n", titulo);
	printf("[A] Cadastrar\n");
	printf("[B] Consultar\n");
	printf("[C] Alterar\n");
	printf("[D] Excluir (logica)\n");
	printf("[E] Relatorio\n");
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

//cria o arquivo se ele ainda nao existe
void CriarArquivo(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "ab+");
	fclose(ptrArq);
}

int main(){
	char op, op2, letra;
	CriarArquivo("Alunos.dat");
	CriarArquivo("Disciplinas.dat");
	CriarArquivo("Notas.dat");
	do{
		op = menuPrincipal();
		switch(op){
			case 'A': //Alunos
				do{
					op2 = menuManutencao("ALUNOS");
					switch(op2){
						case 'A': CadAlunos("Alunos.dat");
								  break;
						case 'B': ConsultarAluno("Alunos.dat");
								  break;
						case 'C': AlterarAluno("Alunos.dat");
								  break;
						case 'D': ExclusaoLogicaAluno("Alunos.dat", "Notas.dat");
								  break;
						case 'E': RelAlunos("Alunos.dat");
								  break;
					}
				}while(op2 != 27);
				break;

			case 'B': //Disciplinas
				do{
					op2 = menuManutencao("DISCIPLINAS");
					switch(op2){
						case 'A': CadDisciplinas("Disciplinas.dat");
								  break;
						case 'B': ConsultarDisciplina("Disciplinas.dat");
								  break;
						case 'C': AlterarDisciplina("Disciplinas.dat");
								  break;
						case 'D': ExclusaoLogicaDisciplina("Disciplinas.dat", "Notas.dat");
								  break;
						case 'E': RelDisciplinas("Disciplinas.dat");
								  break;
					}
				}while(op2 != 27);
				break;

			case 'C': //Notas
				do{
					op2 = menuManutencao("NOTAS");
					switch(op2){
						case 'A': CadNotas("Alunos.dat", "Disciplinas.dat", "Notas.dat");
								  break;
						case 'B': MexerNota("Notas.dat", 'C');
								  break;
						case 'C': MexerNota("Notas.dat", 'A');
								  break;
						case 'D': MexerNota("Notas.dat", 'E');
								  break;
						case 'E': RelNotas("Notas.dat");
								  break;
					}
				}while(op2 != 27);
				break;

			case 'D': //Relatorios
				do{
					op2 = menuRelatorios();
					switch(op2){
						case 'A': RelReprovados("Alunos.dat", "Notas.dat");
								  break;
						case 'B': printf("\nLetra: ");
								  letra = toupper(getche());
								  RelLetra("Alunos.dat", letra);
								  break;
						case 'C': RelMediaBaixa("Disciplinas.dat", "Notas.dat");
								  break;
						case 'D': RelGeral("Alunos.dat", "Disciplinas.dat", "Notas.dat");
								  break;
					}
				}while(op2 != 27);
				break;

			case 'E': //Exclusao fisica
				clrscr();
				printf("** EXCLUSAO FISICA **\n\n");
				printf("Alunos apagados: %d\n", ExclusaoFisicaAlunos("Alunos.dat"));
				printf("Disciplinas apagadas: %d\n", ExclusaoFisicaDisciplinas("Disciplinas.dat"));
				printf("Notas apagadas: %d\n", ExclusaoFisicaNotas("Notas.dat"));
				getch();
				break;
		}
	}while(op != 27);
	return 0;
}
