#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 52
#define TFM 5

//Exercicio 10 - baralho tradicional, sorteia 5 cartas para cada um dos 2 jogadores

struct TpCarta{
	int valor;     //1 = As, 11 = Valete, 12 = Dama, 13 = Rei
	int naipe;     //3 = copas, 4 = ouros, 5 = paus, 6 = espadas (tabela ASCII)
};

struct TpJogador{
	char nome[30];
	TpCarta mao[TFM];
	int qtde;
};

void MontarBaralho(TpCarta baralho[TF], int &tl){
	int n, v;
	tl = 0;
	for(n=3; n<=6; n++){
		for(v=1; v<=13; v++){
			baralho[tl].naipe = n;
			baralho[tl].valor = v;
			tl++;
		}
	}
}

//sorteia uma carta e tira ela do baralho, assim nao repete
TpCarta SortearCarta(TpCarta baralho[TF], int &tl){
	int i, pos = rand()%tl;
	TpCarta carta = baralho[pos];
	for(i=pos; i<tl-1; i++){
		baralho[i] = baralho[i+1];
	}
	tl--;
	return carta;
}

void ExibirCarta(TpCarta c){
	if(c.naipe==3 || c.naipe==4)
		textcolor(12);
	else
		textcolor(15);
	switch(c.valor){
		case 1: printf("A%c ", c.naipe);
				break;
		case 11: printf("J%c ", c.naipe);
				 break;
		case 12: printf("Q%c ", c.naipe);
				 break;
		case 13: printf("K%c ", c.naipe);
				 break;
		default: printf("%d%c ", c.valor, c.naipe);
	}
	textcolor(7);
}

void ExibirMao(TpJogador jog){
	int i;
	printf("\n%s: ", jog.nome);
	for(i=0; i<jog.qtde; i++){
		ExibirCarta(jog.mao[i]);
	}
	printf("\n");
}

int main(){
	TpCarta baralho[TF];
	TpJogador jog[2];
	int tl, i, j;
	srand(time(0));
	MontarBaralho(baralho, tl);
	for(j=0; j<2; j++){
		printf("Nome do jogador %d: ", j+1); fflush(stdin);
		gets(jog[j].nome);
		jog[j].qtde = 0;
	}
	//da uma carta para cada um por vez
	for(i=0; i<TFM; i++){
		for(j=0; j<2; j++){
			jog[j].mao[jog[j].qtde] = SortearCarta(baralho, tl);
			jog[j].qtde++;
		}
	}
	clrscr();
	for(j=0; j<2; j++){
		ExibirMao(jog[j]);
	}
	printf("\nCartas que sobraram: %d\n", tl);
	getch();
	return 0;
}
