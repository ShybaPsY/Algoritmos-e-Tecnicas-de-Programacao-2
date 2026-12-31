#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 200
#define TFN 20
#define TFP 30

//Lista de strings, exercicios de 1 a 17, um menu com uma opcao para cada um

//Exercicio 1
int Tamanho(char texto[TF]){
	return strlen(texto);
}

//Exercicio 2
void Concatenar(char cad1[TF], char cad2[TF], char cad3[TF*2]){
	strcpy(cad3, cad1);
	strcat(cad3, " ");
	strcat(cad3, cad2);
}

//Exercicio 3
void InserirFinal(char texto[TF], char c){
	int tam = strlen(texto);
	texto[tam] = c;
	texto[tam+1] = '\0';
}

//Exercicio 4
void Remover(char texto[TF], int inicio, int quant){
	int i, tam = strlen(texto);
	if(inicio>=0 && inicio<tam && quant>0){
		if(inicio+quant > tam)
			quant = tam-inicio;
		for(i=inicio; i+quant<=tam; i++){
			texto[i] = texto[i+quant];
		}
	}
}

//Exercicio 5
int MenorTamanho(char str1[TF], char str2[TF]){
	if(strlen(str1) < strlen(str2))
		return 1;
	else
		return 0;
}

//Exercicio 6
int Iguais(char str1[TF], char str2[TF]){
	if(strcmp(str1, str2) == 0)
		return 1;
	else
		return 0;
}

//Exercicio 7
void InserirSub(char frase[TF*2], char palavra[TF], int posicao){
	int i, tamf = strlen(frase), tamp = strlen(palavra);
	if(posicao>=0 && posicao<=tamf){
		//abre espaco e depois coloca a palavra
		for(i=tamf; i>=posicao; i--){
			frase[i+tamp] = frase[i];
		}
		for(i=0; i<tamp; i++){
			frase[posicao+i] = palavra[i];
		}
	}
}

//Exercicio 8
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

//Exercicio 9
int ContarPalavras(char texto[TF]){
	int i, cont=0;
	for(i=0; texto[i]!='\0'; i++){
		if(texto[i]!=' ' && (i==0 || texto[i-1]==' '))
			cont++;
	}
	return cont;
}

//Exercicio 10
void TirarEspacos(char s[TF]){
	int i, j=0;
	for(i=0; s[i]!='\0'; i++){
		if(s[i]!=' ')
			s[j++] = s[i];
	}
	s[j] = '\0';
}

//Exercicio 11
void RealParaString(float valor, char texto[30]){
	int i;
	sprintf(texto, "%.2f", valor);
	for(i=0; texto[i]!='\0'; i++){
		if(texto[i]=='.')
			texto[i] = ',';
	}
}

//Exercicio 12
void Inverter(char texto[TF]){
	int i=0, j=strlen(texto)-1;
	char aux;
	while(i<j){
		//troca
		aux = texto[i];
		texto[i] = texto[j];
		texto[j] = aux;
		i++;
		j--;
	}
}

//pega a proxima palavra a partir de i, devolve 0 quando o texto acabou
int ProximaPalavra(char texto[TF], int &i, char palavra[TF]){
	int j=0;
	while(texto[i]==' '){
		i++;
	}
	while(texto[i]!=' ' && texto[i]!='\0'){
		palavra[j++] = texto[i++];
	}
	palavra[j] = '\0';
	if(j>0)
		return 1;
	else
		return 0;
}

//Exercicio 13
int ProcurarPalavra(char frase[TF], char palavra[TF]){
	int i=0, cont=0;
	char aux[TF];
	while(ProximaPalavra(frase, i, aux)){
		if(stricmp(aux, palavra)==0)
			cont++;
	}
	return cont;
}

//Exercicio 14
void DataExtenso(char data[11]){
	char mes[12][12] = {"Janeiro","Fevereiro","Marco","Abril","Maio","Junho","Julho","Agosto","Setembro","Outubro","Novembro","Dezembro"};
	int d, m, a;
	//cada caractere menos '0' vira o numero dele
	if(strlen(data) != 10)
		printf("Data invalida!\n");
	else{
		d = (data[0]-'0')*10 + (data[1]-'0');
		m = (data[3]-'0')*10 + (data[4]-'0');
		a = (data[6]-'0')*1000 + (data[7]-'0')*100 + (data[8]-'0')*10 + (data[9]-'0');
		if(m<1 || m>12 || d<1 || d>31)
			printf("Data invalida!\n");
		else
			printf("Presidente Prudente, %d de %s de %d.\n", d, mes[m-1], a);
	}
}

//Exercicio 15
void Interseccao(char frase1[TF], char frase2[TF], char frase3[TF]){
	int i=0;
	char palavra[TF];
	frase3[0] = '\0';
	while(ProximaPalavra(frase1, i, palavra)){
		//so entra se tem na frase 2 e ainda nao foi para a frase 3
		if(ProcurarPalavra(frase2, palavra)>0 && ProcurarPalavra(frase3, palavra)==0){
			if(strlen(frase3)>0)
				strcat(frase3, " ");
			strcat(frase3, palavra);
		}
	}
}

//Exercicio 16
void CadNomes(char nomes[TFN][TFP], int &tl){
	char auxNome[TFP];
	tl = 0;
	printf("Nome (vazio para sair): "); fflush(stdin);
	gets(auxNome);
	while(tl<TFN && strcmp(auxNome, "\0")!=0){
		strcpy(nomes[tl], auxNome);
		tl++;
		if(tl<TFN){
			printf("Nome (vazio para sair): "); fflush(stdin);
			gets(auxNome);
		}
	}
}

void ConsultarIntervalo(char nomes[TFN][TFP], int tl, char ini, char fim){
	int i;
	ini = toupper(ini);
	fim = toupper(fim);
	for(i=0; i<tl; i++){
		if(toupper(nomes[i][0])>=ini && toupper(nomes[i][0])<=fim)
			printf("%s\n", nomes[i]);
	}
}

//Exercicio 17
void TrocarPalavra(char texto[TF], char antiga[TF], char nova[TF], char saida[TF*4]){
	int i=0;
	char palavra[TF];
	saida[0] = '\0';
	while(ProximaPalavra(texto, i, palavra)){
		if(strlen(saida)>0)
			strcat(saida, " ");
		if(stricmp(palavra, antiga)==0)
			strcat(saida, nova);
		else
			strcat(saida, palavra);
	}
}

void LerTexto(char msg[30], char texto[TF]){
	printf("%s: ", msg); fflush(stdin);
	gets(texto);
}

char Menu(){
	clrscr();
	printf("** STRINGS **\n\n");
	printf("[A] Tamanho\n");
	printf("[B] Concatenar duas cadeias\n");
	printf("[C] Inserir caractere no final\n");
	printf("[D] Remover caracteres\n");
	printf("[E] Comparar pelo tamanho\n");
	printf("[F] Comparar pelo conteudo\n");
	printf("[G] Inserir palavra em uma posicao\n");
	printf("[H] Contar vogais\n");
	printf("[I] Contar palavras\n");
	printf("[J] Tirar espacos\n");
	printf("[K] Numero real para string\n");
	printf("[L] Inverter\n");
	printf("[M] Procurar palavra\n");
	printf("[N] Data por extenso\n");
	printf("[O] Interseccao de duas frases\n");
	printf("[P] Nomes em um intervalo\n");
	printf("[Q] Trocar palavra\n");
	printf("[ESC] Sair\n");
	printf("Opcao desejada: ");
	return toupper(getch());
}

int main(){
	char str1[TF*2], str2[TF], str3[TF*4], nova[TF], nomes[TFN][TFP], op, c, c2;
	int pos, quant, tl;
	float valor;
	do{
		op = Menu();
		clrscr();
		switch(op){
			case 'A': LerTexto("Texto", str1);
					  printf("Tamanho: %d\n", Tamanho(str1));
					  getch();
					  break;
			case 'B': LerTexto("Cadeia 1", str1);
					  LerTexto("Cadeia 2", str2);
					  Concatenar(str1, str2, str3);
					  printf("Cadeia concatenada: %s\n", str3);
					  getch();
					  break;
			case 'C': LerTexto("Texto", str1);
					  printf("Caractere: ");
					  c = getche();
					  InserirFinal(str1, c);
					  printf("\nResultado: %s\n", str1);
					  getch();
					  break;
			case 'D': LerTexto("Texto", str1);
					  printf("Inicio e quantidade: ");
					  scanf("%d %d", &pos, &quant);
					  Remover(str1, pos, quant);
					  printf("Resultado: %s\n", str1);
					  getch();
					  break;
			case 'E': LerTexto("String 1", str1);
					  LerTexto("String 2", str2);
					  if(MenorTamanho(str1, str2))
					  	printf("A string 1 e menor que a string 2\n");
					  else
					  	printf("A string 1 nao e menor que a string 2\n");
					  getch();
					  break;
			case 'F': LerTexto("String 1", str1);
					  LerTexto("String 2", str2);
					  if(Iguais(str1, str2))
					  	printf("As strings sao iguais\n");
					  else
					  	printf("As strings sao diferentes\n");
					  getch();
					  break;
			case 'G': LerTexto("Frase", str1);
					  LerTexto("Palavra", str2);
					  printf("Posicao: ");
					  scanf("%d", &pos);
					  InserirSub(str1, str2, pos);
					  printf("Resultado: %s\n", str1);
					  getch();
					  break;
			case 'H': LerTexto("Texto", str1);
					  printf("Vogais: %d\n", ContarVogais(str1));
					  getch();
					  break;
			case 'I': LerTexto("Texto", str1);
					  printf("Palavras: %d\n", ContarPalavras(str1));
					  getch();
					  break;
			case 'J': LerTexto("Texto", str1);
					  TirarEspacos(str1);
					  printf("Resultado: %s\n", str1);
					  getch();
					  break;
			case 'K': printf("Numero real: ");
					  scanf("%f", &valor);
					  RealParaString(valor, str1);
					  printf("Resultado: %s\n", str1);
					  getch();
					  break;
			case 'L': LerTexto("Entrada", str1);
					  Inverter(str1);
					  printf("Saida: %s\n", str1);
					  getch();
					  break;
			case 'M': LerTexto("Frase", str1);
					  LerTexto("Palavra", str2);
					  if(ProcurarPalavra(str1, str2)>0)
					  	printf("A palavra aparece %d vez(es)\n", ProcurarPalavra(str1, str2));
					  else
					  	printf("Palavra nao encontrada!\n");
					  getch();
					  break;
			case 'N': LerTexto("Data (dd/mm/aaaa)", str1);
					  DataExtenso(str1);
					  getch();
					  break;
			case 'O': LerTexto("Frase 1", str1);
					  LerTexto("Frase 2", str2);
					  Interseccao(str1, str2, str3);
					  printf("Interseccao: %s\n", str3);
					  getch();
					  break;
			case 'P': CadNomes(nomes, tl);
					  printf("Primeira letra: ");
					  c = getche();
					  printf("\nUltima letra: ");
					  c2 = getche();
					  printf("\n");
					  ConsultarIntervalo(nomes, tl, c, c2);
					  getch();
					  break;
			case 'Q': LerTexto("Texto", str1);
					  LerTexto("Palavra a trocar", str2);
					  LerTexto("Palavra nova", nova);
					  TrocarPalavra(str1, str2, nova, str3);
					  printf("Resultado: %s\n", str3);
					  getch();
					  break;
		}
	}while(op != 27);
	return 0;
}
