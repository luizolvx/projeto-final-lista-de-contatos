#ifndef LISTA_CONTATOS_H
#define LISTA_CONTATOS_H

/// Estrutura para um CLIENTE e seus campos
typedef struct cliente {
    int  codigo;
    char nome[100];
    char telefone[20];
    char celular[20];
    char email[100];
    char empresa[100];
    char departamento[50];
} CLIENTE;

/// Ponteiro para elemento da lista
typedef struct elemento* Lista;

/***********************************************
 * Funções de Inicialização e Finalização    *
 ***********************************************/


/// Cria e inicializa uma nova lista de contatos vazia.
/// Retorna um ponteiro para a lista criada ou NULL em caso de erro.
Lista* criaLista();


/// Encerra o programa em caso de erro grave.
void abortaPrograma();


/// Libera toda a memória alocada por cada nó da lista.
void apagaLista(Lista* li);



/***********************************************
 * Funções de Verificação e Tamanho da Lista *
 ***********************************************/


/// Retorna o número de contatos atualmente na lista.
int tamanhoLista(Lista* li);


/// Verifica se a lista está cheia (sempre retorna 0 para lista encadeada).
int listaCheia(Lista* li);


/// Verifica se a lista está vazia. Retorna 1 se vazia, 0 caso contrário.
int listaVazia(Lista* li);


/***********************************************
 * Funções de Manipulação de Contatos        *
 ***********************************************/


/// Insere um novo contato na lista, mantendo a ordem por código e evitando duplicidade.
/// Retorna 1 em caso de sucesso, 0 se o contato já existe ou erro.
int insereContatoOrdenado(Lista* li, CLIENTE cl);


/// Remove um contato da lista com base no código informado.
/// Retorna 1 em caso de sucesso, 0 se o contato não for encontrado.
int removeContatoPorCodigo(Lista* li, int codigo);


/// Busca um contato pelo código e preenche a estrutura 'cl_consulta' com os dados do contato.
/// Retorna 1 se o contato for encontrado, 0 caso contrário.
int consultaContatoPorCodigo(Lista* li, int codigo, CLIENTE* cl_consulta);


/// Busca contatos por nome e exibe todos os correspondentes.
void buscaContatosPorNome(Lista* li, const char* nomeBusca);


/// Edita os dados de um contato existente, localizado pelo código.
/// Retorna 1 em caso de sucesso, 0 se o contato não for encontrado.
int editaContato(Lista* li, int codigo);


/***********************************************
 * Funções de Arquivo (Carregar/Salvar)      *
 ***********************************************/


/// Carrega contatos de um arquivo binário para a lista.
/// Retorna o número de contatos carregados.
int carregaListaDeArquivo(Lista* li, const char* arquivo_contatos);


/// Salva todos os contatos da lista em um arquivo binário.
/// Retorna 1 em caso de sucesso, 0 em caso de falha.
int salvaListaEmArquivo(Lista* li, const char* arquivo_contatos);


/***********************************************
 * Funções de Exibição de Dados              *
 ***********************************************/


/// Exibe todos os contatos atualmente na lista.
void exibeTodosContatos(Lista* li);

#endif // LISTA_CONTATOS_H
