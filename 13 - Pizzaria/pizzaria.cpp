#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <conio2.h>
#include <windows.h>

// Gabriel Mendes Lopes
// Thiago Marques Cristino

struct TpData{
	int d,m,a;
};

struct TpMotoqueiro{
	char cpf_Moto[15];
	int tel_Moto;
	TpData data;
	char nome_Moto[30], end_Moto[30], status;
};

struct TpClientes{
	int cep_Cli;
	int tel_Cli;
	int cont;
	char nome_Cli[30], end_Cli[30], cid_Cli[30], status;
};

struct TpPizzas{
	int cod_Pizza, cont;
	float valor;
	char desc_Pizza[30];
	char status;
};

struct TpPedido{
	int num_Pedido;
	int tel;
	int cod;
	int situacao;
	char cpf[15];
	char status;
	TpData data_Pedido;
};

char menuClientes(){
	gotoxy(14,12);
	printf("[A] Cadastro Clientes");
	gotoxy(14,13);
	printf("[B] Consultar Clientes");
	gotoxy(14,14);
	printf("[C] Excluir Logico Cliente");
	gotoxy(14,15);
	printf("[D] Relatorio Cliente");
	gotoxy(14,16);
	printf("[E] Alteracao Cliente");
	gotoxy(14,17);
	printf("[F] Estatisticas Cliente");
	gotoxy(14,18);
	return toupper(getch());
}

char menuPizzas(){
	gotoxy(14,12);
	printf("[A] Cadastro Pizzas");
	gotoxy(14,13);
	printf("[B] Consultar Pizzas");
	gotoxy(14,14);
	printf("[C] Excluir Logico Pizzas");
	gotoxy(14,15);
	printf("[D] Relatorio Pizzas");
	gotoxy(14,16);
	printf("[E] Alteracao Pizzas");
	gotoxy(14,17);
	return toupper(getch());
}

char menuMotoqueiros(){
	gotoxy(14,12);
	printf("***MENU***");
	gotoxy(14,13);
	printf("[A] Cadastro Motoqueiro");
	gotoxy(14,14);
	printf("[B] Consultar Motoqueiro");
	gotoxy(14,15);
	printf("[C] Excluir Logico Motoqueiro");
	gotoxy(14,16);
	printf("[D] Relatorio Motoqueiro");
	gotoxy(14,17);
	printf("[E] Alteracao Motoqueiro");
	gotoxy(14,18);

	return toupper(getch());
}

char menuPedidos(){
	gotoxy(14,12);
	printf("[A] Cadastro Pedido");
	gotoxy(14,13);
	printf("[B] Consultar Pedido");
	gotoxy(14,14);
	printf("[C] Excluir Logico Pedido");
	gotoxy(14,15);
	printf("[D] Relatorio Pedido");
	gotoxy(14,16);
	printf("[E] Alteracao Pedido");
	gotoxy(14,17);
	printf("[F] Pizzas em Andamento");
	gotoxy(14,18);
	printf("[G] Pizzas a caminho");
	gotoxy(14,19);

	return toupper(getch());
}

char menuPrincipal(){
	gotoxy(14,12);
	printf("[A]Menu Clientes\n");
	gotoxy(14,13);
	printf("[B]Menu Pizzas\n");
	gotoxy(14,14);
	printf("[C]Menu Motoqueiros\n");
	gotoxy(14,15);
	printf("[D]Menu Pedidos\n");
	gotoxy(14,16);
	return toupper(getch());
}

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
	moldura(10,5,106,29,14,0);
	moldura(12,6,104,8,12,0);
	gotoxy(55,7);
	printf("**PIZZARIA**");
	moldura(12,9,42,28,13,0);
	gotoxy(24,10);
	printf("**MENU**");
	moldura(43,9,104,28,10,0);
}

int ValidacaoCPF(char aux[15]){
	int dig;
	char digito1 = aux[12], digito2 = aux[13];

	if(strlen(aux) == 14 && aux[3] == '.' && aux[7] == '.' && aux[11] == '-'){

		dig = ((((aux[0] - '0') * 10) + ((aux[1] - '0') * 9) + ((aux[2] - '0') * 8) + ((aux[4] - '0') * 7) + ((aux[5] - '0') * 6) + ((aux[6] - '0') * 5) + ((aux[8] - '0') * 4) + ((aux[9] - '0') * 3) + ((aux[10] - '0') * 2)) % 11);

		if(dig == 0 || dig == 1){
			aux[12] = '0';
		}
		else{
		aux[12] = (11 - dig) + '0';
		}
		dig = ((((aux[0] - '0') * 11) + ((aux[1] - '0') * 10) + ((aux[2] - '0') * 9) + ((aux[4] - '0') * 8) + ((aux[5] - '0') * 7) + ((aux[6] - '0') * 6) + ((aux[8] - '0') * 5) + ((aux[9] - '0') * 4) + ((aux[10] - '0') * 3) + ((aux[12] - '0') * 2)) % 11);
		if(dig == 0 || dig == 1){
			aux[13] = '0';
		}
		else{
			aux[13] = (11 - dig) + '0';
		}
		if(digito1 == aux[12]){
			if(digito2 == aux[13]){
				return 1;
			}
			else{
				return -1;
			}
		}
		else{
			return -1;
		}
	}
	else{
		return -1;
	}
}

int BuscaExaustivaPedidos(FILE*ptrArq, int num){
	TpPedido reg;
	fseek(ptrArq, 0, 0);
	fread(&reg,sizeof(TpPedido), 1, ptrArq);
	while(!feof(ptrArq) && !(reg.num_Pedido == num && reg.status == 'A')){
		fread(&reg, sizeof(TpPedido), 1, ptrArq);
	}
	if (!feof(ptrArq)){
		return ftell(ptrArq)-sizeof(TpPedido);
	}
	else{
		return -1;
	}
}

int BuscaExaustivaMotoqueiro(FILE*ptrArq, char cpf[15]){
	TpMotoqueiro reg;
	fseek(ptrArq, 0, 0);
	fread(&reg,sizeof(TpMotoqueiro), 1, ptrArq);
	while(!feof(ptrArq) && !(strcmp(reg.cpf_Moto, cpf) == 0 && reg.status == 'A')){
		fread(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
	}
	if (!feof(ptrArq)){
		return ftell(ptrArq)-sizeof(TpMotoqueiro);
	}
	else{
		return -1;
	}
}

int BuscaExaustivaClientes(FILE*ptrArq, int tel){
	TpClientes reg;
	fseek(ptrArq, 0, 0);
	fread(&reg,sizeof(TpClientes), 1, ptrArq);
	while(!feof(ptrArq) && !(reg.tel_Cli == tel && reg.status == 'A')){
		fread(&reg, sizeof(TpClientes), 1, ptrArq);
	}
	if (!feof(ptrArq)){
		return ftell(ptrArq)-sizeof(TpClientes);
	}
	else{
		return -1;
	}
}

int BuscaExaustivaPizzas(FILE*ptrArq, int cod){
	TpPizzas reg;
	fseek(ptrArq, 0, 0);
	fread(&reg,sizeof(TpPizzas), 1, ptrArq);
	while(!feof(ptrArq) && (reg.cod_Pizza != cod || reg.status != 'A')){
		fread(&reg, sizeof(TpPizzas), 1, ptrArq);
	}
	if (!feof(ptrArq)){
		return ftell(ptrArq)-sizeof(TpPizzas);
	}
	else{
		return -1;
	}
}

int BuscaIndexadaPedido(FILE*ptrArq, int aux){
	TpPedido reg;
	fseek(ptrArq, 0, 0);
	fread(&reg,sizeof(TpPedido), 1, ptrArq);
	while(!feof(ptrArq) && (reg.num_Pedido < aux || reg.status != 'A')){
		fread(&reg, sizeof(TpPedido), 1, ptrArq);
	}
	if (!feof(ptrArq) && reg.status == 'A' && aux == reg.num_Pedido){
		return ftell(ptrArq)-sizeof(TpPedido);
	}
	else{
		return -1;
	}
}

int BuscaIndexadaMoto(FILE*ptrArq, char aux[15]){
	TpMotoqueiro reg;
	fseek(ptrArq, 0, 0);
	fread(&reg,sizeof(TpMotoqueiro), 1, ptrArq);
	while(!feof(ptrArq) && (strcmp(reg.cpf_Moto, aux) < 0 || reg.status != 'A')){
		fread(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
	}
	if (!feof(ptrArq) && reg.status == 'A' && strcmp(reg.cpf_Moto, aux) == 0){
		return ftell(ptrArq)-sizeof(TpMotoqueiro);
	}
	else{
		return -1;
	}
}

int BuscaIndexadaCliente(FILE*ptrArq, int aux){
	TpClientes reg;
	fseek(ptrArq, 0, 0);
	fread(&reg,sizeof(TpClientes), 1, ptrArq);
	while(!feof(ptrArq) && (reg.tel_Cli < aux || reg.status != 'A')){
		fread(&reg, sizeof(TpClientes), 1, ptrArq);
	}
	if (!feof(ptrArq) && reg.status == 'A' && aux == reg.tel_Cli){
		return ftell(ptrArq)-sizeof(TpClientes);
	}
	else{
		return -1;
	}
}

int BuscaIndexadaPizza (FILE * ptrArq, int aux){
	TpPizzas reg;
	fseek(ptrArq, 0, 0);
	fread(&reg,sizeof(TpPizzas), 1, ptrArq);
	while(!feof(ptrArq) && (reg.cod_Pizza < aux || reg.status != 'A')){
		fread(&reg, sizeof(TpPizzas), 1, ptrArq);
	}
	if (!feof(ptrArq) && reg.status == 'A' && aux == reg.cod_Pizza){
		return ftell(ptrArq)-sizeof(TpPizzas);
	}
	else{
		return -1;
	}
}

int BuscaBinariaMoto(FILE *ptrArq, char aux[15]){
	int fim, inicio=0, meio;
	TpMotoqueiro reg;

	fseek(ptrArq, 0, 2);
	fim = ftell(ptrArq)/sizeof(TpMotoqueiro) - 1; // FIM = ULTIMA POSICAO

	while(inicio <= fim){
		meio = (inicio+fim)/2;
		fseek(ptrArq, meio*sizeof(TpMotoqueiro), 0);
		fread(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
		if(strcmp(reg.cpf_Moto, aux) == 0){
			if(reg.status == 'A'){
				return meio*sizeof(TpMotoqueiro);
			}
			else{
				return BuscaExaustivaMotoqueiro(ptrArq, aux); // pode ter um ativo com a mesma chave de um excluido
			}
		}
		if(strcmp(reg.cpf_Moto, aux) < 0){
			inicio = meio+1;
		}
		else{
			fim = meio-1;
		}
	}
	return -1;
}

int BuscaBinariaCliente(FILE *ptrArq, int aux){
	int fim, inicio=0, meio;
	TpClientes reg;

	fseek(ptrArq, 0, 2);
	fim = ftell(ptrArq)/sizeof(TpClientes) - 1; // FIM = ULTIMA POSICAO

	while(inicio <= fim){
		meio = (inicio+fim)/2;
		fseek(ptrArq, meio*sizeof(TpClientes), 0);
		fread(&reg, sizeof(TpClientes), 1, ptrArq);
		if(reg.tel_Cli == aux){
			if(reg.status == 'A'){
				return meio*sizeof(TpClientes);
			}
			else{
				return BuscaExaustivaClientes(ptrArq, aux); // pode ter um ativo com a mesma chave de um excluido
			}
		}
		if(reg.tel_Cli < aux){
			inicio = meio+1;
		}
		else{
			fim = meio-1;
		}
	}
	return -1;
}

int BuscaBinariaPedido(FILE *ptrArq, int aux){
	int fim, inicio=0, meio;
	TpPedido reg;

	fseek(ptrArq, 0, 2);
	fim = ftell(ptrArq)/sizeof(TpPedido) - 1; // FIM = ULTIMA POSICAO

	while(inicio <= fim){
		meio = (inicio+fim)/2;
		fseek(ptrArq, meio*sizeof(TpPedido), 0);
		fread(&reg, sizeof(TpPedido), 1, ptrArq);
		if(reg.num_Pedido == aux){
			if(reg.status == 'A'){
				return meio*sizeof(TpPedido);
			}
			else{
				return BuscaExaustivaPedidos(ptrArq, aux); // pode ter um ativo com a mesma chave de um excluido
			}
		}
		if(reg.num_Pedido < aux){
			inicio = meio+1;
		}
		else{
			fim = meio-1;
		}
	}
	return -1;
}

int BuscaBinariaPizza(FILE *ptrArq, int aux){
	int fim, inicio=0, meio;
	TpPizzas reg;

	fseek(ptrArq, 0, 2);
	fim = ftell(ptrArq)/sizeof(TpPizzas) - 1; // FIM = ULTIMA POSICAO

	while(inicio <= fim){
		meio = (inicio+fim)/2;
		fseek(ptrArq, meio*sizeof(TpPizzas), 0);
		fread(&reg, sizeof(TpPizzas), 1, ptrArq);
		if(reg.cod_Pizza == aux){
			if(reg.status == 'A'){
				return meio*sizeof(TpPizzas);
			}
			else{
				return BuscaExaustivaPizzas(ptrArq, aux); // pode ter um ativo com a mesma chave de um excluido
			}
		}
		if(reg.cod_Pizza < aux){
			inicio = meio+1;
		}
		else{
			fim = meio-1;
		}
	}
	return -1;
}

int BuscaSentinelaPedido (FILE *ptrArq, int aux){
	int pos, qtde;
	TpPedido reg;
	reg.num_Pedido = aux;
	reg.status= 'A';
	fseek(ptrArq,0,2);
	qtde = ftell(ptrArq)/sizeof(TpPedido);
	fwrite(&reg, sizeof(TpPedido), 1, ptrArq);
	fseek(ptrArq,0,0);
	do{
		fread(&reg, sizeof(TpPedido), 1, ptrArq);
	}while(reg.num_Pedido != aux || reg.status != 'A');

	pos = ftell(ptrArq) - sizeof(TpPedido);
	fseek(ptrArq, qtde*sizeof(TpPedido), 0);
	reg.status='I'; // tira a sentinela
	fwrite(&reg, sizeof(TpPedido), 1, ptrArq);
	if(pos < qtde*sizeof(TpPedido)){
		return pos;
	}
	else{
		return -1;
	}
}

int BuscaSentinelaMotoqueiro (FILE *ptrArq, char aux[15]){
	int pos, qtde;
	TpMotoqueiro reg;
	strcpy(reg.cpf_Moto, aux);
	reg.status= 'A';
	fseek(ptrArq,0,2);
	qtde = ftell(ptrArq)/sizeof(TpMotoqueiro);
	fwrite(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
	fseek(ptrArq,0,0);
	do{
		fread(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
	}while(strcmp(reg.cpf_Moto, aux)!=0 || reg.status != 'A');

	pos = ftell(ptrArq) - sizeof(TpMotoqueiro);
	fseek(ptrArq, qtde*sizeof(TpMotoqueiro), 0);
	reg.status='I'; // tira a sentinela
	fwrite(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
	if(pos < qtde*sizeof(TpMotoqueiro)){
		return pos;
	}
	else{
		return -1;
	}
}

int BuscaSentinelaCliente (FILE *ptrArq, int aux){
	int pos, qtde;
	TpClientes reg;
	reg.tel_Cli = aux;
	reg.status= 'A';
	fseek(ptrArq,0,2);
	qtde = ftell(ptrArq)/sizeof(TpClientes);
	fwrite(&reg, sizeof(TpClientes), 1, ptrArq);
	fseek(ptrArq,0,0);
	do{
		fread(&reg, sizeof(TpClientes), 1, ptrArq);
	}while(reg.tel_Cli != aux || reg.status != 'A');

	pos = ftell(ptrArq) - sizeof(TpClientes);
	fseek(ptrArq, qtde*sizeof(TpClientes), 0);
	reg.status='I'; // tira a sentinela
	fwrite(&reg, sizeof(TpClientes), 1, ptrArq);
	if(pos < qtde*sizeof(TpClientes)){
		return pos;
	}
	else{
		return -1;
	}
}

int BuscaSentinelaPizza (FILE *ptrArq, int aux){
	int pos, qtde;
	TpPizzas reg;
	reg.cod_Pizza = aux;
	reg.status= 'A';
	fseek(ptrArq,0,2);
	qtde = ftell(ptrArq)/sizeof(TpPizzas);
	fwrite(&reg, sizeof(TpPizzas), 1, ptrArq);
	fseek(ptrArq,0,0);
	do{
		fread(&reg, sizeof(TpPizzas), 1, ptrArq);
	}while(reg.cod_Pizza != aux || reg.status != 'A');

	pos = ftell(ptrArq) - sizeof(TpPizzas);
	fseek(ptrArq, qtde*sizeof(TpPizzas), 0);
	reg.status='I'; // tira a sentinela
	fwrite(&reg, sizeof(TpPizzas), 1, ptrArq);
	if(pos < qtde*sizeof(TpPizzas)){
		return pos;
	}
	else{
		return -1;
	}
}

void OrdenarPedidoInsercao(FILE *ptrArq, char nomeArq[50]){
	int a;
	TpPedido regA, regB;
	fseek(ptrArq, 0, 2);
	a = ftell(ptrArq)/sizeof(TpPedido) - 1; // o ultimo e o que acabou de entrar
	if(a > 0){
		fseek(ptrArq,a*sizeof(TpPedido),0);
		fread(&regA, sizeof(TpPedido), 1, ptrArq);
		fseek(ptrArq,(a-1)*sizeof(TpPedido),0);
		fread(&regB,sizeof(TpPedido),1,ptrArq);
		while(a > 0 && regA.num_Pedido < regB.num_Pedido){
			fseek(ptrArq,a*sizeof(TpPedido),0);
			fwrite(&regB,sizeof(TpPedido),1,ptrArq);
			a--;
			if(a > 0){
				fseek(ptrArq,(a-1)*sizeof(TpPedido),0);
				fread(&regB,sizeof(TpPedido),1,ptrArq);
			}
		}
		fseek(ptrArq,a*sizeof(TpPedido),0);
		fwrite(&regA, sizeof(TpPedido), 1, ptrArq);
	}
}

void OrdenarPizzaInsercao(FILE *ptrArq, char nomeArq[50]){
	int a;
	TpPizzas regA, regB;
	fseek(ptrArq, 0, 2);
	a = ftell(ptrArq)/sizeof(TpPizzas) - 1; // o ultimo e o que acabou de entrar
	if(a > 0){
		fseek(ptrArq,a*sizeof(TpPizzas),0);
		fread(&regA, sizeof(TpPizzas), 1, ptrArq);
		fseek(ptrArq,(a-1)*sizeof(TpPizzas),0);
		fread(&regB,sizeof(TpPizzas),1,ptrArq);
		while(a > 0 && regA.cod_Pizza < regB.cod_Pizza){
			fseek(ptrArq,a*sizeof(TpPizzas),0);
			fwrite(&regB,sizeof(TpPizzas),1,ptrArq);
			a--;
			if(a > 0){
				fseek(ptrArq,(a-1)*sizeof(TpPizzas),0);
				fread(&regB,sizeof(TpPizzas),1,ptrArq);
			}
		}
		fseek(ptrArq,a*sizeof(TpPizzas),0);
		fwrite(&regA, sizeof(TpPizzas), 1, ptrArq);
	}
}

void OrdenarPedido(FILE * ptrArq , char nomeArq[50]){
	int a,b, qtde;
	TpPedido regA,regB;
	if(ptrArq == NULL){
		printf("Erro no Arquivo!");
	}
	else{
		fseek(ptrArq,0,2);
		qtde=ftell(ptrArq)/sizeof(TpPedido);
		for(a=0;a<qtde-1;a++){
			for(b=a+1;b<qtde;b++){
				fseek(ptrArq,a*sizeof(TpPedido),0);
				fread(&regA, sizeof(TpPedido), 1, ptrArq);
				fseek(ptrArq,b*sizeof(TpPedido),0);
				fread(&regB,sizeof(TpPedido),1,ptrArq);
				if(regA.num_Pedido > regB.num_Pedido){
					fseek(ptrArq,b*sizeof(TpPedido),0);
					fwrite(&regA,sizeof(TpPedido),1,ptrArq);
					fseek(ptrArq,a*sizeof(TpPedido),0);
					fwrite(&regB, sizeof(TpPedido), 1, ptrArq);
				}
			}
		}
	}
}

void OrdenarMoto(FILE * ptrArq , char nomeArq[50]){
	int a,b, qtde;
	TpMotoqueiro regA,regB;
	if(ptrArq == NULL){
		printf("Erro no Arquivo!");
	}
	else{
		fseek(ptrArq,0,2);
		qtde=ftell(ptrArq)/sizeof(TpMotoqueiro);
		for(a=0;a<qtde-1;a++){
			for(b=a+1;b<qtde;b++){
				fseek(ptrArq,a*sizeof(TpMotoqueiro),0);
				fread(&regA, sizeof(TpMotoqueiro), 1, ptrArq);
				fseek(ptrArq,b*sizeof(TpMotoqueiro),0);
				fread(&regB,sizeof(TpMotoqueiro),1,ptrArq);
				if(strcmp(regA.cpf_Moto, regB.cpf_Moto) > 0){
					fseek(ptrArq,b*sizeof(TpMotoqueiro),0);
					fwrite(&regA,sizeof(TpMotoqueiro),1,ptrArq);
					fseek(ptrArq,a*sizeof(TpMotoqueiro),0);
					fwrite(&regB, sizeof(TpMotoqueiro), 1, ptrArq);
				}
			}
		}
	}
}

void OrdenarCliente(FILE * ptrArq , char nomeArq[50]){
	int a,b, qtde;
	TpClientes regA,regB;
	if(ptrArq == NULL){
		printf("Erro no Arquivo!");
	}
	else{
		fseek(ptrArq,0,2);
		qtde=ftell(ptrArq)/sizeof(TpClientes);
		for(a=0;a<qtde-1;a++){
			for(b=a+1;b<qtde;b++){
				fseek(ptrArq,a*sizeof(TpClientes),0);
				fread(&regA, sizeof(TpClientes), 1, ptrArq);
				fseek(ptrArq,b*sizeof(TpClientes),0);
				fread(&regB,sizeof(TpClientes),1,ptrArq);
				if(regA.tel_Cli > regB.tel_Cli){
					fseek(ptrArq,b*sizeof(TpClientes),0);
					fwrite(&regA,sizeof(TpClientes),1,ptrArq);
					fseek(ptrArq,a*sizeof(TpClientes),0);
					fwrite(&regB, sizeof(TpClientes), 1, ptrArq);
				}
			}
		}
	}
}

void OrdenarPizza(FILE * ptrArq , char nomeArq[50]){
	int a,b, qtde;
	TpPizzas regA,regB;
	if(ptrArq == NULL){
		printf("Erro no Arquivo!");
	}
	else{
		fseek(ptrArq,0,2);
		qtde=ftell(ptrArq)/sizeof(TpPizzas);
		for(a=0;a<qtde-1;a++){
			for(b=a+1;b<qtde;b++){
				fseek(ptrArq,a*sizeof(TpPizzas),0);
				fread(&regA, sizeof(TpPizzas), 1, ptrArq);
				fseek(ptrArq,b*sizeof(TpPizzas),0);
				fread(&regB,sizeof(TpPizzas),1,ptrArq);
				if(regA.cod_Pizza > regB.cod_Pizza){
					fseek(ptrArq,b*sizeof(TpPizzas),0);
					fwrite(&regA,sizeof(TpPizzas),1,ptrArq);
					fseek(ptrArq,a*sizeof(TpPizzas),0);
					fwrite(&regB, sizeof(TpPizzas), 1, ptrArq);
				}
			}
		}
	}
}

void CadPedido(char nomeArq[50]){
	int pos, val;
	TpPedido reg;
	TpClientes aux;
	TpPizzas auxPizza;
	FILE * ptrArq = fopen (nomeArq, "rb+");
	FILE * ptrCliente = fopen("Clientes.dat", "rb+");
	FILE * ptrPizzas = fopen("Pizzas.dat", "rb+");
	FILE * ptrMoto = fopen("Motoqueiro.dat", "rb");
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("CADASTRO DE PEDIDOS");
	gotoxy(45,10);
	printf("NUMERO DO PEDIDO:\n");
	gotoxy(45,11);
	fflush(stdin);
	scanf("%d", &reg.num_Pedido);
	while (reg.num_Pedido != 0){

		pos=BuscaExaustivaPedidos(ptrArq, reg.num_Pedido);
		if (pos > -1){
			gotoxy(45,12);
			printf("Pedido ja cadastrado!");
			getch();
		}
		else{
			gotoxy(45,12);
			printf("Numero do Cliente:");
			gotoxy(45,13);
			fflush(stdin);
			scanf("%d", &reg.tel);
			val = BuscaExaustivaClientes(ptrCliente, reg.tel);
			if(val>-1){
			 	gotoxy(45,14);
				printf("Codigo da Pizza:");
				gotoxy(45,15);
				fflush(stdin);
				scanf("%d", &reg.cod);
				val = BuscaExaustivaPizzas(ptrPizzas, reg.cod);
				if(val > -1){
					gotoxy(45,16);
					printf("CPF do Motoqueiro:");
					gotoxy(45,17);
					fflush(stdin);
					gets(reg.cpf);
					val = BuscaExaustivaMotoqueiro(ptrMoto, reg.cpf);
					if(val > -1){
						gotoxy(45,18);
						printf("Situacao do pedido:1- Em preparo/2- A caminho/3- Entregue");
						gotoxy(45,19);
						fflush(stdin);
						scanf("%d", &reg.situacao);
						gotoxy(45,20);
						printf("Data do pedido (dd mm aaaa):");
						gotoxy(45,21);
						fflush(stdin);
						scanf("%d%d%d", &reg.data_Pedido.d, &reg.data_Pedido.m, &reg.data_Pedido.a);
						reg.status = 'A';
						fseek(ptrArq, 0, 2);
						fwrite(&reg, sizeof(TpPedido), 1, ptrArq);
						gotoxy(45,22);
						OrdenarPedidoInsercao(ptrArq, nomeArq);
						fseek(ptrArq,0,2);
						printf("Pedido cadastrado!");
						// conta mais um pedido para o cliente e para a pizza
						pos = BuscaExaustivaClientes(ptrCliente, reg.tel);
						fseek(ptrCliente, pos, 0);
						fread(&aux, sizeof(TpClientes), 1, ptrCliente);
						aux.cont = aux.cont + 1;
						fseek(ptrCliente, pos, 0);
						fwrite(&aux, sizeof(TpClientes), 1, ptrCliente);
						pos = BuscaExaustivaPizzas(ptrPizzas, reg.cod);
						fseek(ptrPizzas, pos, 0);
						fread(&auxPizza, sizeof(TpPizzas), 1, ptrPizzas);
						auxPizza.cont = auxPizza.cont + 1;
						fseek(ptrPizzas, pos, 0);
						fwrite(&auxPizza, sizeof(TpPizzas), 1, ptrPizzas);
						getch();
					}
					else{
						gotoxy(45,18);
						printf("CPF do motoqueiro nao cadastrado");
						getch();
					}
				}
				else{
					gotoxy(45,16);
					printf("Codigo da pizza nao cadastrado");
					getch();
				}
			}
			else{
				gotoxy(45,14);
				printf("Telefone do cliente nao cadastrado");
				getch();
			}
		}
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("CADASTRO DE PEDIDOS");
		gotoxy(45,10);
		printf("NUMERO DO PEDIDO:");
		gotoxy(45,11);
		fflush(stdin);
		scanf("%d", &reg.num_Pedido);
	}
	fclose(ptrArq);
	fclose(ptrCliente);
	fclose(ptrPizzas);
	fclose(ptrMoto);
}

void AlterarNomeCliente(FILE *ptrArq, char nomeArq[50], int pos, TpClientes reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Clientes");
	gotoxy(45,10);
	printf("Digite o nome NOVO do cliente\n");
	fflush(stdin);
	gotoxy(45,11);
	gets(reg.nome_Cli);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpClientes), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlterarNumeroCliente(FILE *ptrArq, char nomeArq[50], int pos, TpClientes reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Clientes");
	gotoxy(45,10);
	printf("Digite o numero NOVO do cliente");
	gotoxy(45,11);
	fflush(stdin);
	scanf("%d", &reg.tel_Cli);
	if(BuscaExaustivaClientes(ptrArq, reg.tel_Cli) != -1){
		gotoxy(45,13);
		printf("Esse telefone ja esta cadastrado!");
	}
	else{
		fseek(ptrArq, pos, 0);
		fwrite(&reg, sizeof(TpClientes), 1, ptrArq);
		gotoxy(45,13);
		printf("Arquivo alterado com sucesso");
	}
	getch();
}

void AlterarCEPCliente(FILE *ptrArq, char nomeArq[50], int pos, TpClientes reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Clientes");
	gotoxy(45,10);
	printf("Digite o CEP NOVO do cliente");
	fflush(stdin);
	gotoxy(45,11);
	scanf("%d", &reg.cep_Cli);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpClientes), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlterarEnderecoCliente(FILE *ptrArq, char nomeArq[50], int pos, TpClientes reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Clientes");
	gotoxy(45,10);
	printf("Digite o endereco NOVO do cliente");
	gotoxy(45,11);
	fflush(stdin);
	gets(reg.end_Cli);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpClientes), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlterarCidadeCliente(FILE *ptrArq, char nomeArq[50], int pos, TpClientes reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Clientes");
	gotoxy(45,10);
	printf("Digite a cidade NOVA do cliente");
	gotoxy(45,11);
	fflush(stdin);
	gets(reg.cid_Cli);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpClientes), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlteracaoClientes(char nomeArq[50]){
	FILE *ptrArq = fopen(nomeArq, "rb+");
	TpClientes reg;
	int pos;
	char op;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Clientes");

	do{
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("Alteracao Clientes");
		gotoxy(45,10);
		printf("Digite o numero do cliente a ser alterado (0 para sair)");
		gotoxy(45,11);
		scanf("%d", &reg.tel_Cli);
		pos = BuscaIndexadaCliente(ptrArq, reg.tel_Cli);
		if (pos == -1){
			if(reg.tel_Cli != 0){
				gotoxy(45,12);
				printf("Cliente nao existente, tente cadastrar");
				getch();
			}
		}
		else{
			fseek(ptrArq, pos, 0);
			fread(&reg, sizeof(TpClientes), 1, ptrArq);
			gotoxy(45,12);
			printf("Informacoes do Cliente");
			fseek(ptrArq, pos, 0);
			fread(&reg, sizeof(TpClientes),1,ptrArq);
			gotoxy(45,14);
			printf("Telefone:%d", reg.tel_Cli);
			gotoxy(45,15);
			printf("Endereco:%s", reg.end_Cli);
			gotoxy(45,16);
			printf("Nome:%s", reg.nome_Cli);
			gotoxy(45,17);
			printf("CEP:%d", reg.cep_Cli);
			gotoxy(45,18);
			printf("Cidade:%s", reg.cid_Cli);
			getch();
			gotoxy(45,20);
			printf("Digite a Operacao que deseja alterar:");
			gotoxy(45,21);
			printf("[A]Nome");
			gotoxy(45,22);
			printf("[B]Telefone");
			gotoxy(45,23);
			printf("[C]CEP");
			gotoxy(45,24);
			printf("[D]Endereco");
			gotoxy(45,25);
			printf("[E]Cidade");
			gotoxy(45,26);
			fflush(stdin);
			op = toupper(getch());
			switch(op){
				case 'A':
					AlterarNomeCliente(ptrArq, nomeArq, pos, reg);
					break;
				case 'B':
					AlterarNumeroCliente(ptrArq, nomeArq, pos, reg);
					OrdenarCliente(ptrArq, nomeArq);
					break;
				case 'C':
					AlterarCEPCliente(ptrArq, nomeArq, pos, reg);
					break;
				case 'D':
					AlterarEnderecoCliente(ptrArq, nomeArq, pos, reg);
					break;
				case 'E':
					AlterarCidadeCliente(ptrArq, nomeArq, pos, reg);
					break;
			}
		}
	}while(reg.tel_Cli != 0);
	fclose(ptrArq);
}

void AlterarCodigoPizzas(FILE *ptrArq, char nomeArq[50], int pos, TpPizzas reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Pizza");
	gotoxy(45,10);
	printf("Digite o Codigo NOVO da pizza");
	fflush(stdin);
	gotoxy(45,11);
	scanf("%d", &reg.cod_Pizza);
	if(BuscaExaustivaPizzas(ptrArq, reg.cod_Pizza) != -1){
		gotoxy(45,13);
		printf("Esse codigo ja esta cadastrado!");
	}
	else{
		fseek(ptrArq, pos, 0);
		fwrite(&reg, sizeof(TpPizzas), 1, ptrArq);
		gotoxy(45,13);
		printf("Arquivo alterado com sucesso");
	}
	getch();
}

void AlterarQuantidadePizzas(FILE *ptrArq, char nomeArq[50], int pos, TpPizzas reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Pizza");
	gotoxy(45,10);
	printf("Digite a Quantidade NOVA da pizza");
	fflush(stdin);
	gotoxy(45,11);
	scanf("%d", &reg.cont);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpPizzas), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlterarDescricaoPizzas(FILE *ptrArq, char nomeArq[50], int pos, TpPizzas reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Pizza");
	gotoxy(45,10);
	printf("Digite a descricao NOVA da pizza");
	gotoxy(45,11);
	fflush(stdin);
	gets(reg.desc_Pizza);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpPizzas), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlterarValorPizzas(FILE *ptrArq, char nomeArq[50], int pos, TpPizzas reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Pizza");
	gotoxy(45,10);
	printf("Digite o valor NOVO da pizza");
	gotoxy(45,11);
	fflush(stdin);
	scanf("%f", &reg.valor);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpPizzas), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlteracaoPizzas(char nomeArq[50]){
	FILE *ptrArq = fopen(nomeArq, "rb+");
	TpPizzas reg;
	int pos;
	char op;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Pizza");

	do{
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("Alteracao Pizza");
		gotoxy(45,10);
		printf("Digite o Codigo da pizza a ser alterado (0 para sair)");
		gotoxy(45,11);
		scanf("%d", &reg.cod_Pizza);
		pos = BuscaIndexadaPizza(ptrArq, reg.cod_Pizza);
		if (pos == -1){
			if(reg.cod_Pizza != 0){
				gotoxy(45,12);
				printf("Pizza nao existente, tente cadastrar");
				getch();
			}
		}
		else{
			fseek(ptrArq, pos, 0);
			fread(&reg, sizeof(TpPizzas), 1, ptrArq);
			gotoxy(45,14);
			printf("Informacoes da Pizza");
			gotoxy(45,16);
			printf("Codigo: %d", reg.cod_Pizza);
			gotoxy(45,17);
			printf("Descricao da pizza: %s ",reg.desc_Pizza);
			gotoxy(45,18);
			printf("Valor:%.2f", reg.valor);
			getch();
			gotoxy(45,20);
			printf("Digite a Operacao que deseja alterar:");
			gotoxy(45,21);
			printf("[A]Codigo");
			gotoxy(45,22);
			printf("[B]Quantidade");
			gotoxy(45,23);
			printf("[C]Descricao");
			gotoxy(45,24);
			printf("[D]Valor");
			gotoxy(45,25);
			fflush(stdin);
			op = toupper(getch());
			switch(op){
				case 'A':
					AlterarCodigoPizzas(ptrArq, nomeArq, pos, reg);
					OrdenarPizza(ptrArq, nomeArq);
					break;
				case 'B':
					AlterarQuantidadePizzas(ptrArq, nomeArq, pos, reg);
					break;
				case 'C':
					AlterarDescricaoPizzas(ptrArq, nomeArq, pos, reg);
					break;
				case 'D':
					AlterarValorPizzas(ptrArq, nomeArq, pos, reg);
					break;
			}
		}
	}while(reg.cod_Pizza != 0);
	fclose(ptrArq);
}

void AlterarNomeMotoqueiro(FILE *ptrArq, char nomeArq[50], int pos, TpMotoqueiro reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Motoqueiro");
	gotoxy(45,10);
	printf("Digite o nome NOVO do motoqueiro");
	gotoxy(45,11);
	fflush(stdin);
	gets(reg.nome_Moto);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlterarCPFMotoqueiro(FILE *ptrArq, char nomeArq[50], int pos, TpMotoqueiro reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Motoqueiro");
	gotoxy(45,10);
	printf("Digite o CPF NOVO do motoqueiro");
	gotoxy(45,11);
	fflush(stdin);
	gets(reg.cpf_Moto);
	if(ValidacaoCPF(reg.cpf_Moto) == -1 || BuscaExaustivaMotoqueiro(ptrArq, reg.cpf_Moto) != -1){
		gotoxy(45,13);
		printf("CPF invalido ou ja cadastrado!");
	}
	else{
		fseek(ptrArq, pos, 0);
		fwrite(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
		gotoxy(45,13);
		printf("Arquivo alterado com sucesso");
	}
	getch();
}

void AlterarTelefoneMotoqueiro(FILE *ptrArq, char nomeArq[50], int pos, TpMotoqueiro reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Motoqueiro");
	gotoxy(45,10);
	printf("Digite o telefone NOVO do motoqueiro");
	gotoxy(45,11);
	fflush(stdin);
	scanf("%d", &reg.tel_Moto);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlterarEnderecoMotoqueiro(FILE *ptrArq, char nomeArq[50], int pos, TpMotoqueiro reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Motoqueiro");
	gotoxy(45,10);
	printf("Digite o endereco NOVO do motoqueiro");
	gotoxy(45,11);
	fflush(stdin);
	gets(reg.end_Moto);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlteracaoMotoqueiro(char nomeArq[50]){
	FILE *ptrArq = fopen(nomeArq, "rb+");
	TpMotoqueiro reg;
	int pos;
	char op;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Motoqueiro");

	do{
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("Alteracao Clientes");
		gotoxy(45,10);
		printf("Digite o CPF do Motoqueiro a ser alterado (0 para sair)");
		gotoxy(45,11);
		fflush(stdin);
		gets(reg.cpf_Moto);
		pos = BuscaIndexadaMoto(ptrArq, reg.cpf_Moto);
		if (pos == -1){
			if(strcmp(reg.cpf_Moto, "0") != 0){
				gotoxy(45,12);
				printf("Motoqueiro nao existente, tente cadastrar");
				getch();
			}
		}
		else{
			gotoxy(45,12);
			printf("Informacoes do Motoqueiro");
			fseek(ptrArq, pos, 0);
			fread(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
			gotoxy(45,14);
			printf("CPF: %s", reg.cpf_Moto);
			gotoxy(45,15);
			printf("Data: %d/%d/%d", reg.data.d, reg.data.m, reg.data.a);
			gotoxy(45,16);
			printf("Endereco:%s", reg.end_Moto);
			gotoxy(45,17);
			printf("Nome: %s ", reg.nome_Moto);
			gotoxy(45,18);
			printf("Telefone:%d", reg.tel_Moto);
			getch();
			gotoxy(45,20);
			printf("Digite a Operacao que deseja alterar:");
			gotoxy(45,21);
			printf("[A]Nome");
			gotoxy(45,22);
			printf("[B]CPF");
			gotoxy(45,23);
			printf("[C]Telefone");
			gotoxy(45,24);
			printf("[D]Endereco");
			gotoxy(45,25);
			fflush(stdin);
			op = toupper(getch());
			switch(op){
				case 'A':
					AlterarNomeMotoqueiro(ptrArq, nomeArq, pos, reg);
					break;
				case 'B':
					AlterarCPFMotoqueiro(ptrArq, nomeArq, pos, reg);
					OrdenarMoto(ptrArq, nomeArq);
					break;
				case 'C':
					AlterarTelefoneMotoqueiro(ptrArq, nomeArq, pos, reg);
					break;
				case 'D':
					AlterarEnderecoMotoqueiro(ptrArq, nomeArq, pos, reg);
					break;
			}
		}
	}while(strcmp(reg.cpf_Moto, "0") != 0);
	fclose(ptrArq);
}

void AlterarCodigoPedido(FILE *ptrArq, char nomeArq[50], int pos, TpPedido reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Pedido");
	gotoxy(45,10);
	printf("Digite o numero NOVO do pedido\n");
	fflush(stdin);
	gotoxy(45,11);
	scanf("%d", &reg.num_Pedido);
	if(BuscaExaustivaPedidos(ptrArq, reg.num_Pedido) != -1){
		gotoxy(45,13);
		printf("Esse numero ja esta cadastrado!");
	}
	else{
		fseek(ptrArq, pos, 0);
		fwrite(&reg, sizeof(TpPedido), 1, ptrArq);
		gotoxy(45,13);
		printf("Arquivo alterado com sucesso");
	}
	getch();
}

void AlterarSituacaoPedido(FILE *ptrArq, char nomeArq[50], int pos, TpPedido reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Pedido");
	gotoxy(45,10);
	printf("Digite a situacao NOVA do pedido: 1:Em Preparo/2:A Caminho/3: Entregue");
	fflush(stdin);
	gotoxy(45,11);
	scanf("%d", &reg.situacao);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpPedido), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlterarDataPedido(FILE *ptrArq, char nomeArq[50], int pos, TpPedido reg){
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Pedido");
	gotoxy(45,10);
	printf("Digite o data NOVA do pedido\n");
	fflush(stdin);
	gotoxy(45,11);
	scanf("%d%d%d", &reg.data_Pedido.d, &reg.data_Pedido.m, &reg.data_Pedido.a);
	fseek(ptrArq, pos, 0);
	fwrite(&reg, sizeof(TpPedido), 1, ptrArq);
	gotoxy(45,13);
	printf("Arquivo alterado com sucesso");
	getch();
}

void AlteracaoPedido(char nomeArq[50]){
	FILE *ptrArq = fopen(nomeArq, "rb+");
	TpPedido reg;
	int pos;
	char op;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Alteracao Pedido");

	do{
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("Alteracao Pedido");
		gotoxy(45,10);
		printf("Digite o numero do Pedido a ser alterado (0 para sair)");
		gotoxy(45,11);
		scanf("%d", &reg.num_Pedido);
		pos = BuscaIndexadaPedido(ptrArq, reg.num_Pedido);
		if (pos == -1){
			if(reg.num_Pedido != 0){
				gotoxy(45,12);
				printf("Pedido nao existente, tente cadastrar");
				getch();
			}
		}
		else{
			fseek(ptrArq, pos, 0);
			fread(&reg, sizeof(TpPedido), 1, ptrArq);
			gotoxy(45,14);
			printf("Informacoes do Pedido");
			fseek(ptrArq, pos, 0);
			fread(&reg, sizeof(TpPedido),1,ptrArq);
			gotoxy(45,16);
			printf("Numero do Pedido: %d", reg.num_Pedido);
			gotoxy(45,17);
			printf("Data do pedido:%d/%d/%d", reg.data_Pedido.d, reg.data_Pedido.m, reg.data_Pedido.a);
			gotoxy(45,18);
			printf("Situacao:%d", reg.situacao);
			gotoxy(45,20);
			getch();
			printf("Digite a Operacao que deseja alterar:");
			gotoxy(45,21);
			printf("[A]Numero do pedido");
			gotoxy(45,22);
			printf("[B]Situacao do pedido");
			gotoxy(45,23);
			printf("[C]data do pedido");
			gotoxy(45,24);
			fflush(stdin);
			op = toupper(getch());
			switch(op){
				case 'A':
					AlterarCodigoPedido(ptrArq, nomeArq, pos, reg);
					OrdenarPedido(ptrArq, nomeArq);
					break;
				case 'B':
					AlterarSituacaoPedido(ptrArq, nomeArq, pos, reg);
					break;
				case 'C':
					AlterarDataPedido(ptrArq, nomeArq, pos, reg);
					break;
			}
		}
	}while(reg.num_Pedido != 0);
	fclose(ptrArq);
}

void CadMotoqueiros(char nomeArq[50]){
	int pos, val;
	TpMotoqueiro reg;
	FILE * ptrArq = fopen (nomeArq, "rb+");
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("***CADASTRO DE MOTOQUEIRO***");
	gotoxy(45,10);
	printf("CPF do motoqueiro:");
	gotoxy(45,11);
	fflush(stdin);
	gets(reg.cpf_Moto);
	while(strcmp(reg.cpf_Moto, "0") != 0){
		val = ValidacaoCPF(reg.cpf_Moto);
		if(val == 1){
			pos=BuscaExaustivaMotoqueiro(ptrArq, reg.cpf_Moto);
			if (pos>-1){
				gotoxy(45,12);
				printf("Motoqueiro ja cadastrado!");
				getch();
			}
			else{
				gotoxy(45,12);
				printf("Nome do Motoqueiro:");
				gotoxy(45,13);
				fflush(stdin);
				gets(reg.nome_Moto);
				gotoxy(45,14);
				printf("Endereco do motoqueiro:");
				gotoxy(45,15);
				fflush(stdin);
				gets(reg.end_Moto);
				gotoxy(45,16);
				printf("Telefone do Motoqueiro:");
				gotoxy(45,17);
				fflush(stdin);
				scanf("%d", &reg.tel_Moto);
				gotoxy(45,18);
				printf("Data de Admissao Motoqueiro (dd mm aa):");
				gotoxy(45,19);
				fflush(stdin);
				scanf("%d%d%d", &reg.data.d, &reg.data.m, &reg.data.a);
				reg.status='A';
				fseek(ptrArq, 0, 2);
				fwrite(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
				gotoxy(45,20);
				OrdenarMoto(ptrArq, nomeArq);
				fseek(ptrArq, 0,2);
				printf("Motoqueiro Cadastrado!");
				getch();
			}
		}
		else{
			gotoxy(45,12);
			printf("CPF INVALIDO!!!!\n");
			getch();
		}
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("***CADASTRO DE MOTOQUEIRO***");
		gotoxy(45,10);
		printf("CPF do motoqueiro:");
		gotoxy(45,11);
		fflush(stdin);
		gets(reg.cpf_Moto);
	}
	fclose(ptrArq);
}

void CadPizzas(char nomeArq[50]){
	int pos;
	TpPizzas reg;
	FILE * ptrArq = fopen (nomeArq, "rb+");
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("CADASTRO DE PIZZAS");
	gotoxy(45,10);
	printf("CODIGO DA PIZZA:");
	gotoxy(45,11);
	fflush(stdin);
	scanf("%d", &reg.cod_Pizza);
	while (reg.cod_Pizza != 0){

		pos=BuscaExaustivaPizzas(ptrArq, reg.cod_Pizza);
		if (pos > -1){
			gotoxy(45,12);
			printf("Pizza ja cadastrada!");
			getch();
		}
		else{
			gotoxy(45,12);
			printf("Descricao Da Pizza:");
			gotoxy(45,13);
			fflush(stdin);
			gets(reg.desc_Pizza);
			gotoxy(45,14);
			printf("Valor da Pizza:");
			gotoxy(45,15);
			fflush(stdin);
			scanf("%f", &reg.valor);
			reg.cont = 0;
			reg.status = 'A';
			fseek(ptrArq, 0, 2);
			fwrite(&reg, sizeof(TpPizzas), 1, ptrArq);
			gotoxy(45,16);
			OrdenarPizzaInsercao(ptrArq, nomeArq);
			fseek(ptrArq,0,2);
			printf("Pizza cadastrada MAMA MIAAAAAA!!!!!!!!!");
			getch();
		}
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("CADASTRO DE PIZZAS");
		gotoxy(45,10);
		printf("CODIGO DA PIZZA:\n");
		gotoxy(45,11);
		fflush(stdin);
		scanf("%d", &reg.cod_Pizza);
	}
	fclose(ptrArq);
}

void Cad_Clientes (char nomeArq[50]){
	int pos;
	TpClientes reg;
	FILE * ptrArq = fopen (nomeArq, "rb+");
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("CADASTRO DE CLIENTES");
	gotoxy(45,10);
	printf("Telefone do Cliente:");
	gotoxy(45,11);
	fflush(stdin);
	scanf("%d", &reg.tel_Cli);
	while (reg.tel_Cli != 0){

		pos=BuscaExaustivaClientes(ptrArq, reg.tel_Cli);
		if (pos > -1){
			gotoxy(45,12);
			printf("Cliente ja cadastrado!");
			getch();
		}
		else{
			gotoxy(45,12);
			printf("Nome do Cliente:");
			gotoxy(45,13);
			fflush(stdin);
			gets(reg.nome_Cli);
			gotoxy(45,14);
			printf("Endereco do Cliente:");
			gotoxy(45,15);
			fflush(stdin);
			gets(reg.end_Cli);
			gotoxy(45,16);
			printf("Cidade do Cliente:");
			gotoxy(45,17);
			fflush(stdin);
			gets(reg.cid_Cli);
			gotoxy(45,18);
			printf("CEP do Cliente:");
			gotoxy(45,19);
			scanf("%d", &reg.cep_Cli);
			reg.cont = 0;
			reg.status='A';
			fseek(ptrArq, 0, 2);
			fwrite(&reg, sizeof(TpClientes), 1, ptrArq);
			gotoxy(45,20);
			OrdenarCliente(ptrArq, nomeArq);
			fseek(ptrArq, 0, 2);
			printf("Cliente registrado!");
			getch();
		}
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("CADASTRO DE CLIENTES");
		gotoxy(45,10);
		printf("Telefone do Cliente:");
		gotoxy(45,11);
		fflush(stdin);
		scanf("%d", &reg.tel_Cli);
	}
	fclose(ptrArq);
}

void RelatorioMoto(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpMotoqueiro reg;
	clrscr();
	fseek(ptrArq,0,0);
	fread(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
	while(!feof(ptrArq)){
		if (reg.status == 'A'){
			printf("CPF Motoqueiro: %s Data Entrada:%d/%d/%d \t Endereco Motoqueiro:%s \t \nNome Motoqueiro:%s \t Telefone Motoqueiro:%d \n\n", reg.cpf_Moto, reg.data.d, reg.data.m, reg.data.a, reg.end_Moto, reg.nome_Moto, reg.tel_Moto);
		}
		fread(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
	}

	fclose(ptrArq);
	getch();
	clrscr();
	TelaInicial();
	gotoxy(14,12);
}

void RelatorioCliente(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpClientes reg;
	clrscr();
	fseek(ptrArq,0,0);
	fread(&reg, sizeof(TpClientes), 1, ptrArq);
	while(!feof(ptrArq)){
		if (reg.status == 'A'){
			printf("Telefone Cliente: %d Cidade Cliente:%s \t Endereco Cliente:%s \t \nNome Cliente:%s \t CEP Cliente:%d \n\n", reg.tel_Cli, reg.cid_Cli, reg.end_Cli, reg.nome_Cli, reg.cep_Cli);
		}
		fread(&reg, sizeof(TpClientes), 1, ptrArq);
	}
	fclose(ptrArq);
	getch();
	clrscr();
	TelaInicial();
	gotoxy(14,12);
}

void RelatorioPedido(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpPedido reg;
	system("cls");
	fseek(ptrArq,0,0);
	fread(&reg, sizeof(TpPedido), 1, ptrArq);
	while(!feof(ptrArq)){
		if (reg.status == 'A'){
			printf("Numero do Pedido: %d Codigo Pizza:%d \t CPF Motoqueiro:%s \t \nData Pedido:%d/%d/%d \t Situacao Pedido:%d Telefone Cliente:%d \n\n", reg.num_Pedido, reg.cod, reg.cpf, reg.data_Pedido.d, reg.data_Pedido.m, reg.data_Pedido.a, reg.situacao, reg.tel);
		}
		fread(&reg, sizeof(TpPedido), 1, ptrArq);
	}
	fclose(ptrArq);
	getch();
	clrscr();
	TelaInicial();
	gotoxy(14,12);
}

void RelatorioPizzas(char nomeArq[50]){
	FILE * ptrArq = fopen(nomeArq, "rb+");
	TpPizzas reg;
	system("cls");
	fseek(ptrArq,0,0);
	fread(&reg, sizeof(TpPizzas), 1, ptrArq);
	while(!feof(ptrArq)){
		if (reg.status == 'A'){
			printf("Codigo Pizza:%d \t Vezes pedida:%d \t \nDescricao Pizza:%s \t Valor Pizza:%.2f\n\n", reg.cod_Pizza, reg.cont, reg.desc_Pizza, reg.valor);
		}
		fread(&reg, sizeof(TpPizzas), 1, ptrArq);
	}
	fclose(ptrArq);
	getch();
	clrscr();
	TelaInicial();
	gotoxy(14,12);
}

void ExclusaoLogicaCliente(char nomeArq[50]){
	FILE * ptrArq = fopen (nomeArq, "rb+");
	TpClientes reg;
	int pos;
	char op;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("EXCLUSAO LOGICA CLIENTE");
	gotoxy(45,10);
	printf("Coloque o Telefone que deseja excluir LOGICAMENTE?");
	gotoxy(45,11);
	fflush(stdin);
	scanf("%d", &reg.tel_Cli);
	pos = BuscaSentinelaCliente(ptrArq, reg.tel_Cli);
	if(pos == -1){
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("**EXCLUSAO LOGICA CLIENTE**");
		gotoxy(45,10);
		printf("Cliente nao existente");
		getch();
	}
	else{
		fseek(ptrArq, pos, 0);
		fread(&reg,sizeof(TpClientes), 1, ptrArq);
		gotoxy(45,12);
		printf("Deseja excluir LOGICAMENTE o Cliente %d? Nome:%s (S/N)", reg.tel_Cli, reg.nome_Cli);
		gotoxy(45,13);
		op= toupper(getch());
		if(op == 'S'){
			reg.status = 'I';
			fseek(ptrArq, pos, 0);
			fwrite(&reg, sizeof(TpClientes), 1, ptrArq);
			gotoxy(45,14);
			printf("Cliente excluido LOGICAMENTE com SUCESSO!!!");
		}
		else{
			gotoxy(45,14);
			printf("Cliente nao excluido");
		}
		getch();
	}
	OrdenarCliente(ptrArq, nomeArq);
	fclose(ptrArq);
}

void ExclusaoLogicaMoto(char nomeArq[50]){
	FILE * ptrArq = fopen (nomeArq, "rb+");
	TpMotoqueiro reg;
	int pos;
	char op;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("EXCLUSAO LOGICA MOTOQUEIRO");
	gotoxy(45,10);
	printf("Coloque o CPF que deseja excluir LOGICAMENTE?");
	gotoxy(45,11);
	fflush(stdin);
	gets(reg.cpf_Moto);
	pos = BuscaSentinelaMotoqueiro(ptrArq, reg.cpf_Moto);
	if(pos == -1){
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("EXCLUSAO LOGICA MOTOQUEIRO");
		gotoxy(45,10);
		printf("Motoqueiro nao existente");
		getch();
	}
	else{
		gotoxy(45,12);
		fseek(ptrArq, pos, 0);
		fread(&reg,sizeof(TpMotoqueiro), 1, ptrArq);
		printf("Deseja excluir LOGICAMENTE o motoqueiro %s? CPF:%s (S/N)", reg.nome_Moto, reg.cpf_Moto);
		gotoxy(45,13);
		op= toupper(getch());
		if(op == 'S'){
			reg.status = 'I';
			fseek(ptrArq, pos, 0);
			fwrite(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
			gotoxy(45,14);
			printf("Motoqueiro excluido LOGICAMENTE com SUCESSO!!!");
		}
		else{
			gotoxy(45,14);
			printf("Motoqueiro nao excluido");
		}
		getch();
	}
	OrdenarMoto(ptrArq, nomeArq);
	fclose(ptrArq);
}

void ExclusaoLogicaPedido(char nomeArq[50]){
	FILE * ptrArq = fopen (nomeArq, "rb+");
	TpPedido reg;
	int pos;
	char op;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("EXCLUSAO LOGICA PEDIDO");
	gotoxy(45,10);
	printf("Coloque o numero do pedido que deseja excluir LOGICAMENTE?");
	fflush(stdin);
	gotoxy(45,11);
	scanf("%d", &reg.num_Pedido);
	pos = BuscaSentinelaPedido(ptrArq, reg.num_Pedido);
	if(pos == -1){
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("**EXCLUSAO LOGICA PEDIDO**");
		gotoxy(45,10);
		printf("Pedido nao existente");
		getch();
	}
	else{
		fseek(ptrArq, pos, 0);
		fread(&reg,sizeof(TpPedido), 1, ptrArq);
		gotoxy(45,12);
		printf("Deseja excluir LOGICAMENTE o pedido %d? (S/N)", reg.num_Pedido);
		gotoxy(45,13);
		op= toupper(getch());
		if(op == 'S'){
			reg.status = 'I';
			fseek(ptrArq, pos, 0);
			fwrite(&reg, sizeof(TpPedido), 1, ptrArq);
			gotoxy(45,14);
			printf("Pedido excluido LOGICAMENTE com SUCESSO!!!");
		}
		else{
			gotoxy(45,14);
			printf("Pedido nao excluido");
		}
		getch();
	}
	OrdenarPedido(ptrArq, nomeArq);
	fclose(ptrArq);
}

void ExclusaoLogicaPizza(char nomeArq[50]){
	FILE * ptrArq = fopen (nomeArq, "rb+");
	TpPizzas reg;
	int pos;
	char op;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("EXCLUSAO LOGICA PIZZA");
	gotoxy(45,10);
	printf("Coloque o codigo da pizza que deseja excluir LOGICAMENTE?");
	gotoxy(45,11);
	fflush(stdin);
	scanf("%d", &reg.cod_Pizza);
	pos = BuscaSentinelaPizza(ptrArq, reg.cod_Pizza);
	if(pos == -1){
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("EXCLUSAO LOGICA PIZZA");
		gotoxy(45,10);
		printf("Pizza nao existente");
		getch();
	}
	else{
		gotoxy(45,12);
		fseek(ptrArq, pos, 0);
		fread(&reg,sizeof(TpPizzas), 1, ptrArq);
		printf("Deseja excluir LOGICAMENTE a pizza %s? (S/N)", reg.desc_Pizza);
		gotoxy(45,13);
		op= toupper(getch());
		if(op == 'S'){
			reg.status = 'I';
			fseek(ptrArq, pos, 0);
			fwrite(&reg, sizeof(TpPizzas), 1, ptrArq);
			gotoxy(45,14);
			printf("Pizza excluida LOGICAMENTE com SUCESSO!!!");
		}
		else{
			gotoxy(45,14);
			printf("Pizza nao excluida");
		}
		getch();
	}
	OrdenarPizza(ptrArq, nomeArq);
	fclose(ptrArq);
}

void ConsultarCliente(char nomeArq[50]){
	TpClientes reg;
	int pos;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Consultar Cliente");

	FILE *ptrArq = fopen(nomeArq, "rb+");
	gotoxy(45,10);
	printf("Telefone do cliente a ser CONSULTADO:\n");
	gotoxy(45,11);
	fflush(stdin);
	scanf("%d", &reg.tel_Cli);
	while(reg.tel_Cli !=0){
		pos = BuscaBinariaCliente(ptrArq, reg.tel_Cli);
		if (pos == -1){
			clrscr();
			TelaInicial();
			gotoxy(14,12);
			printf("**Consultar Cliente**");
			gotoxy(45,10);
			printf("cliente nao cadastrado");
			getch();
		}
		else{
			gotoxy(45,12);
			printf("Informacoes do Cliente");
			fseek(ptrArq, pos, 0);
			fread(&reg, sizeof(TpClientes),1,ptrArq);
			gotoxy(45,14);
			printf("Telefone:%d", reg.tel_Cli);
			gotoxy(45,15);
			printf("Endereco:%s", reg.end_Cli);
			gotoxy(45,16);
			printf("Nome:%s", reg.nome_Cli);
			gotoxy(45,17);
			printf("CEP:%d", reg.cep_Cli);
			gotoxy(45,18);
			printf("Cidade:%s", reg.cid_Cli);
			getch();
		}
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("**Consultar Cliente**");
		gotoxy(45,10);
		printf("Telefone do cliente a ser CONSULTADO:");
		fflush(stdin);
		gotoxy(45,11);
		scanf("%d", &reg.tel_Cli);
	}
	fclose(ptrArq);
}

void ConsultarPedido(char nomeArq[50]){
	TpPedido reg;
	int pos;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Consultar Pedido");

	FILE *ptrArq = fopen(nomeArq, "rb+");
	gotoxy(45,10);
	printf("Numero do pedido a ser CONSULTADO:\n");
	fflush(stdin);
	gotoxy(45,11);
	scanf("%d", &reg.num_Pedido);
	while(reg.num_Pedido !=0){
		pos = BuscaBinariaPedido(ptrArq, reg.num_Pedido);
		if (pos == -1){
			clrscr();
			TelaInicial();
			gotoxy(14,12);
			printf("**Consultar Cliente**");
			gotoxy(45,10);
			printf("Pedido nao cadastrado");
			getch();
		}
		else{
			gotoxy(45,14);
			printf("Informacoes do Pedido");
			fseek(ptrArq, pos, 0);
			fread(&reg, sizeof(TpPedido),1,ptrArq);
			gotoxy(45,15);
			printf("Numero do Pedido: %d", reg.num_Pedido);
			gotoxy(45,16);
			printf("Codigo da Pizza: %d ", reg.cod);
			gotoxy(45,17);
			printf("CPF do motoqueiro:%s ",reg.cpf);
			gotoxy(45,18);
			printf("Data do pedido:%d/%d/%d", reg.data_Pedido.d, reg.data_Pedido.m, reg.data_Pedido.a);
			gotoxy(45,19);
			printf("Situacao:%d", reg.situacao);
			gotoxy(45,20);
			printf("Telefone do Cliente:%d",reg.tel);
			gotoxy(45,21);
			getch();
		}
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("Consultar Pedido");
		gotoxy(45,10);
		printf("Numero do pedido a ser CONSULTADO:");
		gotoxy(45,11);
		fflush(stdin);
		scanf("%d", &reg.num_Pedido);
	}
	fclose(ptrArq);
	clrscr();
}

void ConsultarMotoqueiro(char nomeArq[50]){
	TpMotoqueiro reg;
	int pos;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Consultar Motoqueiro");

	FILE *ptrArq = fopen(nomeArq, "rb+");
	gotoxy(45,10);
	printf("CPF do Motoqueiro a ser CONSULTADO:");
	gotoxy(45,11);
	fflush(stdin);
	gets(reg.cpf_Moto);
	while(strcmp(reg.cpf_Moto, "0") != 0){
		pos = BuscaBinariaMoto(ptrArq, reg.cpf_Moto);
		if (pos == -1){
			clrscr();
			TelaInicial();
			gotoxy(14,12);
			printf("Consultar Motoqueiro");
			gotoxy(45,10);
			printf("Motoqueiro nao cadastrado");
			getch();
		}
		else{
			gotoxy(45,12);
			printf("Informacoes do Motoqueiro");
			gotoxy(45,14);
			fseek(ptrArq, pos, 0);
			fread(&reg, sizeof(TpMotoqueiro),1,ptrArq);
			gotoxy(45,15);
			printf("CPF: %s", reg.cpf_Moto);
			gotoxy(45,16);
			printf("Data: %d/%d/%d", reg.data.d, reg.data.m, reg.data.a);
			gotoxy(45,17);
			printf("Endereco:%s", reg.end_Moto);
			gotoxy(45,18);
			printf("Nome: %s ", reg.nome_Moto);
			gotoxy(45,19);
			printf("Telefone:%d", reg.tel_Moto);
			getch();
		}
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("Consultar Motoqueiro");
		gotoxy(45,10);
		printf("CPF do Motoqueiro a ser CONSULTADO:");
		gotoxy(45,11);
		fflush(stdin);
		gets(reg.cpf_Moto);
	}
	fclose(ptrArq);
}

void ConsultarPizza(char nomeArq[50]){
	TpPizzas reg;
	int pos;
	clrscr();
	TelaInicial();
	gotoxy(14,12);
	printf("Consultar Pizza");

	FILE *ptrArq = fopen(nomeArq, "rb+");
	gotoxy(45,10);
	printf("Codigo da pizza a ser CONSULTADA:");
	gotoxy(45,11);
	fflush(stdin);
	scanf("%d", &reg.cod_Pizza);
	while(reg.cod_Pizza!=0){
		pos = BuscaBinariaPizza(ptrArq, reg.cod_Pizza);
		if (pos == -1){
			clrscr();
			TelaInicial();
			gotoxy(14,12);
			printf("Consultar Pizza");
			gotoxy(45,10);
			printf("Pizza nao cadastrada");
			getch();
		}
		else{
			gotoxy(45,14);
			printf("Informacoes da Pizza");
			fseek(ptrArq, pos, 0);
			fread(&reg, sizeof(TpPizzas),1,ptrArq);
			gotoxy(45,15);
			printf("Codigo: %d", reg.cod_Pizza);
			gotoxy(45,16);
			printf("Descricao da pizza: %s ",reg.desc_Pizza);
			gotoxy(45,17);
			printf("Valor:%.2f", reg.valor);
			getch();
		}
		clrscr();
		TelaInicial();
		gotoxy(14,12);
		printf("Consultar Pizza");
		gotoxy(45,10);
		printf("Codigo da Pizza a ser CONSULTADA:");
		gotoxy(45,11);
		fflush(stdin);
		scanf("%d", &reg.cod_Pizza);
	}
	fclose(ptrArq);
}

void ExclusaoFisicaPizzas(char nomeArq[50]){
	FILE * ptrArq=fopen(nomeArq, "rb");
	FILE * ptrNovo = fopen("Novo.dat", "wb");
	TpPizzas reg;
	clrscr();
	printf("Exclusao Fisica Pizzas");
	fseek(ptrArq, 0, 0);
	fread(&reg, sizeof(TpPizzas), 1, ptrArq);
	while(!feof(ptrArq)){
		if(reg.status == 'A'){
			fwrite(&reg,sizeof(TpPizzas),1,ptrNovo);
		}
		fread(&reg,sizeof(TpPizzas), 1, ptrArq);
	}
	fclose(ptrArq);
	fclose(ptrNovo);
	remove(nomeArq);
	rename("Novo.dat", nomeArq);
	printf("Arquivo excluido fisicamente com sucesso\n");
	getch();
}

void ExclusaoFisicaPedidos(char nomeArq[50]){
	FILE * ptrArq=fopen(nomeArq, "rb");
	FILE * ptrNovo = fopen("Novo.dat", "wb");
	TpPedido reg;
	clrscr();
	printf("Exclusao Fisica Pedidos");
	fseek(ptrArq, 0, 0);
	fread(&reg, sizeof(TpPedido), 1, ptrArq);
	while(!feof(ptrArq)){
		if(reg.status == 'A'){
			fwrite(&reg,sizeof(TpPedido),1,ptrNovo);
		}
		fread(&reg,sizeof(TpPedido), 1, ptrArq);
	}
	fclose(ptrArq);
	fclose(ptrNovo);
	remove(nomeArq);
	rename("Novo.dat", nomeArq);
	printf("Arquivo excluido fisicamente com sucesso\n");
	getch();
}

void ExclusaoFisicaMotoqueiro(char nomeArq[50]){
	FILE * ptrArq=fopen(nomeArq, "rb");
	FILE * ptrNovo = fopen("Novo.dat", "wb");
	TpMotoqueiro reg;
	clrscr();
	printf("Exclusao Fisica Motoqueiro");
	fseek(ptrArq, 0, 0);
	fread(&reg, sizeof(TpMotoqueiro), 1, ptrArq);
	while(!feof(ptrArq)){
		if(reg.status == 'A'){
			fwrite(&reg,sizeof(TpMotoqueiro),1,ptrNovo);
		}
		fread(&reg,sizeof(TpMotoqueiro), 1, ptrArq);
	}
	fclose(ptrArq);
	fclose(ptrNovo);
	remove(nomeArq);
	rename("Novo.dat", nomeArq);
	printf("Arquivo excluido fisicamente com sucesso\n");
	getch();
}

void ExclusaoFisicaClientes(char nomeArq[50]){
	FILE * ptrArq=fopen(nomeArq, "rb");
	FILE * ptrNovo = fopen("Novo.dat", "wb");
	TpClientes reg;
	clrscr();
	printf("Exclusao Fisica Clientes");
	fseek(ptrArq, 0, 0);
	fread(&reg, sizeof(TpClientes), 1, ptrArq);
	while(!feof(ptrArq)){
		if(reg.status == 'A'){
			fwrite(&reg,sizeof(TpClientes),1,ptrNovo);
		}
		fread(&reg,sizeof(TpClientes), 1, ptrArq);
	}
	fclose(ptrArq);
	fclose(ptrNovo);
	remove(nomeArq);
	rename("Novo.dat", nomeArq);
	printf("Arquivo excluido fisicamente com sucesso\n");
	getch();
}

void EstatisticaClientes(char nomeArq[50]){
	FILE *ptrArq = fopen(nomeArq, "rb");
	int qtde, i;
	TpClientes reg, maior;
	maior.cont = 0;
	fseek(ptrArq, 0, 2);
	qtde = ftell(ptrArq)/sizeof(TpClientes);

	for(i=0;i<qtde; i++){
		fseek(ptrArq, i*sizeof(TpClientes), 0);
		fread(&reg, sizeof(TpClientes), 1, ptrArq);
		if(reg.cont > maior.cont && reg.status == 'A'){
			maior = reg;
		}
	}
	fclose(ptrArq);
	TelaInicial();
	gotoxy(45,10);
	if(maior.cont == 0){
		printf("Nenhum cliente fez pedido ainda");
	}
	else{
		printf("O cliente que mais consome e: %s", maior.nome_Cli);
		gotoxy(45,11);
		printf("Telefone: %d", maior.tel_Cli);
		gotoxy(45,12);
		printf("Pedidos: %d", maior.cont);
	}
	getch();
}

void PizzasAndamento(char nomeArq[50]){
	FILE *ptrArq = fopen(nomeArq, "rb");
	int qtde, i;
	TpPedido reg;
	fseek(ptrArq, 0, 2);
	qtde = ftell(ptrArq)/sizeof(TpPedido);

	clrscr();
	printf("Pizzas em preparo\n\nPedido\tCPF\t\tPizza\tTelefone\n");
	for(i=0;i<qtde; i++){
		fseek(ptrArq, i*sizeof(TpPedido), 0);
		fread(&reg, sizeof(TpPedido), 1, ptrArq);
		if(reg.situacao == 1 && reg.status == 'A'){
			printf("%d\t%s\t%d\t%d\n", reg.num_Pedido,reg.cpf,reg.cod,reg.tel);
		}
	}
	fclose(ptrArq);
	getch();
}

void PizzasCaminho(char nomeArq[50]){
	FILE *ptrArq = fopen(nomeArq, "rb");
	int qtde, i;
	TpPedido reg;
	fseek(ptrArq, 0, 2);
	qtde = ftell(ptrArq)/sizeof(TpPedido);

	clrscr();
	printf("Pizzas a caminho\n\nPedido\tCPF\t\tPizza\tTelefone\n");
	for(i=0;i<qtde; i++){
		fseek(ptrArq, i*sizeof(TpPedido), 0);
		fread(&reg, sizeof(TpPedido), 1, ptrArq);
		if(reg.situacao == 2 && reg.status == 'A'){
			printf("%d\t%s\t%d\t%d\n", reg.num_Pedido,reg.cpf,reg.cod,reg.tel);
		}
	}
	fclose(ptrArq);
	getch();
}

int main(){
	FILE * ptrPedido = fopen("Pedido.dat", "ab+");
	fclose(ptrPedido);
	FILE * ptrCliente = fopen("Clientes.dat", "ab+");
	fclose(ptrCliente);
	FILE * ptrPizza = fopen("Pizzas.dat", "ab+");
	fclose(ptrPizza);
	FILE * ptrmoto = fopen("Motoqueiro.dat", "ab+");
	fclose(ptrmoto);
	char op, op2;
	TelaInicial();
	do{
		clrscr();
		TelaInicial();
		op = menuPrincipal();
		switch(op){
			case 'A': // Clientes
				do{
					TelaInicial();
					op2 = menuClientes();
					switch(op2){
						case 'A':
							Cad_Clientes("Clientes.dat");
							break;
						case 'B':
							ConsultarCliente("Clientes.dat");
							break;
						case 'C':
							ExclusaoLogicaCliente("Clientes.dat");
							break;
						case 'D':
							RelatorioCliente("Clientes.dat");
							break;
						case 'E':
							AlteracaoClientes("Clientes.dat");
							break;
						case 'F':
							EstatisticaClientes("Clientes.dat");
							break;
					}
				}while(op2 != 27);
				break;

			case 'B': // Pizzas
				do{
					TelaInicial();
					op2 = menuPizzas();
					switch(op2){
						case 'A':
							CadPizzas("Pizzas.dat");
							break;
						case 'B':
							ConsultarPizza("Pizzas.dat");
							break;
						case 'C':
							ExclusaoLogicaPizza("Pizzas.dat");
							break;
						case 'D':
							RelatorioPizzas("Pizzas.dat");
							break;
						case 'E':
							AlteracaoPizzas("Pizzas.dat");
							break;
					}
				}while(op2 != 27);
				break;

			case 'C': // Motoqueiros
				do{
					TelaInicial();
					op2 = menuMotoqueiros();
					switch(op2){
						case 'A':
							CadMotoqueiros("Motoqueiro.dat");
							break;
						case 'B':
							ConsultarMotoqueiro("Motoqueiro.dat");
							break;
						case 'C':
							ExclusaoLogicaMoto("Motoqueiro.dat");
							break;
						case 'D':
							RelatorioMoto("Motoqueiro.dat");
							break;
						case 'E':
							AlteracaoMotoqueiro("Motoqueiro.dat");
							break;
					}
				}while(op2 != 27);
				break;

			case 'D': // Pedidos
				do{
					TelaInicial();
					op2 = menuPedidos();
					switch(op2){
						case 'A':
							CadPedido("Pedido.dat");
							break;
						case 'B':
							ConsultarPedido("Pedido.dat");
							break;
						case 'C':
							ExclusaoLogicaPedido("Pedido.dat");
							break;
						case 'D':
							RelatorioPedido("Pedido.dat");
							break;
						case 'E':
							AlteracaoPedido("Pedido.dat");
							break;
						case 'F':
							PizzasAndamento("Pedido.dat");
							break;
						case 'G':
							PizzasCaminho("Pedido.dat");
							break;
					}
				}while(op2 != 27);
				break;
		}
	}while(op != 27);
	ExclusaoFisicaPizzas("Pizzas.dat");
	ExclusaoFisicaClientes("Clientes.dat");
	ExclusaoFisicaPedidos("Pedido.dat");
	ExclusaoFisicaMotoqueiro("Motoqueiro.dat");
	return 0;
}

