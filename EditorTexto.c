#include "EditorTexto.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct elemento
{
	struct elemento *anterior;
	char valor[50];
	struct elemento *prox;
} ;

typedef struct listaCompleta
{
	ele *inicio;
	ele *fim;
	his *historico;
} ;

typedef struct atividades
{
	ele *valor;
	char operacao[20];
	struct atividades *prox;
} ;

lista *criarLista()
{

	lista *texto = (lista*) calloc(1, sizeof(lista));

	texto -> inicio = NULL;
	texto -> fim = NULL;

	texto->historico = (his*) calloc(1, sizeof(his));

	texto->historico ->valor = NULL;
	strcpy(texto->historico->operacao, "");
	texto->historico ->prox = NULL;

	return texto;
}

ele *criarLinha(char valor[50])
{

	ele *linha = (ele*) calloc(1, sizeof(ele));

	linha ->anterior = NULL;
	strcpy(linha ->valor, valor);
	linha ->prox = NULL;

	return linha;
}

void inserirAntes(lista *lis, char valor[50])
{

	ele *registro = criarLinha(valor);

	if(!lis)
	{
		printf("Não existe lista!!!");
		return;
	}
	if(lis->inicio == NULL)
	{
		lis->inicio = registro;
		lis->fim = registro;
	}
	else
	{
		registro->prox = lis->inicio;
		lis->inicio->anterior = registro;
		lis->inicio = registro;
	}

	guardarAtividade(lis, "INSERIR", registro);
}

void inserirDepois(lista *lis, char valor[50])
{

	ele *registro = criarLinha(valor);

	if(!lis)
	{
		printf("Não existe lista!!!");
		return;
	}

	if(lis->inicio == NULL)
	{
		lis->inicio = registro;
		lis->fim = registro;
	}
	else
	{
		lis->fim->prox = registro;
		registro->anterior = lis->fim;
		lis->fim = lis->fim->prox;
	}
	guardarAtividade(lis, "INSERIR", registro);
}

void trocaAdjacente(lista *lis, int pos1, int pos2)
{
	if((lis == NULL) || (lis->inicio == NULL) || (pos1 < 1) || (pos2 < 1))
	{
		printf("Não e possível trocar as linhas!\n");
		return;
	}

	if((pos1 - pos2) != 1 && (pos1 - pos2) != -1)
	{
		printf("As linhas devem ser adjacentes!\n");
		return;
	}

	int menorPosicao ;
	if (pos1 < pos2)
	{
		menorPosicao = pos1;
	}
	else
	{
		menorPosicao = pos2;
	}

	ele *aux = lis->inicio;
	int i;
	for(i = 1; (i < menorPosicao && aux != NULL); i++)
	{
		aux = aux->prox;
	}

	if(aux != NULL && aux->prox != NULL)
	{
		char txt[50];
		strcpy(txt, aux->valor);
		strcpy(aux->valor, aux->prox->valor);
		strcpy(aux->prox->valor, txt);
		printf("\nLinhas trocadas com sucesso!\n");
	}
	else
	{
		printf("\n As linhas não existem!\n");
	}
}
void apagar(lista *lis, int pos){
	if((lis == NULL) || (lis->inicio == NULL) || (pos < 1)){
		printf("Não e possivel apagar!\n");
		return;
	}

	ele *aux = lis->inicio;
	int i;
	for(i = 1; (i < pos && aux != NULL); i++){
		aux = aux->prox;
	}

	if(aux != NULL){
		if(aux->anterior == NULL){
			lis->inicio = aux->prox;
		} else {
			aux->anterior->prox = aux->prox;
		}

		if(aux->prox == NULL){
			lis->fim = aux->anterior;
		} else {
			aux->prox->anterior = aux->anterior;
		}

		guardarAtividade(lis, "REMOVER", aux);
		printf("Linha apagada!\n");
	} else {
		printf("Linha não existe!\n");
	}
}


void guardarAtividade(lista *lis, char op[20], ele *info)
{

	his *dados = malloc(sizeof(his));

	dados->valor = info;
	strcpy(dados->operacao, op);
	dados->prox = NULL;

	if(!lis)
	{
		printf("Não existe lista!!!");
		return;
	}

	if(lis->historico == NULL)
	{
		lis->historico = dados;
		return;
	}

	dados->prox = lis->historico;
	lis->historico = dados;
}
lista *desfazer(lista *lis)
{

	if (lis == NULL || lis->historico == NULL || lis->historico->valor == NULL)
	{
		printf("Não existem operações para desfazer!\n");
		return lis;
	}
	ele *no = lis->inicio;
	his *aux = lis->historico;

	if(strcmp(aux->operacao, "REMOVER") == 0)
	{
		ele *registro = criarLinha(aux->valor->valor);
		registro->anterior = aux->valor->anterior;
		registro->prox = aux->valor->prox;
		if(aux->valor->anterior == NULL)
		{
			registro->prox = lis->inicio;
			if(lis->inicio != NULL)
			{
				lis->inicio->anterior = registro;
			}
			lis->inicio = registro;
		}
		else
		{
			while(no != aux->valor->anterior)
			{
				no = no->prox;
			}
			ele *no1 = no->prox;
			no->prox = registro;
			if(no1 != NULL)
			{
				no1->anterior = registro;
			}
			else
			{
				lis->fim = registro;
			}
		}
		lis->historico = aux->prox;
		free(aux->valor);
		free(aux);

		return lis;
	}
	else
	{
		char txt[50];
		strcpy(txt, aux->valor->valor);
		lis->historico = aux->prox;
		free(aux);
		apagar(lis, txt);
		his *aux1 = lis->historico;
		lis->historico = aux1->prox;
		free(aux1->valor);
		free(aux1);
		return lis;
	}
}
void imprimir(lista *lis)
{

	ele *registro = lis->inicio;
	int c = 1;
	while(registro != NULL)
	{
		printf("%d | %s\n", c, registro->valor);
		registro = registro->prox;
		c++;
	}
}
void moverCima(lista *lis, int pos)
{
	if((lis == NULL) || (lis->inicio == NULL) || (pos <= 1))
	{
		printf("Não e possível mover para cima!\n");
		return;
	}

	ele *aux = lis->inicio;
	ele *movAnt = NULL;
	char txt[50];
	int i;
	for(i = 1; (i < pos && aux != NULL); i++)
	{
		movAnt = aux;
		aux = aux->prox;
	}
	if(aux != NULL && movAnt != NULL)
	{
		strcpy(txt, movAnt->valor);
		strcpy(movAnt->valor, aux->valor);
		strcpy(aux->valor, txt);
	}
}
void moverBaixo(lista *lis, int pos)
{
	if((lis == NULL) || (lis->inicio == NULL) || (pos < 1))
	{
		printf("Não e possível mover para baixo!\n");
		return;
	}
	ele *aux = lis->inicio;
	char txt[50];
	int i;
	for(i = 1; (i < pos && aux != NULL); i++)
	{
		aux = aux->prox;
	}
	if(aux != NULL && aux->prox != NULL)
	{
		strcpy(txt, aux->valor);
		strcpy(aux->valor, aux->prox->valor);
		strcpy(aux->prox->valor, txt);
	}
	else
	{
		printf("Já está na última linha\n");
	}
}

void substiuirCont(lista *lis, char valor[50], int pos)
{
	if((lis == NULL) || (lis->inicio == NULL) || (pos < 1))
	{
		printf("Não e possível editar!\n");
		return;
	}
	ele *aux = lis->inicio;
	int i = 1;
	while ( aux != NULL)
	{
		if(i == pos )
		{
			strcpy(aux->valor, valor);
			printf("\nLinha actualizada\n");
			return;
		}
		aux = aux->prox;
		i++;
	}
	printf("\nLinha não existe\n");
}
void duplicar(lista *lis, int pos)
{
	if((lis == NULL) || (lis->inicio == NULL) || (pos < 1))
	{
		printf("Não é possível duplicar!\n");
		return;
	}
	ele *aux = lis->inicio;
	int i = 1;
	while(aux != NULL && i < pos)
	{
		aux = aux->prox;
		i++;
	}
	if(aux == NULL)
	{
		printf("Está linha não existe no texto!!!\n");
	}
	else
	{
		ele *registro = criarLinha(aux->valor);
		registro->prox = aux->prox;
		registro->anterior = aux;
		if(aux->prox != NULL)
		{
			aux->prox->anterior = registro;
		}
		else
		{
			lis->fim = registro;
		}
		aux->prox = registro;
		printf("\nLinha duplicada com sucesso!\n");
	}
}
