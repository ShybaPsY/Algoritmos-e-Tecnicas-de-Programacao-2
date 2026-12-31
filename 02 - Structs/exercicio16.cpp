#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 5

//Exercicio 16 - consumo de energia de 5 eletrodomesticos

struct TpEletro{
	char nome[16];
	float potencia; //kW
	float tempo;    //horas por dia
};

void CadEletros(TpEletro tabEletro[TF], int &tl){
	while(tl<TF){
		printf("\nNome: "); fflush(stdin);
		gets(tabEletro[tl].nome);
		printf("Potencia (kW): ");
		scanf("%f", &tabEletro[tl].potencia);
		printf("Horas ligado por dia: ");
		scanf("%f", &tabEletro[tl].tempo);
		tl++;
	}
}

float ConsumoTotal(TpEletro tabEletro[TF], int tl, int dias){
	int i;
	float total=0;
	for(i=0; i<tl; i++){
		total = total + tabEletro[i].potencia*tabEletro[i].tempo*dias;
	}
	return total;
}

void RelConsumo(TpEletro tabEletro[TF], int tl, int dias){
	int i;
	float consumo, total=ConsumoTotal(tabEletro, tl, dias);
	printf("\nConsumo total em %d dias: %.2f kWh\n", dias, total);
	for(i=0; i<tl; i++){
		consumo = tabEletro[i].potencia*tabEletro[i].tempo*dias;
		if(total > 0)
			printf("%s: %.2f kWh - %.2f%%\n", tabEletro[i].nome, consumo, consumo/total*100);
		else
			printf("%s: %.2f kWh\n", tabEletro[i].nome, consumo);
	}
}

int main(){
	TpEletro eletro[TF];
	int tl=0, dias;
	CadEletros(eletro, tl);
	printf("\nTempo em dias: ");
	scanf("%d", &dias);
	RelConsumo(eletro, tl, dias);
	getch();
	return 0;
}
