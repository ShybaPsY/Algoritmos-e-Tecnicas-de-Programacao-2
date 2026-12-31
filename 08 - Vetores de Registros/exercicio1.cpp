#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 50

//Exercicio 1 - pontos das equipes de um rallye com 3 etapas

struct TpEquipe{
	int inscricao;
	float tempo[3], pontos[3], total;
};

int BuscaEquipe(TpEquipe tabEquipe[TF], int tl, int inscricao){
	int i=0;
	while(i<tl && tabEquipe[i].inscricao != inscricao){
		i++;
	}
	if(i<tl)
		return i;
	else
		return -1;
}

void CadEquipes(TpEquipe tabEquipe[TF], int &tl){
	int aux, i;
	printf("\nInscricao da equipe (0 para sair): ");
	scanf("%d", &aux);
	while(tl<TF && aux!=0){
		if(BuscaEquipe(tabEquipe, tl, aux) != -1)
			printf("Equipe ja cadastrada!\n");
		else{
			tabEquipe[tl].inscricao = aux;
			tabEquipe[tl].total = 0;
			for(i=0; i<3; i++){
				printf("Tempo da etapa %d (min): ", i+1);
				scanf("%f", &tabEquipe[tl].tempo[i]);
			}
			tl++;
		}
		if(tl<TF){
			printf("\nInscricao da equipe (0 para sair): ");
			scanf("%d", &aux);
		}
	}
}

//calcula os pontos de todas as equipes em uma etapa
void PontosEtapa(TpEquipe tabEquipe[TF], int tl, float padrao, int etapa){
	int i;
	float z;
	for(i=0; i<tl; i++){
		z = padrao - tabEquipe[i].tempo[etapa];
		if(z<0) //a diferenca vale para mais ou para menos
			z = z*-1;
		if(z<3)
			tabEquipe[i].pontos[etapa] = 100;
		else
		if(z<=5)
			tabEquipe[i].pontos[etapa] = 80;
		else
			tabEquipe[i].pontos[etapa] = 80-((z-5)/5);
		tabEquipe[i].total = tabEquipe[i].total + tabEquipe[i].pontos[etapa];
	}
}

void RelEquipes(TpEquipe tabEquipe[TF], int tl){
	int i, pos=0;
	printf("\nEquipe\tEtapa 1\tEtapa 2\tEtapa 3\tTotal\n");
	for(i=0; i<tl; i++){
		printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", tabEquipe[i].inscricao, tabEquipe[i].pontos[0], tabEquipe[i].pontos[1], tabEquipe[i].pontos[2], tabEquipe[i].total);
		if(tabEquipe[i].total > tabEquipe[pos].total)
			pos = i;
	}
	printf("\nEquipe vencedora: %d com %.2f pontos\n", tabEquipe[pos].inscricao, tabEquipe[pos].total);
}

int main(){
	TpEquipe equipe[TF];
	float padrao[3];
	int tl=0, i;
	for(i=0; i<3; i++){
		printf("Tempo padrao da etapa %d (min): ", i+1);
		scanf("%f", &padrao[i]);
	}
	CadEquipes(equipe, tl);
	if(tl == 0)
		printf("Nenhuma equipe cadastrada!\n");
	else{
		for(i=0; i<3; i++){
			PontosEtapa(equipe, tl, padrao[i], i);
		}
		RelEquipes(equipe, tl);
	}
	getch();
	return 0;
}
