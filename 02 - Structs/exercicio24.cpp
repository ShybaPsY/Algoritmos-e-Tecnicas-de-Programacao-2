#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

//Exercicio 24 - quantidade de dias entre duas datas

struct TpData{
	int d, m, a;
};

int Bissexto(int ano){
	if((ano%4==0 && ano%100!=0) || ano%400==0)
		return 1;
	else
		return 0;
}

//conta quantos dias passaram desde 01/01/0001
long ContarDias(TpData data){
	int i, dias[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
	long total=0;
	for(i=1; i<data.a; i++){
		if(Bissexto(i))
			total = total + 366;
		else
			total = total + 365;
	}
	if(Bissexto(data.a))
		dias[1] = 29;
	for(i=0; i<data.m-1; i++){
		total = total + dias[i];
	}
	return total + data.d;
}

long DiferencaDatas(TpData data1, TpData data2){
	long dif = ContarDias(data2) - ContarDias(data1);
	if(dif < 0)
		dif = dif * -1;
	return dif;
}

int main(){
	TpData d1, d2;
	printf("Primeira data (dd mm aaaa): ");
	scanf("%d %d %d", &d1.d, &d1.m, &d1.a);
	printf("Segunda data (dd mm aaaa): ");
	scanf("%d %d %d", &d2.d, &d2.m, &d2.a);
	printf("Passaram %ld dias entre as duas datas\n", DiferencaDatas(d1, d2));
	getch();
	return 0;
}
