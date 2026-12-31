#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TFP 10
#define TFC 30
#define TFV 500

//Exercicio 2 - revendedora de pecas, tudo em vetores paralelos
//Venda[][0] = cliente, Venda[][1] = produto, Venda[][2] = quantidade

void CadProdutos(char produto[TFP][40], float preco[TFP], int estoque[TFP], int &tlp){
	char auxNome[40];
	clrscr();
	printf("** Cadastro de Produtos (vazio para sair) **\n");
	printf("\nDescricao: "); fflush(stdin);
	gets(auxNome);
	while(tlp<TFP && strcmp(auxNome, "\0") != 0){
		strcpy(produto[tlp], auxNome);
		printf("Preco: ");
		scanf("%f", &preco[tlp]);
		printf("Estoque: ");
		scanf("%d", &estoque[tlp]);
		tlp++;
		if(tlp<TFP){
			printf("\nDescricao: "); fflush(stdin);
			gets(auxNome);
		}
	}
}

void CadClientes(char cliente[TFC][30], int &tlc){
	char auxNome[30];
	clrscr();
	printf("** Cadastro de Clientes (vazio para sair) **\n");
	printf("\nNome: "); fflush(stdin);
	gets(auxNome);
	while(tlc<TFC && strcmp(auxNome, "\0") != 0){
		strcpy(cliente[tlc], auxNome);
		tlc++;
		if(tlc<TFC){
			printf("Nome: "); fflush(stdin);
			gets(auxNome);
		}
	}
}

int BuscaCliente(char cliente[TFC][30], int tlc, char nome[30]){
	int i=0;
	while(i<tlc && stricmp(cliente[i], nome)!=0){
		i++;
	}
	if(i<tlc)
		return i;
	else
		return -1;
}

int BuscaProduto(char produto[TFP][40], int tlp, char nome[40]){
	int i=0;
	while(i<tlp && stricmp(produto[i], nome)!=0){
		i++;
	}
	if(i<tlp)
		return i;
	else
		return -1;
}

void Vender(char produto[TFP][40], int estoque[TFP], int tlp, char cliente[TFC][30], int tlc, int venda[TFV][3], int &tlv){
	char auxNome[40];
	int posc, posp, qtde;
	clrscr();
	printf("** Vendas (cliente vazio para sair) **\n");
	printf("\nCliente: "); fflush(stdin);
	gets(auxNome);
	while(strcmp(auxNome, "\0") != 0){
		posc = BuscaCliente(cliente, tlc, auxNome);
		if(posc == -1)
			printf("Cliente nao cadastrado!\n");
		else{
			printf("Produto (vazio para fechar a venda): "); fflush(stdin);
			gets(auxNome);
			while(tlv<TFV && strcmp(auxNome, "\0") != 0){
				posp = BuscaProduto(produto, tlp, auxNome);
				if(posp == -1)
					printf("Produto nao cadastrado!\n");
				else{
					printf("Quantidade: ");
					scanf("%d", &qtde);
					if(qtde <= 0)
						printf("Quantidade invalida!\n");
					else
					if(qtde > estoque[posp])
						printf("Estoque insuficiente! So tem %d\n", estoque[posp]);
					else{
						venda[tlv][0] = posc;
						venda[tlv][1] = posp;
						venda[tlv][2] = qtde;
						tlv++;
						estoque[posp] = estoque[posp] - qtde;
						printf("Item vendido!\n");
					}
				}
				printf("Produto (vazio para fechar a venda): "); fflush(stdin);
				gets(auxNome);
			}
		}
		printf("\nCliente: "); fflush(stdin);
		gets(auxNome);
	}
}

void RelVendas(char produto[TFP][40], float preco[TFP], char cliente[TFC][30], int tlc, int venda[TFV][3], int tlv){
	int c, i, comprou;
	float total, geral=0;
	clrscr();
	printf("** RELATORIO DE VENDAS **\n");
	for(c=0; c<tlc; c++){
		total = 0;
		comprou = 0;
		for(i=0; i<tlv; i++){
			if(venda[i][0] == c){
				if(comprou == 0){
					printf("\nCliente: %s\n", cliente[c]);
					comprou = 1;
				}
				printf("%s: %d x R$ %.2f = R$ %.2f\n", produto[venda[i][1]], venda[i][2], preco[venda[i][1]], venda[i][2]*preco[venda[i][1]]);
				total = total + venda[i][2]*preco[venda[i][1]];
			}
		}
		if(comprou == 1)
			printf("Total do cliente: R$ %.2f\n", total);
		geral = geral + total;
	}
	printf("\nTotal das vendas: R$ %.2f\n", geral);
}

void RelEstoque(char produto[TFP][40], int estoque[TFP], int tlp){
	int i;
	printf("\n** ESTOQUE FINAL **\n");
	for(i=0; i<tlp; i++){
		printf("%s: %d\n", produto[i], estoque[i]);
	}
}

int main(){
	char produto[TFP][40], cliente[TFC][30];
	float preco[TFP];
	int estoque[TFP], venda[TFV][3], tlp=0, tlc=0, tlv=0;
	CadProdutos(produto, preco, estoque, tlp);
	CadClientes(cliente, tlc);
	Vender(produto, estoque, tlp, cliente, tlc, venda, tlv);
	RelVendas(produto, preco, cliente, tlc, venda, tlv);
	RelEstoque(produto, estoque, tlp);
	getch();
	return 0;
}
