#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define TF 20

// Gabriel Mendes Lopes
// Thiago Marques Cristino

struct TpElemento{
	int cor, x, y, pontos;
	char simbolo;
};

struct TpData{
	int d, m, a;
};

struct TpJog{
	char nome[30];
	TpData data;
	int pontuacao;
};

void moldura (int ci, int li, int cf, int lf, int frente, int fundo){
	int i;
	textcolor(frente);
	textbackground(fundo);
	gotoxy(ci,li); printf("%c",201);
	gotoxy(cf,li); printf("%c",187);
	gotoxy(ci,lf); printf("%c",200);
	gotoxy(cf,lf); printf("%c",188);
	for (i=ci+1;i<cf;i++){
		gotoxy(i,li);
		printf("%c",205);
		//Sleep(70);
		gotoxy(i,lf);
		printf("%c",205);
	}
	for (i=li+1;i<lf;i++){
		gotoxy(ci,i);
		printf("%c",186);
		//Sleep(70);
		gotoxy(cf,i);
		printf("%c",186);
	}
	printf("\n");
}

void TelaInicial(){
	clrscr();
	moldura(10,5,106,25,14,0);
	moldura(12,6,104,8,12,0);
	gotoxy(55,7);
	printf("**JOGO**");
	moldura(12,9,42,24,13,0);
	gotoxy(24,10);
	printf("**MENU**");
	moldura(43,9,104,24,10,0);
}

void cadjog(TpJog tabJog[TF], int &tl){
	char auxnome[30];
	TelaInicial();
	gotoxy(60,10);
	printf("** Cadastro de Jogadores **\n");
	gotoxy(45,11);
	printf("Nome: "); fflush(stdin);
	gets(auxnome);
	while(tl<TF && strcmp(auxnome, "\0") != 0){
		strcpy(tabJog[tl].nome, auxnome);
		tabJog[tl].pontuacao = 0;
		gotoxy(45,12);
		printf("Data (dd mm aaaa): ");
		scanf("%d %d %d", &tabJog[tl].data.d, &tabJog[tl].data.m, &tabJog[tl].data.a);
		tl++;
		gotoxy(45,13);
		printf("Jogador Cadastrado!");
		getch();
		TelaInicial();
		gotoxy(45,11);
		printf("Nome: "); fflush(stdin);
		gets(auxnome);
	}
}

void RelJog(TpJog jog[TF], int qtde){
	int a, x=45, y=11;
	TelaInicial();
	gotoxy(60,10);
	printf("** RELATORIO JOGADORES **\n");
	gotoxy(45,11);
	if(qtde == 0)
		printf("Nao ha jogadores!!");
	else{
		for(a=0; a<qtde; a++){
			gotoxy(x,y);
			printf("Nome: %s | Pontuacao: %d | Data: %d/%d/%d", jog[a].nome, jog[a].pontuacao, jog[a].data.d, jog[a].data.m, jog[a].data.a);
			y++;
		}
	}
	getch();
}

void gerarelementos(TpElemento tabelem[TF]){
	int i;
	for(i = 0; i < TF; i++){

		tabelem[i].cor = rand()%14+2;
		tabelem[i].simbolo = rand()%4+3;
		tabelem[i].x = rand()%60+44;
		tabelem[i].y = rand()%13+10;
		tabelem[i].pontos = (rand()%3+1) * 10;
	}
}

int BuscaNomeJog(TpJog tabJog [TF], int tl, char nome[30]){
	int i=0;
	while(i<tl && stricmp(tabJog[i].nome,nome)!=0){
		i++;
	}
	if(i<tl){
		return i;
	}
	else{
		return -1;
	}
}

void Alterar(TpJog tabJog[TF], int &tl){
	char auxNome[30];
	int pos;
	TelaInicial();
	gotoxy(60,10);
	printf("**Alteracao de Jogadores**\n");
	gotoxy(45,11);
	printf("Nome a Alterar:");
	fflush(stdin);
	gets(auxNome);
	if(tl>0 && strcmp(auxNome,"\0")!=0){
		pos=BuscaNomeJog(tabJog, tl, auxNome);
		if(pos==-1){
			gotoxy(45,13);
			printf("Nome nao Cadastrado!");
		}
		else{
			gotoxy(45,12);
			printf("Data atual: %d/%d/%d", tabJog[pos].data.d, tabJog[pos].data.m, tabJog[pos].data.a);
			gotoxy(45,13);
			printf("Nome novo: ");
			fflush(stdin);
			gets(auxNome);
			if(strcmp(auxNome,"\0")==0 || (BuscaNomeJog(tabJog, tl, auxNome)!=-1 && BuscaNomeJog(tabJog, tl, auxNome)!=pos)){
				gotoxy(45,15);
				printf("Nome vazio ou ja cadastrado!");
			}
			else{
				strcpy(tabJog[pos].nome, auxNome);
				gotoxy(45,14);
				printf("Data nova (dd mm aaaa): ");
				scanf("%d %d %d", &tabJog[pos].data.d, &tabJog[pos].data.m, &tabJog[pos].data.a);
				gotoxy(45,15);
				printf("Jogador alterado!");
			}
		}
	}
	else
	if(tl==0){
		gotoxy(45,12);
		printf("Nao ha jogadores cadastrados para alterar!");
	}
	getch();
}

void Consultar(TpJog tabJog[TF], int &tl){
	char auxNome[30];
	int pos;
	TelaInicial();
	gotoxy(60,10);
	printf("**Consultar Jogadores**\n");
	gotoxy(45,11);
	printf("Nome a Consultar:");
	fflush(stdin);
	gets(auxNome);
	if(tl>0&& strcmp(auxNome,"\0")!=0){
		pos=BuscaNomeJog(tabJog, tl,auxNome);
		if(pos==-1){
			gotoxy(45,13);
			printf("Nome nao Cadastrado!\n");
		}
		else{
			gotoxy(45,12);
			printf("**Dados do Jogador**\n");
			gotoxy(45,13);
			printf("Nome: %s", tabJog[pos].nome);
			gotoxy(45,14);
			printf("Data: %d/%d/%d", tabJog[pos].data.d, tabJog[pos].data.m, tabJog[pos].data.a);
			gotoxy(45,15);
			printf("Pontos: %d", tabJog[pos].pontuacao);
		}
	}
	else
	if(tl==0){
		gotoxy(45,12);
		printf("Nao ha jogadores cadastrados para consultar!");
	}
	getch();
}

void Exclusao(TpJog tabJog[TF], int &tl){
	char auxNome[30];
	int i, pos;
	char a;
	TelaInicial();
	gotoxy(60,10);
	printf("**Exclusao de Jogadores**\n");
	gotoxy(45,11);
	printf("Nome a Excluir:");
	fflush(stdin);
	gets(auxNome);
	if(tl>0&& strcmp(auxNome,"\0")!=0){
		pos=BuscaNomeJog(tabJog, tl,auxNome);
		if(pos==-1)
			printf("\nNome nao Cadastrado!\n");
		else{
			gotoxy(45,12);
			printf("**Dados do Jogador**\n");
			gotoxy(45,13);
			printf("Nome: %s\n", tabJog[pos].nome);
			gotoxy(45,14);
			printf("Data: %d/%d/%d\n", tabJog[pos].data.d, tabJog[pos].data.m, tabJog[pos].data.a);
			gotoxy(45,15);
			printf("Confirma Exclusao (S/N)?");
			a=toupper(getche());
			if(a=='S'){
				for(i = pos; i<tl-1 ; i++){
					tabJog[i] = tabJog[i+1];
				}

				tl--;
				gotoxy(45,16);
				printf("Jogador excluido com sucesso!");
			}
			else{
				if(a=='N'){
					gotoxy(45,16);
					printf("Exclusao Cancelada!");
				}
				else{
					gotoxy(45,16);
					printf("Opcao Invalida!");
				}
			}
		}
	}
	else
	if(tl==0){
		gotoxy(45,12);
		printf("Nao ha jogadores cadastrados para excluir!");
	}
		getch();
}

void mostrarElementos(TpElemento tabelem[TF]){
	int i;
	for(i = 0; i < TF; i++){
		gotoxy(tabelem[i].x, tabelem[i].y);
		textcolor(tabelem[i].cor);
		printf("%c", tabelem[i].simbolo);
	}
	textcolor(7);
}

int VerElementos (int tiro,int col, TpElemento tabElemento[TF]){
	int i,p;
	for(i=0; i<TF;i++){
		if(tiro==tabElemento[i].y && col==tabElemento[i].x){
			p=tabElemento[i].pontos;
			tabElemento[i].x = -1;
			tabElemento[i].y = -1;
			i=TF;
		}
	}

	if (i == TF)
		return -1;
	else
		return p;

}

void jogar(TpJog jog[TF], int tl){
	char simbjog = 1, tecla, tiro, auxNome[30];
	int col = 73, ver, pos;
	TpElemento tabelem[TF];
	TelaInicial();
	gotoxy(45,11);
	printf("Nome do Jogador:");
	fflush(stdin);
	gets(auxNome);
	if(tl>0&& strcmp(auxNome,"\0")!=0){
		pos=BuscaNomeJog(jog, tl,auxNome);
		if(pos==-1){
			gotoxy(45,13);
			printf("Esse Jogador nao foi Cadastrado!\n");
			getch();
		}
		else{
		clrscr();
		TelaInicial();
		gerarelementos(tabelem);
		mostrarElementos(tabelem);
			do{
				gotoxy(col, 23); printf("%c", simbjog);
				textcolor(WHITE);
				tecla = getch();
				gotoxy(col, 23); printf(" ");
				switch(toupper(tecla)){
					case 'A': if (col>44){
									col--;
								}
							  break;

					case 'D': if (col<103) col++;
							  break;

					case ' ': gotoxy(col, 23); printf("%c", simbjog);
							  ver=-1;
							  for(tiro = 22; tiro >= 10 && ver<0; tiro--){

									gotoxy(col, tiro);
									printf("*");
									Sleep(80);
									gotoxy(col, tiro);
									printf(" ");
									ver = VerElementos(tiro,col, tabelem);
									if (ver>-1)
										jog[pos].pontuacao = jog[pos].pontuacao + ver;

									gotoxy(14,12);
									printf("Pontos do Jogador: %d ",jog[pos].pontuacao);
							  }
							  break;
			 	}
			}while(tecla != 27);
		}
	}
	else
	if(tl==0){
		gotoxy(45,11);
		printf("Nao ha jogadores cadastrados para iniciar o jogo!");
		getch();
	}
}

void OrdenarJogador(TpJog tabJog[TF], int tl){
	int a,b;
	TpJog aux;
	for (a=0; a<tl-1; a++){
		for (b=a+1; b<tl; b++){
			if(stricmp(tabJog[a].nome,tabJog[b].nome)>0){
				//troca
				aux= tabJog[a];
				tabJog[a] = tabJog[b];
				tabJog[b] = aux;

			}
		}
	}
}

char Menu (){
	gotoxy(14,12);
	printf("[A] Cadastro de jogadores\n");
	gotoxy(14,13);
	printf("[B] Relatorio de jogadores\n");
	gotoxy(14,14);
	printf("[C] Consulta de jogadores\n");
	gotoxy(14,15);
	printf("[D] Exclusao de jogadores\n");
	gotoxy(14,16);
	printf("[E] Alteracao de jogadores\n");
	gotoxy(14,17);
	printf("[F] Jogar\n");
	gotoxy(14,18);
	printf("[ESC] Sair\n");
	gotoxy(14,19);
	printf("Opcao desejada:");
	return toupper(getch());
}

int main(void){
	TpJog jogador[TF];
	int tlj=0;
	char op;
	srand(time(0));
	TelaInicial();
	do{
		op=Menu();
		switch(toupper(op)){
			case 'A':cadjog(jogador, tlj);
					TelaInicial();
					break;
			case 'B':OrdenarJogador(jogador,tlj);
					RelJog(jogador, tlj);
					TelaInicial();
					break;
			case 'C':Consultar(jogador,tlj);
					TelaInicial();
					break;
			case 'D':Exclusao(jogador,tlj);
					TelaInicial();
					break;
			case 'E':Alterar(jogador,tlj);
					TelaInicial();
					break;
			case 'F':jogar(jogador, tlj);
					TelaInicial();
					break;

		}
	}while(op!=27);

	getch();
	return 0;
}
