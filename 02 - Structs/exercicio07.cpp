#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

//Exercicio 7 - criacao dos tipos Horario, Data, Compromisso e Byte

typedef unsigned char Byte; //unsigned char tem 8 bits

struct TpHorario{
	int h, m, s;
};

struct TpData{
	int d, m, a;
};

struct TpCompromisso{
	TpData data;
	TpHorario horario;
	char texto[60];
};

int main(){
	TpCompromisso comp;
	Byte b = 255;
	comp.data.d = 26;
	comp.data.m = 10;
	comp.data.a = 2024;
	comp.horario.h = 19;
	comp.horario.m = 30;
	comp.horario.s = 0;
	strcpy(comp.texto, "Prova de ATP2");
	printf("%d/%d/%d as %d:%d:%d - %s\n", comp.data.d, comp.data.m, comp.data.a, comp.horario.h, comp.horario.m, comp.horario.s, comp.texto);
	printf("Maior valor de um Byte: %d\n", b);
	getch();
	return 0;
}
