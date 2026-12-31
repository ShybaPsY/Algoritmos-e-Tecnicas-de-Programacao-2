#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 5

//Exercicio 15 - agenda com 5 compromissos, consulta por mes e ano

struct TpData{
	int d, m, a;
};

struct TpCompromisso{
	char texto[61];
	TpData data;
};

void CadCompromissos(TpCompromisso tabComp[TF], int &tl){
	while(tl<TF){
		printf("\nCompromisso: "); fflush(stdin);
		gets(tabComp[tl].texto);
		printf("Data (dd mm aaaa): ");
		scanf("%d %d %d", &tabComp[tl].data.d, &tabComp[tl].data.m, &tabComp[tl].data.a);
		tl++;
	}
}

void ConsultarMes(TpCompromisso tabComp[TF], int tl, int m, int a){
	int i, cont=0;
	for(i=0; i<tl; i++){
		if(tabComp[i].data.m==m && tabComp[i].data.a==a){
			printf("%d/%d/%d - %s\n", tabComp[i].data.d, tabComp[i].data.m, tabComp[i].data.a, tabComp[i].texto);
			cont++;
		}
	}
	if(cont == 0)
		printf("Nenhum compromisso nesse mes!\n");
}

int main(){
	TpCompromisso comp[TF];
	int tl=0, m, a;
	CadCompromissos(comp, tl);
	printf("\nMes (0 para sair): ");
	scanf("%d", &m);
	while(m != 0){
		printf("Ano: ");
		scanf("%d", &a);
		ConsultarMes(comp, tl, m, a);
		printf("\nMes (0 para sair): ");
		scanf("%d", &m);
	}
	getch();
	return 0;
}
