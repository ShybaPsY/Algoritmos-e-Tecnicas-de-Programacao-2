#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <math.h>

//Lista de funcoes, os basicos de 1 a 7 e os complementares de 1 a 7
//o exercicio 8 dos basicos e o proprio menu

//Basico 1 - decimal para binario
//o resultado vai em uma string, porque numero grande nao cabe em um int, ex: 5 -> 101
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

//Basico 2 - binario para decimal
int BinarioDecimal(char bin[33]){
	int i, dec=0, exp=0;
	for(i=strlen(bin)-1; i>=0; i--){
		if(bin[i]=='1')
			dec = dec + (int)pow(2.0,exp);
		exp++;
	}
	return dec;
}

//Basico 3 - soma dos divisores proprios igual ao numero
int Perfeito(int num){
	int i, soma=0;
	for(i=1; i<=num/2; i++){
		if(num%i==0)
			soma = soma+i;
	}
	if(num>0 && soma==num)
		return 1;
	else
		return 0;
}

//Complementar 2 - total de segundos
int TotalSegundos(int h, int m, int s){
	return h*3600 + m*60 + s;
}

//Basico 4 - diferenca entre dois horarios
int DiferencaHorario(int h1, int m1, int s1, int h2, int m2, int s2){
	int dif = TotalSegundos(h2,m2,s2) - TotalSegundos(h1,m1,s1);
	if(dif<0) //passou da meia noite
		dif = dif + 24*3600;
	return dif;
}

//Basico 5
void moldura (int ci, int li, int cf, int lf){
	int i;
	gotoxy(ci,li); printf("%c",201);
	gotoxy(cf,li); printf("%c",187);
	gotoxy(ci,lf); printf("%c",200);
	gotoxy(cf,lf); printf("%c",188);
	for (i=ci+1;i<cf;i++){
		gotoxy(i,li);
		printf("%c",205);
		gotoxy(i,lf);
		printf("%c",205);
	}
	for (i=li+1;i<lf;i++){
		gotoxy(ci,i);
		printf("%c",186);
		gotoxy(cf,i);
		printf("%c",186);
	}
}

//Basico 6
double Fatorial(int num){
	double fat=1;
	while(num>1){
		fat = fat*num;
		num--;
	}
	return fat;
}

//Basico 7
void Piano(){
	char tecla;
	clrscr();
	printf("** PIANO **\n\n");
	printf("A-DO  S-RE  D-MI  F-FA  G-SOL  H-LA  J-SI\n");
	printf("[ESC] Sair\n");
	do{
		tecla = toupper(getch());
		switch(tecla){
			case 'A': Beep(261,300);
					  break;
			case 'S': Beep(293,300);
					  break;
			case 'D': Beep(329,300);
					  break;
			case 'F': Beep(349,300);
					  break;
			case 'G': Beep(392,300);
					  break;
			case 'H': Beep(440,300);
					  break;
			case 'J': Beep(493,300);
					  break;
		}
	}while(tecla != 27);
}

//Complementar 1
float PolegadaCm(float pol){
	return pol*2.54;
}

//Complementar 3
int Primo(int num){
	int i=2;
	while(i*i<=num && num%i!=0){
		i++;
	}
	if(num>1 && i*i>num)
		return 1;
	else
		return 0;
}

//Complementar 4 - considera ano de 365 e mes de 30 dias
int IdadeDias(int anos, int meses, int dias){
	return anos*365 + meses*30 + dias;
}

//Complementar 5
int QtdeDivisores(int num){
	int i, cont=0;
	for(i=1; i<=num; i++){
		if(num%i==0)
			cont++;
	}
	return cont;
}

//Complementar 6 - x elevado a y sem usar o pow
double Potencia(double x, int y){
	double pot=1;
	int i, exp=y;
	if(exp<0)
		exp = exp*-1;
	for(i=0; i<exp; i++){
		pot = pot*x;
	}
	if(y<0)
		pot = 1/pot;
	return pot;
}

//Complementar 7
//as notas ficam em uma string, com as mesmas teclas do piano (minuscula = nota curta)
//para trocar a melodia e so mexer na string
void Hino(){
	char notas[60] = "gGhGCgGhGFdDfGHgfFeE";
	int i, tempo, freq;
	clrscr();
	printf("** HINO **\n");
	for(i=0; notas[i]!='\0'; i++){
		if(notas[i]>='a' && notas[i]<='z')
			tempo = 250;
		else
			tempo = 500;
		switch(toupper(notas[i])){
			case 'A': freq = 261;
					  break;
			case 'S': freq = 293;
					  break;
			case 'D': freq = 329;
					  break;
			case 'F': freq = 349;
					  break;
			case 'G': freq = 392;
					  break;
			case 'H': freq = 440;
					  break;
			default: freq = 493;
		}
		Beep(freq,tempo);
	}
}

char Menu(){
	clrscr();
	printf("** FUNCOES **\n\n");
	printf("[A] Decimal para binario\n");
	printf("[B] Binario para decimal\n");
	printf("[C] Numero perfeito\n");
	printf("[D] Diferenca entre horarios\n");
	printf("[E] Moldura\n");
	printf("[F] Fatorial\n");
	printf("[G] Piano\n");
	printf("[H] Polegadas para centimetros\n");
	printf("[I] Total de segundos\n");
	printf("[J] Numero primo\n");
	printf("[K] Idade em dias\n");
	printf("[L] Quantidade de divisores\n");
	printf("[M] Potencia\n");
	printf("[N] Hino\n");
	printf("[ESC] Sair\n");
	printf("Opcao desejada: ");
	return toupper(getch());
}

int main(){
	char op;
	int a, b, c, d, e, f;
	char bin[33];
	float x;
	do{
		op = Menu();
		clrscr();
		switch(op){
			case 'A': printf("Numero decimal: ");
					  scanf("%d", &a);
					  DecimalBinario(a, bin);
					  printf("Binario: %s\n", bin);
					  getch();
					  break;
			case 'B': printf("Numero binario: ");
					  scanf("%32s", bin);
					  printf("Decimal: %d\n", BinarioDecimal(bin));
					  getch();
					  break;
			case 'C': printf("Numero: ");
					  scanf("%d", &a);
					  if(Perfeito(a))
					  	printf("O numero e perfeito\n");
					  else
					  	printf("O numero nao e perfeito\n");
					  getch();
					  break;
			case 'D': printf("Horario inicial (hh mm ss): ");
					  scanf("%d %d %d", &a, &b, &c);
					  printf("Horario final (hh mm ss): ");
					  scanf("%d %d %d", &d, &e, &f);
					  printf("Diferenca: %d segundos\n", DiferencaHorario(a,b,c,d,e,f));
					  getch();
					  break;
			case 'E': printf("Coluna e linha inicial: ");
					  scanf("%d %d", &a, &b);
					  printf("Coluna e linha final: ");
					  scanf("%d %d", &c, &d);
					  clrscr();
					  moldura(a,b,c,d);
					  getch();
					  break;
			case 'F': printf("Numero: ");
					  scanf("%d", &a);
					  printf("Fatorial: %.0f\n", Fatorial(a));
					  getch();
					  break;
			case 'G': Piano();
					  break;
			case 'H': printf("Polegadas: ");
					  scanf("%f", &x);
					  printf("Centimetros: %.2f\n", PolegadaCm(x));
					  getch();
					  break;
			case 'I': printf("Horas, minutos e segundos: ");
					  scanf("%d %d %d", &a, &b, &c);
					  printf("Total: %d segundos\n", TotalSegundos(a,b,c));
					  getch();
					  break;
			case 'J': printf("Numero: ");
					  scanf("%d", &a);
					  if(Primo(a))
					  	printf("O numero e primo\n");
					  else
					  	printf("O numero nao e primo\n");
					  getch();
					  break;
			case 'K': printf("Anos, meses e dias: ");
					  scanf("%d %d %d", &a, &b, &c);
					  printf("Idade em dias: %d\n", IdadeDias(a,b,c));
					  getch();
					  break;
			case 'L': printf("Numero: ");
					  scanf("%d", &a);
					  printf("Divisores: %d\n", QtdeDivisores(a));
					  getch();
					  break;
			case 'M': printf("Base: ");
					  scanf("%f", &x);
					  printf("Expoente: ");
					  scanf("%d", &a);
					  printf("Resultado: %.4f\n", Potencia(x,a));
					  getch();
					  break;
			case 'N': Hino();
					  getch();
					  break;
		}
	}while(op != 27);
	return 0;
}
