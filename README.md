# Relatório da Lista de Contatos da ACME S.A.

**Instituto Federal de São Paulo – Campus Guarulhos (IFSP – GRU)**  
**Curso:** Análise e Desenvolvimento de Sistemas - 2025  
**Aluno:** Luiz Otávio de Oliveira - GU305540X  
**Docente:** Antonio Angelo de Souza Tartaglia  

---

## Resumo

Este relatório apresenta um sistema de gerenciamento de contatos desenvolvido em **C** para a **ACME S.A.**, focado em armazenamento, busca, inserção, edição e remoção de dados.  
A persistência das informações é garantida por salvamento em arquivo binário.  

O sistema utiliza uma lista dinâmica, baseada em código de sala de aula e otimizada para inserção ordenada por código.  
O projeto é modular, com arquivos dedicados à lógica principal, declarações de funções e implementações.  

São detalhadas as estruturas de dados, protótipos de funções para manipulação da lista e funcionalidades de carregamento/salvamento.  
O documento também aborda tecnologias, decisões de design, usabilidade via console e sugere melhorias futuras.  

**Palavras-chave:** Gerenciamento de contatos; Linguagem C; Lista dinâmica; Persistência de dados; Estrutura de dados.

---

## Abstract

This report presents a **C-based contact management system** for **ACME S.A.**, focused on data storage, search, insertion, editing, and removal.  
Data persistence is ensured via binary file saving.  

The system employs a dynamic linked list, based on classroom code and optimized for ordered insertion by code.  
The project is modular, with dedicated files for main logic, function declarations, and implementations.  

Data structures, list manipulation function prototypes, and loading/saving functionalities are detailed.  
The document also discusses technologies, design decisions, console-based usability, and suggests future improvements.  

**Keywords:** Contact management; C language; Linked list; Data persistence; Data structure.

---

## Sumário

1. [Visão Geral do Sistema](#1-visão-geral-do-sistema)  
2. [Tecnologias Utilizadas](#2-tecnologias-utilizadas)  
3. [Estrutura do Projeto](#3-estrutura-do-projeto)  
4. [Detalhamento dos Arquivos e Funções](#4-detalhamento-dos-arquivos-e-funções)  
   - [4.1 listaContatos.h](#41-listacontatosh)  
   - [4.2 listaContatos.c](#42-listacontatosc)  
   - [4.3 main.c](#43-mainc)  
5. [Resultados dos Testes](#5-resultados-dos-testes)  
6. [Problemas e Soluções Durante o Desenvolvimento](#6-problemas-e-soluções-durante-o-desenvolvimento)  
7. [Como Utilizar o Programa](#7-como-utilizar-o-programa)  

---

## 1. Visão Geral do Sistema

O sistema de gerenciamento de contatos desenvolvido em **C** permite:  
- Armazenar, visualizar, buscar, inserir, editar e remover contatos.  
- Persistência dos dados em **arquivo binário** (`contatos.bin`).  
- Estrutura de dados principal: **lista dinâmica**, baseada em implementações de sala de aula, otimizada para inserção ordenada por código.

---

## 2. Tecnologias Utilizadas

- **Linguagem:** C  
- **Bibliotecas Padrão:** `stdio.h`, `stdlib.h`, `string.h`, `ctype.h`  
- **IDE:** Code::Blocks  
- **Compilador:** GCC (GNU Compiler Collection, MinGW no Windows)

---

## 3. Estrutura do Projeto

O projeto é modular, dividido em três arquivos principais:

- **main.c**
  - Ponto de entrada do programa.  
  - Gerencia fluxo de execução (menu de opções).  
  - Interage com o usuário.  
  - Contém funções auxiliares: `limparTela()`, `exibirMenu()`, `pausarParaContinuar()`.  
  - Responsável por carregar/salvar contatos em `contatos.bin`.

- **listaContatos.h**
  - Arquivo de cabeçalho.  
  - Declara estruturas de dados e protótipos de funções.  
  - Estrutura `CLIENTE`.  
  - Define `Lista` como ponteiro para nó da lista encadeada.  

- **listaContatos.c**
  - Implementação de todas as funções declaradas no `.h`.  
  - Gerencia memória da lista (alocação/desalocação).  
  - Implementa inserção ordenada, remoção, busca, edição, exibição.  
  - Persistência em arquivo binário.

---

## 4. Detalhamento dos Arquivos e Funções

### 4.1 listaContatos.h

**Tipos de Dados:**
- `struct cliente` → `CLIENTE`  
  - `codigo`, `nome`, `telefone`, `celular`, `email`, `empresa`, `departamento`
- `typedef struct elemento* Lista` → Ponteiro para nó da lista.

**Funções (Protótipos):**
- Inicialização e Finalização  
  - `Lista* criaLista()`  
  - `void abortaPrograma()`  
  - `void apagaLista(Lista* li)`  

- Verificação e Tamanho  
  - `int tamanhoLista(Lista* li)`  
  - `int listaCheia(Lista* li)`  
  - `int listaVazia(Lista* li)`  

- Manipulação de Contatos  
  - `int insereContatoOrdenado(Lista* li, CLIENTE cl)`  
  - `int removeContatoPorCodigo(Lista* li, int codigo)`  
  - `int consultaContatoPorCodigo(Lista* li, int codigo, CLIENTE* cl_consulta)`  
  - `void buscaContatosPorNome(Lista* li, const char* nomeBusca)`  
  - `int editaContato(Lista* li, int codigo)`  

- Arquivo (Carregar/Salvar)  
  - `int carregaListaDeArquivo(Lista* li, const char* arquivo_contatos)`  
  - `int salvaListaEmArquivo(Lista* li, const char* arquivo_contatos)`  

- Exibição  
  - `void exibeTodosContatos(Lista* li)`

---

### 4.2 listaContatos.c

**Estrutura Interna:**  
- `struct elemento` (ELEM) → contém `CLIENTE` + ponteiro `prox`.  

**Implementação:**  
- Alocação dinâmica com `malloc()` e liberação com `free()`.  
- Lista encadeada simples.  
- Inserção ordenada por `codigo`.  
- Persistência em arquivo binário.  
- Busca *case-insensitive* (`converterParaMinusculas`).  
- Tratamento de entrada com `scanf`, `fgets`, `strcspn`, `getchar()`.

---

### 4.3 main.c

**Funções Auxiliares:**
- `limparTela()` → limpa console.  
- `exibirMenu()` → mostra opções do sistema.  
- `pausarParaContinuar()` → pausa execução até usuário pressionar Enter.  

**Função main():**
- Exibe tela inicial.  
- Cria lista e carrega contatos de `contatos.bin`.  
- Loop principal com `do-while` + `switch-case`.  
- Validação de entradas.  
- Salva lista em arquivo ao encerrar.  
- Libera memória com `apagaLista()`.  

---

## 5. Resultados dos Testes

- **Inserção:** contatos ordenados corretamente, duplicatas bloqueadas.  
- **Exibição/Busca:** resultados corretos, incluindo busca *case-insensitive*.  
- **Edição/Remoção:** funcionando conforme esperado.  
- **Persistência:** dados salvos e carregados corretamente em `contatos.bin`.  

Sistema validado e funcional.

---

## 6. Problemas e Soluções Durante o Desenvolvimento

- **Entrada irregular (`scanf` + `fgets`)** → corrigido com `getchar()` e `strcspn()`.  
- **Códigos duplicados** → verificação na inserção.  
- **Busca por nome case-sensitive** → padronização para minúsculas.  
- **Gerenciamento de memória** → validação de `malloc()` e liberação completa com `apagaLista()`.

---

## 7. Como Utilizar o Programa

1. Execute o arquivo compilado.  
2. Use o menu principal:  
   - **1.** Inserir novo contato  
   - **2.** Exibir todos os contatos  
   - **3.** Buscar por código  
   - **4.** Buscar por nome  
   - **5.** Editar contato  
   - **6.** Remover contato  
   - **7.** Sair (salvando em `contatos.bin`)  
3. Pressione **Enter** quando solicitado para continuar.  

---
