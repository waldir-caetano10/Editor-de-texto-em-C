typedef struct listaCompleta lista;
typedef struct elemento ele;
typedef struct atividades his;


lista *criarLista();
ele *criarLinha(char valor[50]);
void inserirAntes(lista *lis,char valor[50]);
void inserirDepois(lista *lis,char valor[50]);
void apagar(lista *lis, int pos);
void moverCima(lista *lis,int pos);
void moverBaixo(lista *lis,int pos);
void substiuirCont(lista *lis,char valor[50],int pos);
lista *desfazer(lista *lis);
void guardarAtividade(lista *lis, char op[20], ele *info);
void duplicar(lista *lis, int pos);
void trocaAdjacente(lista *lis, int pos1, int pos2);