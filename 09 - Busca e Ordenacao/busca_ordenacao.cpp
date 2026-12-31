#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 21

//Metodos de busca e de ordenacao em vetor
//TF tem uma posicao a mais por causa da sentinela

void LerVetor(int v[TF], int &tl){
	int num;
	tl = 0;
	printf("Digite os valores (0 para parar): ");
	scanf("%d", &num);
	while(tl<TF-1 && num!=0){
		v[tl] = num;
		tl++;
		if(tl<TF-1)
			scanf("%d", &num);
	}
}

void ExibirVetor(int v[TF], int tl){
	int i;
	for(i=0; i<tl; i++){
		printf("%d ", v[i]);
	}
	printf("\n");
}

int BuscaExaustiva(int v[TF], int tl, int elem){
	int i=0;
	while(i<tl && elem != v[i]){
		i++;
	}
	if(i<tl) //achou
		return i;
	else
		return -1;
}

int BuscaSentinela(int v[TF], int tl, int elem){
	int i=0;
	v[tl] = elem;
	while(elem != v[i]){
		i++;
	}
	if(i<tl) //achou
		return i;
	else
		return -1;
}

//o vetor tem que estar ordenado
int BuscaSeqInd(int v[TF], int tl, int elem){
	int i=0;
	while(i<tl && elem > v[i]){
		i++;
	}
	if(i<tl && elem == v[i]) //achou
		return i;
	else
		return -1;
}

//o vetor tem que estar ordenado
int BuscaBinaria(int v[TF], int tl, int elem){
	int inicio=0, fim=tl-1, meio;
	meio = fim/2;
	while(inicio<fim && elem!=v[meio]){
		if(v[meio]<elem)
			inicio = meio+1;
		else
			fim = meio;
		meio = (inicio+fim)/2;
	}
	if(tl>0 && elem==v[meio])
		return meio;
	else
		return -1;
}

//coloca o ultimo elemento no lugar certo, o resto ja tem que estar ordenado
void InsDireta(int v[TF], int tl){
	int p=tl-1, aux;
	while(p>0 && v[p]<v[p-1]){
		//troca
		aux = v[p];
		v[p] = v[p-1];
		v[p-1] = aux;
		p--;
	}
}

void OrdenaInsercao(int v[TF], int tl){
	int i;
	for(i=2; i<=tl; i++){
		InsDireta(v, i);
	}
}

//desafio: para sozinho quando passa uma vez inteira sem trocar nada
void OrdenaBolha(int v[TF], int tl, int &voltas){
	int aux, a, qtde=tl, trocou=1;
	voltas = 0;
	while(qtde>1 && trocou==1){
		trocou = 0;
		for(a=0; a<qtde-1; a++){
			if(v[a] > v[a+1]){
				//troca
				aux = v[a];
				v[a] = v[a+1];
				v[a+1] = aux;
				trocou = 1;
			}
		}
		qtde--;
		voltas++;
	}
}

int PosicaoMaior(int v[TF], int tl){
	int i, posMaior=0;
	for(i=1; i<tl; i++){
		if(v[i] > v[posMaior])
			posMaior = i;
	}
	return posMaior;
}

void SelecaoDireta(int v[TF], int tl){
	int aux, posMaior;
	while(tl > 1){
		posMaior = PosicaoMaior(v, tl);
		if(posMaior < tl-1){
			//troca
			aux = v[posMaior];
			v[posMaior] = v[tl-1];
			v[tl-1] = aux;
		}
		tl--;
	}
}

void ExibirBusca(int pos){
	if(pos == -1)
		printf("Valor nao encontrado!\n");
	else
		printf("Valor encontrado na posicao %d\n", pos);
}

char Menu(){
	clrscr();
	printf("** BUSCA E ORDENACAO **\n\n");
	printf("[A] Busca exaustiva\n");
	printf("[B] Busca com sentinela\n");
	printf("[C] Busca sequencial indexada\n");
	printf("[D] Busca binaria\n");
	printf("[E] Insercao direta\n");
	printf("[F] Bolha\n");
	printf("[G] Selecao direta\n");
	printf("[ESC] Sair\n");
	printf("Opcao desejada: ");
	return toupper(getch());
}

int main(){
	int v[TF], tl, num, voltas;
	char op;
	do{
		op = Menu();
		clrscr();
		if(op>='A' && op<='G')
			LerVetor(v, tl);
		if(op=='C' || op=='D') //essas duas precisam do vetor ordenado
			OrdenaInsercao(v, tl);
		if(op>='A' && op<='D'){
			ExibirVetor(v, tl);
			printf("Valor a procurar: ");
			scanf("%d", &num);
		}
		switch(op){
			case 'A': ExibirBusca(BuscaExaustiva(v, tl, num));
					  getch();
					  break;
			case 'B': ExibirBusca(BuscaSentinela(v, tl, num));
					  getch();
					  break;
			case 'C': ExibirBusca(BuscaSeqInd(v, tl, num));
					  getch();
					  break;
			case 'D': ExibirBusca(BuscaBinaria(v, tl, num));
					  getch();
					  break;
			case 'E': OrdenaInsercao(v, tl);
					  ExibirVetor(v, tl);
					  getch();
					  break;
			case 'F': OrdenaBolha(v, tl, voltas);
					  ExibirVetor(v, tl);
					  printf("Voltas: %d\n", voltas);
					  getch();
					  break;
			case 'G': SelecaoDireta(v, tl);
					  ExibirVetor(v, tl);
					  getch();
					  break;
		}
	}while(op != 27);
	return 0;
}
