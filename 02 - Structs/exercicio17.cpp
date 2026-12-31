#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 5

//Exercicio 17 - estoque de um mercado com pedidos, ate o codigo 0

struct TpProduto{
	int codigo, qtde;
	char nome[16];
	float preco;
};

int BuscaProduto(TpProduto tabProd[TF], int tl, int codigo){
	int i=0;
	while(i<tl && tabProd[i].codigo != codigo){
		i++;
	}
	if(i<tl)
		return i;
	else
		return -1;
}

void CadProdutos(TpProduto tabProd[TF], int &tl){
	int auxcod;
	while(tl<TF){
		printf("\nCodigo: ");
		scanf("%d", &auxcod);
		if(auxcod == 0 || BuscaProduto(tabProd, tl, auxcod) != -1)
			printf("Codigo invalido ou ja cadastrado!\n");
		else{
			tabProd[tl].codigo = auxcod;
			printf("Nome: "); fflush(stdin);
			gets(tabProd[tl].nome);
			printf("Preco: ");
			scanf("%f", &tabProd[tl].preco);
			printf("Quantidade: ");
			scanf("%d", &tabProd[tl].qtde);
			tl++;
		}
	}
}

void Pedidos(TpProduto tabProd[TF], int tl){
	int codigo, qtde, pos;
	printf("\n** PEDIDOS **\n");
	printf("Codigo do produto (0 para sair): ");
	scanf("%d", &codigo);
	while(codigo != 0){
		pos = BuscaProduto(tabProd, tl, codigo);
		if(pos == -1)
			printf("Produto nao encontrado!\n");
		else{
			printf("Quantidade: ");
			scanf("%d", &qtde);
			if(qtde>0 && qtde<=tabProd[pos].qtde){
				tabProd[pos].qtde = tabProd[pos].qtde - qtde;
				printf("Pedido atendido! %d x %s = R$ %.2f (restam %d)\n", qtde, tabProd[pos].nome, qtde*tabProd[pos].preco, tabProd[pos].qtde);
			}
			else
				printf("Nao da para atender, estoque de %s: %d\n", tabProd[pos].nome, tabProd[pos].qtde);
		}
		printf("\nCodigo do produto (0 para sair): ");
		scanf("%d", &codigo);
	}
}

int main(){
	TpProduto prod[TF];
	int tl=0;
	CadProdutos(prod, tl);
	clrscr();
	Pedidos(prod, tl);
	getch();
	return 0;
}
