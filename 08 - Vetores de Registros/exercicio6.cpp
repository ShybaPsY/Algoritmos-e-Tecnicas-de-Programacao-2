#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TFD 30
#define TFJ 40

//Exercicio 6 - numero que mais saiu no jogo de dados, por dia e no mes
//os 1200 numeros sao sorteados para nao ter que digitar tudo

void SortearMes(int jogo[TFD][TFJ]){
	int i, j;
	for(i=0; i<TFD; i++){
		for(j=0; j<TFJ; j++){
			jogo[i][j] = rand()%6+1;
		}
	}
}

void ContarNumeros(int linha[TFJ], int tl, int cont[7]){
	int i;
	for(i=0; i<7; i++){
		cont[i] = 0;
	}
	for(i=0; i<tl; i++){
		cont[linha[i]]++;
	}
}

int Vencedor(int cont[7]){
	int i, pos=1;
	for(i=2; i<=6; i++){
		if(cont[i] > cont[pos])
			pos = i;
	}
	return pos;
}

int main(){
	int jogo[TFD][TFJ], cont[7], mes[7], i, j;
	srand(time(0));
	SortearMes(jogo);
	for(i=0; i<7; i++){
		mes[i] = 0;
	}
	for(i=0; i<TFD; i++){
		ContarNumeros(jogo[i], TFJ, cont);
		printf("Dia %d - Resultado Diario: %d (saiu %d vezes)\n", i+1, Vencedor(cont), cont[Vencedor(cont)]);
		for(j=1; j<=6; j++){
			mes[j] = mes[j] + cont[j];
		}
	}
	printf("\nResultado Mensal do Jogo: %d (saiu %d vezes)\n", Vencedor(mes), mes[Vencedor(mes)]);
	getch();
	return 0;
}
