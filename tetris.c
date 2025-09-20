#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

typedef struct
{
    char tipo;
    int id;
} Peca;

typedef struct
{
    Peca itens[TAM_FILA];
    int frente, tras;
} Fila;

void inicializarFila(Fila *f)
{
    f->frente = 0;
    f->tras = 0;
}

int filaCheia(Fila *f)
{
    return ((f->tras + 1) % TAM_FILA == f->frente);
}

int filaVazia(Fila *f)
{
    return (f->frente == f->tras);
}

void enfileirar(Fila *f, Peca p)
{
    if (!filaCheia(f))
    {
        f->itens[f->tras] = p;
        f->tras = (f->tras + 1) % TAM_FILA;
    }
}

Peca desenfileirar(Fila *f)
{
    Peca p = {'?', -1};
    if (!filaVazia(f))
    {
        p = f->itens[f->frente];
        f->frente = (f->frente + 1) % TAM_FILA;
    }
    return p;
}

typedef struct
{
    Peca itens[TAM_PILHA];
    int topo;
} Pilha;

void inicializarPilha(Pilha *p)
{
    p->topo = -1;
}

int pilhaVazia(Pilha *p)
{
    return (p->topo == TAM_PILHA - 1);
}

int pilhaCheia(Pilha *p)
{
    return (p->topo == TAM_PILHA - 1);
}

void empilhar(Pilha *p, Peca x)
{
    if (!pilhaCheia(p))
    {
        p->topo++;
        p->itens[p->topo] = x;
    }
}

Peca desempilhar(Pilha *p)
{
    Peca x = {'?', -1};
    if (!pilhaVazia(p))
    {
        x = p->itens[p->topo];
        p->topo--;
    }
    return x;
}

Peca gerarPeca(int id)
{
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca p;
    p.tipo = tipos[rand() % 4];
    p.id = id;
    return p;
}

void exibirEstado(Fila *fila, Pilha *pilha)
{
    printf("\nEstado atual:");

    printf("Fila de peças:\t");
    int i = fila->frente;
    while (i != fila->tras)
    {
        printf("[%c %d] ", fila->itens[i].tipo, fila->itens[i].id);
        i = (i + 1) % TAM_FILA;
    }
    printf("\n");

    printf("Pilha de reserva (Topo -> Base):\t");
    for (int j = pilha->topo; j >= 0; j--)
    {
        printf("[%c %d] ", pilha->itens[j].tipo, pilha->itens[j].id);
    }
    printf("\n");
}

void trocarFrentePilha(Fila *fila, Pilha *pilha)
{
    if (!filaVazia(fila) && !pilhaVazia(pilha))
    {
        Peca temp = fila->itens[fila->frente];
        fila->itens[fila->frente] = pilha->itens[pilha->topo];
        pilha->itens[pilha->topo] = temp;
        printf("Troca realizada entre a frente da fila e o topo da fila");
    }
    else
    {
        printf("Não é possivel trocar, filha ou pilha vazia");
    }
}

void trocarTres(Fila *fila, Pilha *pilha)
{
    int numFila = (fila->tras - fila->frente + TAM_FILA) % TAM_FILA;
    int numPila = pilha->topo + 1;

    if (numFila >= 3 && numPila >= 3)
    {
        for (int i = 0; i < 3; i++)
        {
            int idxFila = (fila->frente + i) % TAM_FILA;

            Peca temp = fila->itens[idxFila];
            fila->itens[idxFila] = pilha->itens[pilha->topo - i];
            pilha->itens[pilha->topo - i] = temp;
        }
        printf("Troca realizada entre 3 primeiras peças da fila e 3 peças da pilha.\n");
    }
    else
    {
        printf("Não há peças suficientes na fila ou pilha para troca múltipla.\n");
    }
}

int main()
{
    srand(time(NULL));
    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    int contador = 0;

    for (int i = 0; i < TAM_FILA - 1; i++)
    {
        enfileirar(&fila, gerarPeca(contador++));
    }

    int opcao;
    do
    {
        exibirEstado(&fila, &pilha);

        printf("\nMenu:\n");
        printf("1 - Jogar peça (tirar da fila)\n");
        printf("2 - Reservar peça (fila -> pilha)\n");
        printf("3 - Usar peça reservada (tirar da pilha)\n");
        printf("4 - Trocar peça da frente da fila com o topo da pilha\n");
        printf("5 - Troca múltipla (3 primeiras da fila <-> 3 da pilha)\n");

        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1)
        {

            Peca jogada = desenfileirar(&fila);
            printf("Peça jogada: [%c %d]\n", jogada.tipo, jogada.id);
            enfileirar(&fila, gerarPeca(contador++));
        }
        else if (opcao == 2)
        {
            if (!pilhaCheia(&pilha))
            {
                Peca reserva = desenfileirar(&fila);
                empilhar(&pilha, reserva);
                printf("Peça reservada: [%c %d]\n", reserva.tipo, reserva.id);
                enfileirar(&fila, gerarPeca(contador++));
            }
            else
            {
                printf("Pilha cheia! Não é possível reservar.\n");
            }
        }
        else if (opcao == 3)
        {
            if (!pilhaVazia(&pilha))
            {
                Peca usada = desempilhar(&pilha);
                printf("Peça reservada usada: [%c %d]\n", usada.tipo, usada.id);
            }
            else
            {
                printf("Pilha vazia! Nenhuma peça para usar.\n");
            }
        }
        else if (opcao == 4)
        {
            trocarFrentePilha(&fila, &pilha);
        }
        else if (opcao == 5)
        {
            trocaTres(&fila, &pilha);
        }

    } while (opcao != 0);

    return 0;
}