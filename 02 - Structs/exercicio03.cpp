#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

//Exercicio 3 - diz se um ponto esta dentro de um retangulo
//v1 = canto inferior esquerdo, v2 = canto superior direito

struct TpPonto{
	int x, y;
};

void VerificarPonto(TpPonto p, TpPonto v1, TpPonto v2){
	if(p.x>=v1.x && p.x<=v2.x && p.y>=v1.y && p.y<=v2.y)
		printf("O ponto (%d,%d) esta DENTRO do retangulo\n", p.x, p.y);
	else
		printf("O ponto (%d,%d) esta FORA do retangulo\n", p.x, p.y);
}

int main(){
	TpPonto p, v1, v2;
	printf("Vertice inferior esquerdo (x y): ");
	scanf("%d %d", &v1.x, &v1.y);
	printf("Vertice superior direito (x y): ");
	scanf("%d %d", &v2.x, &v2.y);
	printf("Ponto (x y): ");
	scanf("%d %d", &p.x, &p.y);
	VerificarPonto(p, v1, v2);
	getch();
	return 0;
}
