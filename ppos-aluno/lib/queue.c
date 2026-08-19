// PingPongOS - PingPong Operating System
// Prof. Carlos A. Maziero, DINF UFPR
// Versão 2.1 -- 07/2026

// Este arquivo PODE/DEVE ser alterado.

// Implementação do TAD fila genérica
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "queue.h"

// Estrutura básica de nodo da fila
struct queue_node {
    void *item;
    struct queue_node *next;
};

// "Gerenciador" da fila
struct queue_t {
    struct queue_node *head;
    struct queue_node *tail;
    struct queue_node *itr;
    int size;
};

// Cria uma fila inicialmente vazia.
// Retorno: ponteiro p/ a nova fila
//          NULL se houver erro
struct queue_t *queue_create() {
    struct queue_t *new_queue;

    new_queue = malloc (sizeof(struct queue_t));
    if (new_queue == NULL) 
        return NULL;
    
    new_queue->head = NULL;
    new_queue->tail = NULL;
    new_queue->itr = NULL;
    new_queue->size = 0;

    return new_queue;
}

// Destroi uma fila, liberando a memória alocada por ela.
// IMPORTANTE: os itens apontados pela fila NÃO devem ser liberados,
// pois a aplicação que os criou e pôs na fila é responsável por eles.
// Retorno: NOERROR ou ERROR (se a fila não existir)
int queue_destroy(struct queue_t *queue) {
    struct queue_node *ptr;
    struct queue_node *ptr_next;

    if (queue == NULL)
        return ERROR;

    ptr = queue->head;
    while (ptr != NULL) {
        ptr_next = ptr->next;
        free(ptr);
        ptr = ptr_next;
    }

    free(queue);

    return NOERROR;
}

// Adiciona um item no fim da fila; ajusta o iterador para ele
// se for o primeiro item (ou seja, se a fila estiver vazia).
// Retorno: NOERROR ou ERROR (se fila ou item não existir)
int queue_add(struct queue_t *queue, void *item) {
    struct queue_node *ptr;
    struct queue_node *new;

    if (queue == NULL || item == NULL)
        return ERROR;

    // Cria novo nodo
    new = malloc(sizeof(struct queue_node));
    if (new == NULL)
        return ERROR;

    new->item = item;
    new->next = NULL;

    // Primeiro elemento
    if (queue->size == 0) {
        queue->head = new;
        queue->tail = new;
        queue->itr = new;
    }
    // Caso geral adiciona no fim
    else {
        ptr = queue->tail;
        queue->tail = new;
        ptr->next = new;
    }
    
    (queue->size)++;
    return NOERROR;
}

// Retira da fila o item com o valor indicado; se o item estiver
// em mais de uma posição da fila, retira apenas da primeira posição
// encontrada; se o item estiver apontado pelo iterador, este avança
// para o próximo item da fila (ou para NULL, se for o último).
// Retorno: NOERROR ou ERROR (não encontrou ou outro erro).
int queue_del(struct queue_t *queue, void *item) {
    struct queue_node *ptr;
    struct queue_node *old = NULL;

    if (queue == NULL || item == NULL)
        return ERROR;

    ptr = queue->head;
    while (ptr != NULL) {
        if (ptr->item == item)
            break;

        old = ptr;
        ptr = ptr->next;
    }

    // Achou
    if (ptr != NULL && ptr->item == item) {
        // Corrigindo itr
        if (queue->itr == ptr)
            queue->itr = queue->itr->next;
    
        // Ajustes da gerencia da fila
        if (queue->head == ptr) {
            queue->head = ptr->next;
        }
        if (queue->tail == ptr) {
            queue->tail = old;
        }

        // Ajuste do ponteiro do nodo anterior
        if (old != NULL)
            old->next = ptr->next;

        (queue->size)--;
        free (ptr);

        return NOERROR;
    }

    return ERROR;
}

// Informa se o item indicado está na fila.
// Retorno: true/false (error: false).
bool queue_has(struct queue_t *queue, void *item) {
    struct queue_node *ptr;

    if (queue == NULL || item == NULL)
        return false;

    ptr = queue->head;
    while (ptr != NULL) {
        if (ptr->item == item)
            return true;

        ptr = ptr->next;
    }

    return false;
}

// Informa o número de itens na fila.
// Retorno: número de itens na fila (>= 0)
//          ERROR se a fila não existir
int queue_size(struct queue_t *queue) {
    if (queue == NULL)
        return ERROR;

    return queue->size;
}

// Põe o iterador no início da fila.
// Retorno: ptr para o item apontado pelo iterador
//          NULL se a fila estiver vazia ou não existir
void *queue_head(struct queue_t *queue) {
    if (queue == NULL || queue->size == 0)
        return NULL;

    queue->itr = queue->head;
    return queue->itr->item;
}

// Avança o iterador ao próximo item na fila.
// Retorno: ptr para o item apontado pelo iterador após avançar
//          NULL se o iterador passou do último item da fila
//          NULL se a fila estiver vazia ou não existir
void *queue_next(struct queue_t *queue) {
    if (queue == NULL || queue->size == 0)
        return NULL;

    queue->itr = queue->itr->next;
    
    // se o iterador passou do último item da fila
    if (queue->itr == NULL)
        return NULL;

    return queue->itr->item;
}

// Informa o item atualmente sob o iterador na fila.
// Retorno: ptr para o item apontado pelo iterador
//          NULL se a fila estiver vazia ou não existir
//          NULL se o iterador passou do fim da fila
void *queue_item(struct queue_t *queue) {
    if (queue == NULL || queue->size == 0)
        return NULL;

    // se o iterador passou do fim da fila
    if (queue->itr == NULL)
        return NULL;

    return queue->itr->item;
}

// Imprime os elementos de uma fila; a função externa "func"
// deve ser chamada para imprimir cada item.
// Exemplos de saída, com name == "Frutas":
// Frutas: [ banana pera ameixa uva ] (4 items)
// Frutas: [ ] (0 items)
// Frutas: undef   se queue == NULL
// Frutas: [ undef undef undef ] (3 items)  se func == NULL
void queue_print(char *name, struct queue_t *queue, void(func)(void *)) {
    struct queue_node *ptr;

    if (queue == NULL) {
        printf ("%s: undef\n", name);
        return;
    }
    if (queue->size == 0) {
        printf ("%s: [ ] (0 items)\n", name);
        return;
    }

    printf ("%s: [", name);
    ptr = queue->head;
    while (ptr != NULL) {
        printf(" ");
        if (func == NULL)
            printf ("undef");
        else
            func (ptr->item);

        ptr = ptr->next;
    }
    printf (" ] (%d items)\n", queue->size);
}
