#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 100

//Revisao de cadeia de caracteres, um menu com uma opcao para cada exercicio

void LerTexto(char texto[TF]){
	printf("Texto: "); fflush(stdin);
	gets(texto);
}

//Exercicio 1
int ContarVogais(char texto[TF]){
	int i, cont=0;
	char c;
	for(i=0; texto[i]!='\0'; i++){
		c = toupper(texto[i]);
		if(c=='A' || c=='E' || c=='I' || c=='O' || c=='U')
			cont++;
	}
	return cont;
}

//Exercicio 2
//os codigos sao da tabela do console do windows (850), por isso vai em numero
void TirarAcentos(char texto[TF]){
	int i, j, qtde=24;
	unsigned char com[24] = {160,131,198,133, 130,136, 161, 162,147,228, 163,129, 135, 181,182,199,183, 144,210, 214, 224,226,229, 128};
	char sem[25] = "aaaaeeiooouucAAAAEEIOOOC";
	unsigned char c;
	for(i=0; texto[i]!='\0'; i++){
		c = texto[i];
		if(c == 233) //U com acento
			texto[i] = 'U';
		else{
			j=0;
			while(j<qtde && c!=com[j]){
				j++;
			}
			if(j<qtde)
				texto[i] = sem[j];
		}
	}
}

//Exercicio 3
void IniciaisMaiusculas(char texto[TF]){
	int i;
	for(i=0; texto[i]!='\0'; i++){
		if(i==0 || texto[i-1]==' ')
			texto[i] = toupper(texto[i]);
		else
			texto[i] = tolower(texto[i]);
	}
}

//Exercicio 4
int ContarPalavras(char texto[TF]){
	int i, cont=0;
	for(i=0; texto[i]!='\0'; i++){
		if(texto[i]!=' ' && (i==0 || texto[i-1]==' '))
			cont++;
	}
	return cont;
}

//Exercicio 5
int LetrasDiferentes(char palavra[21]){
	int i, j, cont=0;
	for(i=0; palavra[i]!='\0'; i++){
		//so conta se for a primeira vez que a letra aparece
		j=0;
		while(j<i && toupper(palavra[j])!=toupper(palavra[i])){
			j++;
		}
		if(j==i)
			cont++;
	}
	return cont;
}

//Exercicio 6
int Palindroma(char palavra[TF]){
	int i=0, j=strlen(palavra)-1;
	while(i<j && toupper(palavra[i])==toupper(palavra[j])){
		i++;
		j--;
	}
	if(i>=j)
		return 1;
	else
		return 0;
}

void VerificarPalindromas(char texto[TF]){
	int i=0, j;
	char palavra[TF];
	while(texto[i]!='\0'){
		while(texto[i]==' '){
			i++;
		}
		j=0;
		while(texto[i]!=' ' && texto[i]!='\0'){
			palavra[j++] = texto[i++];
		}
		palavra[j] = '\0';
		if(j>0){
			if(Palindroma(palavra))
				printf("%s - E palindroma\n", palavra);
			else
				printf("%s - Nao e palindroma\n", palavra);
		}
	}
}

//Exercicio 7
void TirarEspacos(char entrada[TF], char saida[TF]){
	int i, j=0;
	for(i=0; entrada[i]!='\0'; i++){
		if(entrada[i]!=' ')
			saida[j++] = entrada[i];
	}
	saida[j] = '\0';
}

//Exercicio 8
void DuplicarLetras(char entrada[TF], char saida[TF*2]){
	int i, j=0;
	for(i=0; entrada[i]!='\0'; i++){
		saida[j++] = entrada[i];
		if(entrada[i]!=' ')
			saida[j++] = entrada[i];
	}
	saida[j] = '\0';
}

char Menu(){
	clrscr();
	printf("** REVISAO DE STRINGS **\n\n");
	printf("[A] Contar vogais\n");
	printf("[B] Tirar acentos\n");
	printf("[C] Iniciais em maiusculo\n");
	printf("[D] Contar palavras\n");
	printf("[E] Letras diferentes de uma palavra\n");
	printf("[F] Palavras palindromas\n");
	printf("[G] Tirar espacos\n");
	printf("[H] Duplicar letras\n");
	printf("[ESC] Sair\n");
	printf("Opcao desejada: ");
	return toupper(getch());
}

int main(){
	char texto[TF], saida[TF*2], op;
	do{
		op = Menu();
		clrscr();
		if(op>='A' && op<='H')
			LerTexto(texto);
		switch(op){
			case 'A': printf("Vogais: %d\n", ContarVogais(texto));
					  getch();
					  break;
			case 'B': TirarAcentos(texto);
					  printf("Sem acento: %s\n", texto);
					  getch();
					  break;
			case 'C': IniciaisMaiusculas(texto);
					  printf("Resultado: %s\n", texto);
					  getch();
					  break;
			case 'D': printf("Palavras: %d\n", ContarPalavras(texto));
					  getch();
					  break;
			case 'E': if(strlen(texto)>20)
					  	printf("A palavra pode ter ate 20 caracteres!\n");
					  else
					  	printf("Letras diferentes: %d\n", LetrasDiferentes(texto));
					  getch();
					  break;
			case 'F': VerificarPalindromas(texto);
					  getch();
					  break;
			case 'G': TirarEspacos(texto, saida);
					  printf("Resultado: %s\n", saida);
					  getch();
					  break;
			case 'H': DuplicarLetras(texto, saida);
					  printf("Resultado: %s\n", saida);
					  getch();
					  break;
		}
	}while(op != 27);
	return 0;
}
