#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

//Exercicio 4 - soma de dois vetores do R3

struct TpVetor{
	float x, y, z;
};

void LerVetor(TpVetor &v){
	printf("Digite x y z: ");
	scanf("%f %f %f", &v.x, &v.y, &v.z);
}

TpVetor SomarVetores(TpVetor a, TpVetor b){
	TpVetor soma;
	soma.x = a.x + b.x;
	soma.y = a.y + b.y;
	soma.z = a.z + b.z;
	return soma;
}

int main(){
	TpVetor a, b, soma;
	printf("** Vetor 1 **\n");
	LerVetor(a);
	printf("** Vetor 2 **\n");
	LerVetor(b);
	soma = SomarVetores(a, b);
	printf("Soma: (%.2f, %.2f, %.2f)\n", soma.x, soma.y, soma.z);
	getch();
	return 0;
}
