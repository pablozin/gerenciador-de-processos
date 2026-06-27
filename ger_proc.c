/**********************************************************************
* Componente Curricular: Laboratório de Algoritmos
* Projeto Final: Gerenciador de Processos
* Turma: 01
*
* Matrícula, Integrantes e Responsabilidades:
* 1. 2025022561 - Pablo Rubens de Moura (Responsável por: Tudo)
**********************************************************************/

#include <stdio.h>
#include <string.h>

#define MAX_PROCESSOS 2

typedef struct {
    int pid;
    char nome[50];
    int estado; // 1 = ativo, 2 = bloqueado
} Processo;

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int buscarIndice(Processo processos[], int quantidade, int pidBuscado) {
    for (int i = 0; i < quantidade; i++) {
        if (processos[i].pid == pidBuscado) {
            return i;
        }
    }
    return -1;
}

void criarProcesso(Processo processos[], int *quantidade, int *proximoPID) {

    if (*quantidade >= MAX_PROCESSOS) {
        printf("ERRO: Limite de processos atingido\n");
        return;
    }

    Processo novo;

    novo.pid = *proximoPID;
    novo.estado = 1;

    printf("Digite o nome do processo: ");
    limparBuffer();
    scanf("%[^\n]", novo.nome);

    processos[*quantidade] = novo;

    (*quantidade)++;
    (*proximoPID)++;

    printf("Processo criado. PID: %d\n", novo.pid);
}

void listarProcessos(Processo processos[], int quantidade) {

    if (quantidade == 0) {
        printf("Nenhum processo criado\n");
        return;
    }

    printf("\nLISTA DE PROCESSOS\n");

    for (int i = 0; i < quantidade; i++) {
        printf("PID: %d | Nome: %s | Estado: ", processos[i].pid, processos[i].nome);

        if (processos[i].estado == 1) {
            printf("Ativo\n");
        } else {
            printf("Bloqueado\n");
        }
    }
}

// bloqueia um processo 
void atualizarEstado(Processo processos[], int quantidade) {

    int pidBuscado;

    printf("Digite o PID para bloquear: ");

    if (scanf("%d", &pidBuscado) != 1) {
        printf("PID invalido.\n");
        limparBuffer();
        return;
    }

    int indice = buscarIndice(processos, quantidade, pidBuscado);

    if (indice != -1) {
        processos[indice].estado = 2;
        printf("Processo %d bloqueado.\n", pidBuscado);
    } else {
        printf("Processo nao encontrado.\n");
    }
}
 
// desbloqueia um processo bloqueado 
void desbloquearProcesso(Processo processos[], int quantidade) {

    int pidBuscado;

    printf("Digite o PID para desbloquear: ");

    if (scanf("%d", &pidBuscado) != 1) {
        printf("PID invalido.\n");
        limparBuffer();
        return;
    }

    int indice = buscarIndice(processos, quantidade, pidBuscado);

    if (indice != -1) {
        processos[indice].estado = 1;
        printf("Processo %d desbloqueado.\n", pidBuscado);
    } else {
        printf("Processo nao encontrado.\n");
    }
}

// remove um processo 
void deletarProcesso(Processo processos[], int *quantidade) {

    int pidBuscado;

    printf("Digite o PID para apagar: ");

    if (scanf("%d", &pidBuscado) != 1) {
        printf("PID invalido.\n");
        limparBuffer();
        return;
    }

    int indice = buscarIndice(processos, *quantidade, pidBuscado);

    if (indice != -1) {

        for (int j = indice; j < (*quantidade) - 1; j++) {
            processos[j] = processos[j + 1];
        }

        (*quantidade)--;

        printf("Processo apagado.\n");

    } else {
        printf("Processo nao encontrado.\n");
    }
}

void exibirMenu(void) {
    printf("\nGerenciador de processos\n");
    printf("1 - Criar processo\n");
    printf("2 - Listar processos\n");
    printf("3 - Bloquear processo\n");
    printf("4 - Apagar processo\n");
    printf("5 - Desbloquear processo\n");
    printf("6 - Sair\n");
    printf("Escolha: ");
}

int main(void) {

    Processo processos[MAX_PROCESSOS];
    int quantidade = 0;
    int proximoPID = 1;
    int opcao = 0;

    while (opcao != 6) {

        exibirMenu();

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida. Digite apenas numeros\n");
            limparBuffer();
            opcao = 0;
            continue;
        }

        if (opcao == 1) {
            criarProcesso(processos, &quantidade, &proximoPID);

        } else if (opcao == 2) {
            listarProcessos(processos, quantidade);

        } else if (opcao == 3) {
            atualizarEstado(processos, quantidade);

        } else if (opcao == 4) {
            deletarProcesso(processos, &quantidade);

        } else if (opcao == 5) {
            desbloquearProcesso(processos, quantidade);

        } else if (opcao != 6) {
            printf("Opcao invalida\n");
        }
    }

    return 0;
}
