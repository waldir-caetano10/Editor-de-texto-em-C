#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "EditorTexto.c"
#include <locale.h>

int main()
{
	setlocale(LC_ALL,"");
	lista* doc = criarLista();
	char line[50];
	ele *no = (ele*)malloc(sizeof(ele));
	no->anterior = NULL;
	no->prox = NULL;
	int resposta, pos,pos2;
	printf("Digite o texto inicial: ");
	fgets(no->valor, 50, stdin);
	no->valor[strcspn(no->valor, "\n")] = '\0';
	if(strcmp(no->valor,"")!=0){
		inserirDepois(doc, no->valor);	
	}
	do
	{
		system("cls");

		printf("Seja Bem vindo ao Editor de Texto simples\n");
		printf("1- Inserir nova linha antes do cursor\n");
		printf("2- Inserir nova linha depois do cursor\n");
		printf("3- Mover pra cima\n");
		printf("4- Mover pra baixo\n");
		printf("5- Apagar linha actual\n");
		printf("6- Substituir conteudo da linha\n");
		printf("7- Duplicar linha actual\n");
		printf("8- Trocar duas linhas adjacentes\n");
		printf("9- Desfazer ultima remoção ou inserção\n");
		printf("10- Terminar programa!\n");
		printf("\n----------------------------------------------------\n");
		imprimir(doc);
		printf("\n-----------------------------------------------------\n\n\n");
		printf("Escolha uma opção: ");

		scanf("%d", &resposta);
		getchar();
		switch(resposta)
		{


		case 1:
			printf("Digite o texto para inserir antes: ");
			fgets(no->valor, 50, stdin);
			no->valor[strcspn(no->valor, "\n")] = '\0';
			if(strcmp(no->valor,"")!=0){
				inserirAntes(doc, no->valor);	
			}
			break;

		case 2:
			printf("Digite o texto para inserir depois: ");
			fgets(no->valor, 50, stdin);
			no->valor[strcspn(no->valor, "\n")] = '\0';
			if(strcmp(no->valor,"")!=0){
				inserirDepois(doc, no->valor);	
			}
			break;

		case 3:
			printf("Digite o número da linha para mover para cima: ");
			scanf("%d", &pos);
			getchar();
			moverCima(doc, pos);
			break;

		case 4:
			printf("Digite o número da linha para mover para baixo: ");
			scanf("%d", &pos);
			getchar();
			moverBaixo(doc, pos);
			break;
		case 5:
			printf("Digite o número da linha que deseja apagar: ");
			scanf("%d", &pos);
			getchar();
			apagar(doc, pos);
			system("pause");
			break;

		case 6:
			printf("Digite o número da linha para editar: ");
			scanf("%d", &pos);
			getchar();
			printf("Digite o conteúdo novo: ");
			fgets(line, 50, stdin);
			line[strcspn(line, "\n")] = '\0';
			substiuirCont(doc, line, pos);
			system("pause");
			break;

		case 7:
			printf("Digite o número da linha para duplicar: ");
			scanf("%d", &pos);
			getchar();
			duplicar(doc, pos);
			break;

		case 8:
			printf("Digite o número da primeira linha: ");
			scanf("%d", &pos);
			getchar();
			printf("Digite o número da segunda linha (adjacente): ");
			scanf("%d", &pos2);
			getchar();
			trocaAdjacente(doc, pos, pos2);
			system("pause");
			break;

		case 9:
			doc = desfazer(doc);
			printf("Última ação desfeita!\n");
			system("pause");
			break;

		case 10:
			printf("\nEncerrando o editor...\n");
			break;

		default:
			printf("\nResposta Inválida!\n");
			system("pause");
			break;
		}

	}
	while(resposta != 10);

	free(no);
	return 0;
}
