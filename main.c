#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "listaContatos.h"


void limparTela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}


void exibirMenu() {
    printf("\n=== MENU DE OPCOES ===\n");
    printf("1. Inserir novo contato\n");
    printf("2. Exibir todos os contatos\n");
    printf("3. Buscar e exibir contato por codigo\n");
    printf("4. Buscar e exibir contatos por nome\n");
    printf("5. Editar contato por codigo\n");
    printf("6. Remover contato por codigo\n");
    printf("7. Sair (Salvar dados)\n");
    printf("======================\n");
    printf("Escolha uma opcao: ");
}

void pausarParaContinuar() {
    printf("\nPressione Enter para continuar...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    getchar();
}


int main() {
    Lista *minha_lista_contatos; // Ponteiro para a cabeca da lista
    int opcao;
    const char *arquivo_contatos  = "contatos.bin";

    printf("\t\t\t\t========================================================\n");
    printf("\t\t\t\t\t Lista de Contatos da empresa ACME S.A.\n");
    printf("\t\t\t\t========================================================\n");
    pausarParaContinuar();
    limparTela();

    // Cria a lista dinamicamente
    minha_lista_contatos = criaLista();
    if (minha_lista_contatos == NULL) {
        abortaPrograma();
    }

    // Carregar dados do arquivo binario ao iniciar o programa
    carregaListaDeArquivo(minha_lista_contatos, arquivo_contatos );


    do {
        limparTela();
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida. Por favor, digite um numero.\n");
            while (getchar() != '\n');
            pausarParaContinuar();
            continue;
        }
        while (getchar() != '\n');

        limparTela();
        switch (opcao) {
            case 1: { // Inserir novo contato
                CLIENTE novo_contato;
                printf("\n=== INSERIR NOVO CONTATO ===\n");
                printf("Codigo: ");
                if (scanf("%d", &novo_contato.codigo) != 1) {
                    printf("Digite um Numero. A insercao falhou.\n");
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');

                printf("Nome: ");
                fgets(novo_contato.nome, sizeof(novo_contato.nome), stdin);
                novo_contato.nome[strcspn(novo_contato.nome, "\n")] = 0;

                printf("Telefone Fixo: ");
                fgets(novo_contato.telefone, sizeof(novo_contato.telefone), stdin);
                novo_contato.telefone[strcspn(novo_contato.telefone, "\n")] = 0;

                printf("Celular: ");
                fgets(novo_contato.celular, sizeof(novo_contato.celular), stdin);
                novo_contato.celular[strcspn(novo_contato.celular, "\n")] = 0;

                printf("Email: ");
                fgets(novo_contato.email, sizeof(novo_contato.email), stdin);
                novo_contato.email[strcspn(novo_contato.email, "\n")] = 0;

                printf("Empresa: ");
                fgets(novo_contato.empresa, sizeof(novo_contato.empresa), stdin);
                novo_contato.empresa[strcspn(novo_contato.empresa, "\n")] = 0;

                printf("Departamento: ");
                fgets(novo_contato.departamento, sizeof(novo_contato.departamento), stdin);
                novo_contato.departamento[strcspn(novo_contato.departamento, "\n")] = 0;

                if (insereContatoOrdenado(minha_lista_contatos, novo_contato)) {
                    printf("\nContato inserido com sucesso!\n");
                } else {
                    printf("Nao foi possivel inserir o contato (verifique o codigo).\n");
                }
                break;
            }
            case 2: { // Exibir todos os contatos
                exibeTodosContatos(minha_lista_contatos);
                break;
            }
            case 3: { // Buscar e exibir contato por codigo
                int codigo_busca;
                CLIENTE contato_encontrado;
                printf("\n=== BUSCAR CONTATO POR CODIGO ===\n");
                printf("Digite o codigo do contato: ");
                if (scanf("%d", &codigo_busca) != 1) {
                    printf("Entrada invalida. Por favor, digite um numero.\n");
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');

                if (consultaContatoPorCodigo(minha_lista_contatos, codigo_busca, &contato_encontrado)) {
                    printf("\n===========================================\n");
                    printf("\tFicha de Contato (Codigo: %d) \n", contato_encontrado.codigo);
                    printf("===========================================\n");
                    printf("Codigo: %d\n", contato_encontrado.codigo);
                    printf("Nome: %s\n", contato_encontrado.nome);
                    printf("Telefone Fixo: %s\n", contato_encontrado.telefone);
                    printf("Celular: %s\n", contato_encontrado.celular);
                    printf("Email: %s\n", contato_encontrado.email);
                    printf("Empresa: %s\n", contato_encontrado.empresa);
                    printf("Departamento: %s\n", contato_encontrado.departamento);
                    printf("===========================================\n");
                } else {
                    printf("Contato com o codigo %d nao encontrado.\n", codigo_busca);
                }
                break;
            }
            case 4: { // Buscar e exibir contatos por nome
                char nome_busca[100];
                printf("\n=== BUSCAR CONTATOS POR NOME ===\n");
                printf("Digite o nome a ser buscado: ");
                fgets(nome_busca, sizeof(nome_busca), stdin);
                nome_busca[strcspn(nome_busca, "\n")] = 0;

                buscaContatosPorNome(minha_lista_contatos, nome_busca);
                break;
            }
            case 5: { // Editar contato por codigo
                int codigo_edicao;
                printf("\n=== EDITAR CONTATO POR CODIGO ===\n");
                printf("Digite o codigo do contato a ser editado: ");
                if (scanf("%d", &codigo_edicao) != 1) {
                    printf("Valor invalido. Por favor, digite um numero.\n");
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');

                editaContato(minha_lista_contatos, codigo_edicao);
                break;
            }
            case 6: { // Remover contato por codigo
                int codigo_remocao;
                printf("\n=== REMOVER CONTATO POR CODIGO ===\n");
                printf("Digite o codigo do contato a ser removido: ");
                if (scanf("%d", &codigo_remocao) != 1) {
                    printf("Entrada invalida. Por favor, digite um numero.\n");
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');

                if (removeContatoPorCodigo(minha_lista_contatos, codigo_remocao)) {
                    printf("Contato com codigo %d removido com sucesso!\n", codigo_remocao);
                } else {
                    printf("Esse Contato Nao existe.\n");
                }
                break;
            }
            case 7: { // Sair salvando os dados)
                break;
            }
            default: {
                printf("Opcao invalida. Tente novamente.\n");
                break;
            }
        }

        if (opcao != 7) {
            pausarParaContinuar();
        }

    } while (opcao != 7);

    printf("\nSaindo do programa. Salvando contatos...\n");
    if (salvaListaEmArquivo(minha_lista_contatos, arquivo_contatos )) {
        printf("Contatos salvos com sucesso em %s!\n", arquivo_contatos );
    } else {
        printf("Erro ao salvar contatos em %s.\n", arquivo_contatos );
    }

    // Liberar toda a memoria alocada pela lista antes de encerrar o programa
    apagaLista(minha_lista_contatos);
    printf("Memoria liberada. Programa encerrado.\n");

    return 0;
}
