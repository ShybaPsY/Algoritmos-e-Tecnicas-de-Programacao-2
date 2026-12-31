#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 100

//Modularizacao e parametrizacao com vetores, um menu com uma opcao para cada exercicio

void LerVetor(int vetor[TF], int &tl){
	int num;
	tl = 0;
	printf("Digite os valores (0 para parar): ");
	scanf("%d", &num);
	while(tl<TF && num!=0){
		vetor[tl] = num;
		tl++;
		if(tl<TF)
			scanf("%d", &num);
	}
}

void ExibirVetor(int vetor[TF*2], int tl){
	int i;
	if(tl == 0)
		printf("(vazio)");
	for(i=0; i<tl; i++){
		printf("%d ", vetor[i]);
	}
	printf("\n");
}

//Exercicio 1
void MaisFrequente(int vetor[TF], int tl, int &valor, int &vezes){
	int i, j, cont;
	vezes = 0;
	for(i=0; i<tl; i++){
		cont = 0;
		for(j=0; j<tl; j++){
			if(vetor[i] == vetor[j])
				cont++;
		}
		if(cont > vezes){
			vezes = cont;
			valor = vetor[i];
		}
	}
}

//Exercicio 2
int Somar(int vetor[TF], int tl){
	int i, soma=0;
	for(i=0; i<tl; i++){
		soma = soma + vetor[i];
	}
	return soma;
}

//Exercicio 3
int Contido(int vetor[TF*2], int tl, int elem){
	int i=0;
	while(i<tl && vetor[i]!=elem){
		i++;
	}
	if(i<tl)
		return 1;
	else
		return 0;
}

//Exercicio 4
void DecimalBinario(int num, char bin[33]){
	int i, tl=0;
	char aux;
	do{
		bin[tl++] = num%2 + '0';
		num = num/2;
	}while(num>0);
	bin[tl] = '\0';
	//os restos saem ao contrario, ai tem que inverter
	for(i=0; i<tl/2; i++){
		aux = bin[i];
		bin[i] = bin[tl-1-i];
		bin[tl-1-i] = aux;
	}
}

//Exercicio 5a - tem no primeiro e nao tem no segundo
void Subtracao(int v1[TF], int tl1, int v2[TF], int tl2, int v3[TF], int &tl3){
	int i;
	tl3 = 0;
	for(i=0; i<tl1; i++){
		if(Contido(v2,tl2,v1[i])==0 && Contido(v3,tl3,v1[i])==0)
			v3[tl3++] = v1[i];
	}
}

//Exercicio 5b - tem nos dois
void Interseccao(int v1[TF], int tl1, int v2[TF], int tl2, int v3[TF], int &tl3){
	int i;
	tl3 = 0;
	for(i=0; i<tl1; i++){
		if(Contido(v2,tl2,v1[i])==1 && Contido(v3,tl3,v1[i])==0)
			v3[tl3++] = v1[i];
	}
}

//Exercicio 5c - os dois vetores precisam estar ordenados
void Merge(int v1[TF], int tl1, int v2[TF], int tl2, int v3[TF*2], int &tl3){
	int i=0, j=0;
	tl3 = 0;
	while(i<tl1 && j<tl2){
		if(v1[i] <= v2[j])
			v3[tl3++] = v1[i++];
		else
			v3[tl3++] = v2[j++];
	}
	//um dos dois ainda pode ter sobrado, ai e so copiar
	while(i<tl1){
		v3[tl3++] = v1[i++];
	}
	while(j<tl2){
		v3[tl3++] = v2[j++];
	}
}

//Exercicio 6
void Uniao(int v1[TF], int tl1, int v2[TF], int tl2, int v3[TF*2], int &tl3){
	int i;
	tl3 = 0;
	for(i=0; i<tl1; i++){
		if(Contido(v3,tl3,v1[i])==0)
			v3[tl3++] = v1[i];
	}
	for(i=0; i<tl2; i++){
		if(Contido(v3,tl3,v2[i])==0)
			v3[tl3++] = v2[i];
	}
}

//Exercicio 7 - pares na frente, impares atras, no mesmo vetor
void SepararPares(int vetor[TF], int tl){
	int i=0, j=tl-1, aux;
	while(i<j){
		if(vetor[i]%2==0)
			i++;
		else
		if(vetor[j]%2!=0)
			j--;
		else{
			//troca
			aux = vetor[i];
			vetor[i] = vetor[j];
			vetor[j] = aux;
		}
	}
}

void OrdenarVetor(int vetor[TF], int tl){
	int a,b,aux;
	for(a=0; a<tl-1; a++){
		for(b=a+1; b<tl; b++){
			if(vetor[a] > vetor[b]){
				//troca
				aux = vetor[a];
				vetor[a] = vetor[b];
				vetor[b] = aux;
			}
		}
	}
}

char Menu(){
	clrscr();
	printf("** MODULARIZACAO **\n\n");
	printf("[A] Valor mais frequente\n");
	printf("[B] Soma dos elementos\n");
	printf("[C] Verificar se o valor esta no vetor\n");
	printf("[D] Decimal para binario\n");
	printf("[E] Subtracao de conjuntos\n");
	printf("[F] Interseccao de conjuntos\n");
	printf("[G] Merge\n");
	printf("[H] Uniao de conjuntos\n");
	printf("[I] Separar pares e impares\n");
	printf("[ESC] Sair\n");
	printf("Opcao desejada: ");
	return toupper(getch());
}

int main(){
	int v1[TF], v2[TF], v3[TF*2], tl1, tl2, tl3, num, vezes;
	char op, bin[33];
	do{
		op = Menu();
		clrscr();
		if(op>='A' && op<='I' && op!='D')
			LerVetor(v1, tl1);
		if(op>='E' && op<='H')
			LerVetor(v2, tl2);
		switch(op){
			case 'A': MaisFrequente(v1, tl1, num, vezes);
					  if(vezes>0)
					  	printf("Valor %d aparece %d vez(es)\n", num, vezes);
					  else
					  	printf("Vetor vazio!\n");
					  getch();
					  break;
			case 'B': printf("Soma: %d\n", Somar(v1, tl1));
					  getch();
					  break;
			case 'C': printf("Valor a procurar: ");
					  scanf("%d", &num);
					  if(Contido(v1, tl1, num))
					  	printf("O valor esta no vetor\n");
					  else
					  	printf("O valor nao esta no vetor\n");
					  getch();
					  break;
			case 'D': printf("Numero decimal: ");
					  scanf("%d", &num);
					  DecimalBinario(num, bin);
					  printf("Binario: %s\n", bin);
					  getch();
					  break;
			case 'E': Subtracao(v1, tl1, v2, tl2, v3, tl3);
					  ExibirVetor(v3, tl3);
					  getch();
					  break;
			case 'F': Interseccao(v1, tl1, v2, tl2, v3, tl3);
					  ExibirVetor(v3, tl3);
					  getch();
					  break;
			case 'G': OrdenarVetor(v1, tl1);
					  OrdenarVetor(v2, tl2);
					  Merge(v1, tl1, v2, tl2, v3, tl3);
					  ExibirVetor(v3, tl3);
					  getch();
					  break;
			case 'H': Uniao(v1, tl1, v2, tl2, v3, tl3);
					  ExibirVetor(v3, tl3);
					  getch();
					  break;
			case 'I': SepararPares(v1, tl1);
					  ExibirVetor(v1, tl1);
					  getch();
					  break;
		}
	}while(op != 27);
	return 0;
}
