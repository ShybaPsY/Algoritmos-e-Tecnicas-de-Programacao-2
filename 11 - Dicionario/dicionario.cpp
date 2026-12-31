#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 100
#define TFP 20

//Dicionario portugues / ingles, sempre ordenado pela palavra em portugues

struct TpDicionario{
	char ptbr[TFP], enus[TFP];
};

int BuscaBinaria(TpDicionario dicionario[TF], int tl, char palavra[TFP]){
	int inicio=0, fim=tl-1, meio;
	meio = fim/2;
	while(inicio<fim && stricmp(palavra, dicionario[meio].ptbr)!=0){
		if(stricmp(palavra, dicionario[meio].ptbr)>0)
			inicio = meio+1;
		else
			fim = meio;
		meio = (inicio+fim)/2;
	}
	if(tl>0 && stricmp(palavra, dicionario[meio].ptbr)==0)
		return meio;
	else
		return -1;
}

//a palavra procurada vai para a posicao tl, por isso sempre acha
int BuscaSentinela(TpDicionario dicionario[TF], int tl, char palavra[TFP]){
	int i=0;
	strcpy(dicionario[tl].enus, palavra);
	while(stricmp(dicionario[i].enus, palavra)!=0){
		i++;
	}
	if(i<tl)
		return i;
	else
		return -1;
}

void InsercaoDireta(TpDicionario dicionario[TF], int tl){
	TpDicionario aux;
	while(tl>1 && stricmp(dicionario[tl-1].ptbr, dicionario[tl-2].ptbr)<0){
		//troca
		aux = dicionario[tl-2];
		dicionario[tl-2] = dicionario[tl-1];
		dicionario[tl-1] = aux;
		tl--;
	}
}

void LerPalavra(char texto[40], char palavra[TFP]){
	char aux[100];
	do{
		printf("%s", texto); fflush(stdin);
		gets(aux);
		if(strlen(aux)>=TFP)
			printf("Palavra muito grande!\n");
	}while(strlen(aux)>=TFP);
	strcpy(palavra, aux);
}

//a ultima posicao do vetor fica livre para a sentinela
void Inserir(TpDicionario dicionario[TF], int &tl, char pt[TFP], char en[TFP]){
	if(tl == TF-1)
		printf("Dicionario cheio!\n");
	else
	if(BuscaBinaria(dicionario, tl, pt) != -1)
		printf("Palavra ja cadastrada!\n");
	else{
		strcpy(dicionario[tl].ptbr, pt);
		strcpy(dicionario[tl].enus, en);
		tl++;
		InsercaoDireta(dicionario, tl);
		printf("Palavra cadastrada!\n");
	}
}

void Cadastro(TpDicionario dicionario[TF], int &tl){
	char pt[TFP], en[TFP];
	clrscr();
	printf("** CADASTRO **\n");
	LerPalavra("\nPalavra em portugues (vazio para sair): ", pt);
	while(strcmp(pt, "\0") != 0){
		LerPalavra("Palavra em ingles: ", en);
		if(strcmp(en, "\0") == 0)
			printf("Palavra invalida!\n");
		else
			Inserir(dicionario, tl, pt, en);
		LerPalavra("\nPalavra em portugues (vazio para sair): ", pt);
	}
}

void ConsultaPortugues(TpDicionario dicionario[TF], int &tl){
	char pt[TFP], en[TFP], op;
	int pos;
	clrscr();
	printf("** CONSULTA EM PORTUGUES **\n");
	LerPalavra("\nPalavra: ", pt);
	pos = BuscaBinaria(dicionario, tl, pt);
	if(pos != -1)
		printf("Portugues: %s\nIngles: %s\n", dicionario[pos].ptbr, dicionario[pos].enus);
	else{
		printf("Palavra nao cadastrada!\nDeseja cadastrar (S/N)? ");
		op = toupper(getche());
		printf("\n");
		if(op == 'S'){
			LerPalavra("Palavra em ingles: ", en);
			Inserir(dicionario, tl, pt, en);
		}
	}
	getch();
}

void ConsultaIngles(TpDicionario dicionario[TF], int &tl){
	char pt[TFP], en[TFP], op;
	int pos;
	clrscr();
	printf("** CONSULTA EM INGLES **\n");
	LerPalavra("\nPalavra: ", en);
	pos = BuscaSentinela(dicionario, tl, en);
	if(pos != -1)
		printf("Ingles: %s\nPortugues: %s\n", dicionario[pos].enus, dicionario[pos].ptbr);
	else{
		printf("Palavra nao cadastrada!\nDeseja cadastrar (S/N)? ");
		op = toupper(getche());
		printf("\n");
		if(op == 'S'){
			LerPalavra("Palavra em portugues: ", pt);
			Inserir(dicionario, tl, pt, en);
		}
	}
	getch();
}

//o que nao tem no dicionario fica no idioma de origem
void TraduzirFrase(TpDicionario dicionario[TF], int tl){
	char frase[200], palavra[200], saida[2000];
	int i=0, j, pos;
	clrscr();
	printf("** TRADUZIR FRASE (portugues para ingles) **\n");
	printf("\nFrase: "); fflush(stdin);
	gets(frase);
	strcpy(saida, "");
	while(frase[i]!='\0'){
		while(frase[i]==' '){
			i++;
		}
		j=0;
		while(frase[i]!=' ' && frase[i]!='\0'){
			palavra[j++] = frase[i++];
		}
		palavra[j] = '\0';
		if(j>0){
			pos = BuscaBinaria(dicionario, tl, palavra);
			if(pos != -1)
				strcat(saida, dicionario[pos].enus);
			else
				strcat(saida, palavra);
			strcat(saida, " ");
		}
	}
	printf("Traducao: %s\n", saida);
	getch();
}

void Relatorio(TpDicionario dicionario[TF], int tl){
	int i;
	clrscr();
	printf("** DICIONARIO **\n\n");
	for(i=0; i<tl; i++){
		printf("%s - %s\n", dicionario[i].ptbr, dicionario[i].enus);
	}
	if(tl == 0)
		printf("Nenhuma palavra cadastrada!\n");
	getch();
}

char Menu(){
	clrscr();
	printf("[A] Cadastrar palavras\n");
	printf("[B] Consultar palavra em portugues\n");
	printf("[C] Consultar palavra em ingles\n");
	printf("[D] Traduzir frase\n");
	printf("[E] Mostrar dicionario\n");
	printf("[ESC] Sair\n\n");
	printf("Op: ");
	return toupper(getch());
}

int main(){
	TpDicionario dicionario[TF];
	int tl=0;
	char op;
	do{
		op = Menu();
		switch(op){
			case 'A': Cadastro(dicionario, tl);
					  break;
			case 'B': ConsultaPortugues(dicionario, tl);
					  break;
			case 'C': ConsultaIngles(dicionario, tl);
					  break;
			case 'D': TraduzirFrase(dicionario, tl);
					  break;
			case 'E': Relatorio(dicionario, tl);
					  break;
		}
	}while(op != 27);
	return 0;
}
