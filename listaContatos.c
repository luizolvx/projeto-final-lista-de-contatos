#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "listaContatos.h"

// Define a estrutura de cada nó da lista, guardando os dados do cliente e o ponteiro para o próximo.
struct elemento {
    CLIENTE dados;
    struct elemento *prox;
};

typedef struct elemento ELEM;

/* CRIANDO A LISTA */
Lista *criaLista() {
    Lista *li;
    li = (Lista*) malloc(sizeof(Lista));
    if (li != NULL) {
        *li = NULL;
    }
    return li;
}

void abortaPrograma() {
    printf("ERRO! Lista nao foi alocada, ");
    printf("programa sera encerrado...\n\n\n");
    system("pause");
    exit(1);
}

/* Liberando a Lista */
void apagaLista(Lista *li) {
    if (li != NULL) {
        ELEM *no;
        while ((*li) != NULL) {
            no = *li;
            *li = (*li)->prox;
            free(no);
        }
        free(li);
    }
}

/* Tamanho da Lista */
int tamanhoLista(Lista *li) {
    if (li == NULL) {
        return 0;
    }
    int acum = 0;
    ELEM *no = *li;
    while (no != NULL) {
        acum++;
        no = no->prox;
    }
    return acum;
}

/* Lista Cheia */
int listaCheia(Lista *li) {
    if (li == NULL) {
        return 0;
    }
    return 0;
}

/* Lista Vazia */
int listaVazia(Lista *li) {
    if (li == NULL) {
        return 1;
    }
    if (*li == NULL) {
        return 1;
    }
    return 0;
}

/* Insercao de novo contato (ordenado por codigo) */
int insereContatoOrdenado(Lista *li, CLIENTE cl) {
    if (li == NULL) {
        abortaPrograma();
    }

    /// VERIFICACAO DE DUPLICIDADE
    ELEM *temp_no = *li;
    while (temp_no != NULL) {
        if (temp_no->dados.codigo == cl.codigo) {
            printf("ERRO: Contato com o codigo %d ja existe. Nao foi possivel inserir.\n", cl.codigo);
            return 0;
        }
        temp_no = temp_no->prox;
    }

    ELEM *novo_no = (ELEM*) malloc(sizeof(ELEM));
    if (novo_no == NULL) {
        printf("ERRO: Falha na alocacao de memoria para novo contato.\n");
        return 0;
    }

    novo_no->dados = cl;

    if (listaVazia(li) || cl.codigo < (*li)->dados.codigo) {
        novo_no->prox = (*li);
        *li = novo_no;
    } else {
        ELEM *anterior = NULL;
        ELEM *atual = *li;
        while (atual != NULL && atual->dados.codigo < cl.codigo) {
            anterior = atual;
            atual = atual->prox;
        }
        novo_no->prox = atual;
        anterior->prox = novo_no;
    }
    return 1;
}

/* Remocao de um contato (por codigo) */
int removeContatoPorCodigo(Lista *li, int codigo) {
    if (li == NULL || *li == NULL) {
        return 0;
    }

    ELEM *anterior = NULL;
    ELEM *atual = *li;

    while (atual != NULL && atual->dados.codigo != codigo) {
        anterior = atual;
        atual = atual->prox;
    }

    // Contato não existe
    if (atual == NULL) {
        return 0;
    }

    if (anterior == NULL) {
        *li = atual->prox;
    } else {
        anterior->prox = atual->prox;
    }

    free(atual);
    return 1;
}

/* Busca e exibição por codigo */
int consultaContatoPorCodigo(Lista *li, int codigo, CLIENTE *cl_consulta) {
    if (li == NULL || *li == NULL) {
        return 0;
    }
    ELEM *no = *li;
    while (no != NULL && no->dados.codigo != codigo) {
        no = no->prox;
    }
    if (no == NULL) {
        return 0; // Contato nao existe
    } else {
        *cl_consulta = no->dados;
        return 1;
    }
}

// Converte a string de 'entrada_str' para minúsculas e salva em 'saida_str'.
void converterParaMinusculas(char *saida_str, const char *entrada_str) {
    int i = 0;
    while (entrada_str[i] != '\0') {
        saida_str[i] = (char)tolower((unsigned char)entrada_str[i]);
        i++;
    }
    saida_str[i] = '\0'; // Confere se é o fim da string
}


/* Busca e exibe por nome (mostra todos os encontrados) */
void buscaContatosPorNome(Lista *li, const char *nomeBusca) {
    if (li == NULL || *li == NULL) {
        printf("A lista de contatos esta vazia.\n");
        return;
    }

    int encontrados = 0;
    ELEM *no = *li;

    // Buffers temporarios para as strings em minusculas
    char nome_contato_lower[100];
    char nome_busca_lower[100];

    converterParaMinusculas(nome_busca_lower, nomeBusca);

    printf("\n=== Contatos Encontrados Com o Nome (\"%s\") ===\n", nomeBusca);
    if (strlen(nome_busca_lower) == 0) {
        printf("Digite um nome para buscar contatos.\n");
    }

    while (no != NULL) {
        // Converte o nome do contato atual para minusculas temporariamente
        converterParaMinusculas(nome_contato_lower, no->dados.nome);

        // Usa strstr para procurar a substring em minusculas
        if (strlen(nome_busca_lower) > 0 && strstr(nome_contato_lower, nome_busca_lower) != NULL) {
            printf("======================================\n");
            printf("Codigo: %d\n", no->dados.codigo);
            printf("Nome: %s\n", no->dados.nome);
            printf("Telefone Fixo: %s\n", no->dados.telefone);
            printf("Celular: %s\n", no->dados.celular);
            printf("Email: %s\n", no->dados.email);
            printf("Empresa: %s\n", no->dados.empresa);
            printf("Departamento: %s\n", no->dados.departamento);
            encontrados++;
        }
        no = no->prox;
    }

    if (encontrados == 0) {
        printf("Nenhum contato encontrado com o nome \"%s\".\n", nomeBusca);
    }
    printf("======================================\n");
}


/* Edicao de um contato (localizado por codigo) */
int editaContato(Lista *li, int codigo) {
    if (li == NULL || *li == NULL) {
        printf("A lista de contatos esta vazia.\n");
        return 0;
    }

    ELEM *no = *li;
    while (no != NULL && no->dados.codigo != codigo) {
        no = no->prox;
    }

    if (no == NULL) {
        printf("Contato com o codigo %d nao encontrado para edicao.\n", codigo);
        return 0;
    }

    printf("\n=== EDITANDO CONTATO (Codigo: %d) ===\n", no->dados.codigo);

    printf("Nome atual: %s\n", no->dados.nome);
    printf("Novo Nome (deixe em branco para manter): ");
    char novo_nome[100];
    fgets(novo_nome, sizeof(novo_nome), stdin);
    novo_nome[strcspn(novo_nome, "\n")] = 0;
    if (strlen(novo_nome) > 0) {
        strcpy(no->dados.nome, novo_nome);
    }

    printf("Telefone Fixo atual: %s\n", no->dados.telefone);
    printf("Novo Telefone Fixo (deixe em branco para manter): ");
    char novo_telefone[20];
    fgets(novo_telefone, sizeof(novo_telefone), stdin);
    novo_telefone[strcspn(novo_telefone, "\n")] = 0;
    if (strlen(novo_telefone) > 0) {
        strcpy(no->dados.telefone, novo_telefone);
    }

    printf("Celular atual: %s\n", no->dados.celular);
    printf("Novo Celular (deixe em branco para manter): ");
    char novo_celular[20];
    fgets(novo_celular, sizeof(novo_celular), stdin);
    novo_celular[strcspn(novo_celular, "\n")] = 0;
    if (strlen(novo_celular) > 0) {
        strcpy(no->dados.celular, novo_celular);
    }

    printf("Email atual: %s\n", no->dados.email);
    printf("Novo Email (deixe em branco para manter): ");
    char novo_email[100];
    fgets(novo_email, sizeof(novo_email), stdin);
    novo_email[strcspn(novo_email, "\n")] = 0;
    if (strlen(novo_email) > 0) {
        strcpy(no->dados.email, novo_email);
    }

    printf("Empresa atual: %s\n", no->dados.empresa);
    printf("Nova Empresa (deixe em branco para manter): ");
    char nova_empresa[100];
    fgets(nova_empresa, sizeof(nova_empresa), stdin);
    nova_empresa[strcspn(nova_empresa, "\n")] = 0;
    if (strlen(nova_empresa) > 0) {
        strcpy(no->dados.empresa, nova_empresa);
    }

    printf("Departamento atual: %s\n", no->dados.departamento);
    printf("Novo Departamento (deixe em branco para manter): ");
    char novo_departamento[100];
    fgets(novo_departamento, sizeof(novo_departamento), stdin);
    novo_departamento[strcspn(novo_departamento, "\n")] = 0;
    if (strlen(novo_departamento) > 0) {
        strcpy(no->dados.departamento, novo_departamento);
    }


    printf("Contato editado com sucesso!\n");
    return 1;
}

/* Salva lista em arquivo binario */
int salvaListaEmArquivo(Lista *li, const char *arquivo_contatos ) {
    if (li == NULL) {
        return 0; // Se a lista não existe, não tem o que salvar
    }

    FILE *f = fopen(arquivo_contatos , "wb");
    if (f == NULL) {
        printf("ERRO: Nao foi possivel abrir o arquivo '%s' para salvar.\n", arquivo_contatos );
        system("pause");
        exit(1);
    }

    ELEM *no = *li;
    while (no != NULL) {
        if (fwrite(&(no->dados), sizeof(CLIENTE), 1, f) != 1) {
            printf("ERRO: Nao foi possivel escrever um contato no arquivo '%s'.\n", arquivo_contatos );
            fclose(f);
            system("pause");
            exit(1);
        }
        no = no->prox;
    }

    fclose(f);
    return 1;
}

/* Carrega dados do arquivo binario no inicio do programa */
int carregaListaDeArquivo(Lista *li, const char *arquivo_contatos ) {
    if (li == NULL) {
        abortaPrograma();
    }

    FILE *f = fopen(arquivo_contatos , "rb");
    if (f == NULL) {
        printf("ERRO: Nao foi possivel abrir o arquivo '%s' para carregar.\n", arquivo_contatos );
        system("pause");
        exit(1);
    }

    CLIENTE cl;
    int contatos_carregados = 0;

    while (fread(&cl, sizeof(CLIENTE), 1, f) == 1) {
        if (insereContatoOrdenado(li, cl)) {
            contatos_carregados++;
        } else {
            // Se acontecer uma falha na inserção (como código duplicado) a função "insereContatoOrdenado" trata o erro
        }
    }

    fclose(f);
    return contatos_carregados;
}

/* Exibicao de todos os contatos (relatorio completo) */
void exibeTodosContatos(Lista *li) {
    if (li == NULL) {
        abortaPrograma();
    }
    if (listaVazia(li)) {
        printf("A lista de contatos esta vazia.\n");
        return;
    }

    int num_contatos = tamanhoLista(li);

    printf("\n=== RELATORIO DE TODOS OS CONTATOS (%d Contatos) ===\n", num_contatos);
    ELEM *no = *li;
    while (no != NULL) {
        printf("======================================\n");
        printf("Codigo: %d\n", no->dados.codigo);
        printf("Nome: %s\n", no->dados.nome);
        printf("Telefone Fixo: %s\n", no->dados.telefone);
        printf("Celular: %s\n", no->dados.celular);
        printf("Email: %s\n", no->dados.email);
        printf("Empresa: %s\n", no->dados.empresa);
        printf("Departamento: %s\n", no->dados.departamento);
        no = no->prox;
    }
    printf("======================================\n");
}
