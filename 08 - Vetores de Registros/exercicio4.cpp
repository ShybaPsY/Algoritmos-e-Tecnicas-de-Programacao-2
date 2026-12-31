#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 100
#define TFD 10

//Exercicio 4 - apostas da loteria, terno, quadra e quina

struct TpAposta{
	int numero, qtde, dezena[TFD];
};

int Contido(int vetor[TFD], int tl, int elem){
	int i=0;
	while(i<tl && vetor[i]!=elem){
		i++;
	}
	if(i<tl)
		return 1;
	else
		return 0;
}

//nao deixa repetir dezena
void LerDezenas(int vetor[TFD], int qtde){
	int i=0, dez;
	while(i<qtde){
		printf("Dezena %d: ", i+1);
		scanf("%d", &dez);
		if(Contido(vetor, i, dez))
			printf("Dezena repetida!\n");
		else{
			vetor[i] = dez;
			i++;
		}
	}
}

void CadApostas(TpAposta tabAposta[TF], int &tl){
	int numero;
	printf("Numero da aposta (0 para sair): ");
	scanf("%d", &numero);
	while(tl<TF && numero!=0){
		tabAposta[tl].numero = numero;
		do{
			printf("Quantidade de dezenas (5 a %d): ", TFD);
			scanf("%d", &tabAposta[tl].qtde);
		}while(tabAposta[tl].qtde<5 || tabAposta[tl].qtde>TFD);
		LerDezenas(tabAposta[tl].dezena, tabAposta[tl].qtde);
		tl++;
		if(tl<TF){
			printf("\nNumero da aposta (0 para sair): ");
			scanf("%d", &numero);
		}
	}
}

int Acertos(TpAposta aposta, int sorteio[TFD]){
	int i, cont=0;
	for(i=0; i<5; i++){
		if(Contido(aposta.dezena, aposta.qtde, sorteio[i]))
			cont++;
	}
	return cont;
}

int main(){
	TpAposta aposta[TF];
	int sorteio[TFD], tl=0, i, pontos, terno=0, quadra=0, quina=0;
	CadApostas(aposta, tl);
	printf("\n** Dezenas sorteadas **\n");
	LerDezenas(sorteio, 5);
	clrscr();
	for(i=0; i<tl; i++){
		pontos = Acertos(aposta[i], sorteio);
		switch(pontos){
			case 3: printf("Aposta %d fez o TERNO\n", aposta[i].numero);
					terno++;
					break;
			case 4: printf("Aposta %d fez a QUADRA\n", aposta[i].numero);
					quadra++;
					break;
			case 5: printf("Aposta %d fez a QUINA\n", aposta[i].numero);
					quina++;
					break;
		}
	}
	printf("\nTernos: %d\nQuadras: %d\nQuinas: %d\n", terno, quadra, quina);
	getch();
	return 0;
}
