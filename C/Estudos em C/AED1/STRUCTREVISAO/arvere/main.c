#include <stdio.h>
#include <stdlib.h>

#define MAX 100

// Definição da estrutura de árvore binária
typedef struct arv {
    char info;
    struct arv* esq;
    struct arv* dir;
} Arv;

// Definição da estrutura de pilha
typedef struct pilha {
    Arv* v[MAX]; // Altera o tipo do vetor para Arv*
    int n;
} Pilha;

// Função para criar uma pilha
Pilha* cria_pilha() {
    Pilha* p = (Pilha*) malloc(sizeof(Pilha));
    p->n = 0; // Inicializa com 0 elementos
    return p;
}

// Função para empilhar um elemento
void push(Pilha* p, Arv* x) {
    if (p->n == MAX) {
        printf("Capacidade da pilha estourou.\n");
        exit(1);
    }
    p->v[p->n] = x;
    p->n++;
}

// Função para desempilhar um elemento
Arv* pop(Pilha* p) {
    if (p->n == 0) {
        printf("Pilha vazia.\n");
        exit(1);
    }
    p->n--;
    return p->v[p->n];
}

// Função para verificar se a pilha está vazia
int vazia(Pilha* p) {
    return p->n == 0;
}

// Função iterativa para percorrer a árvore em pré-ordem
void pre_ordem(Arv* a) {
    if (a == NULL) return;

    Pilha* pilha = cria_pilha();
    push(pilha, a);

    while (!vazia(pilha)) {
        Arv* current = pop(pilha);
        printf("%c\n", current->info);

        // Empilhar o filho direito primeiro (para que o esquerdo seja processado primeiro)
        if (current->dir) {
            push(pilha, current->dir);
        }

        // Empilhar o filho esquerdo
        if (current->esq) {
            push(pilha, current->esq);
        }
    }

    free(pilha); // Libera a memória da pilha
}

// Função para criar um nó da árvore
Arv* arv_cria(char c, Arv* sae, Arv* sad) {
    Arv* p = (Arv*) malloc(sizeof(Arv));
    p->info = c;
    p->esq = sae;
    p->dir = sad;
    return p;
}

// Função para liberar a memória da árvore
void arv_libera(Arv* a) {
    if (a != NULL) {
        arv_libera(a->esq);
        arv_libera(a->dir);
        free(a);
    }
}

// Função para inicializar uma árvore
Arv* inicializa() {
    return NULL;
}

int main() {
    Arv* a1 = arv_cria('d', inicializa(), inicializa());
    Arv* a2 = arv_cria('b', inicializa(), a1);
    Arv* a3 = arv_cria('e', inicializa(), inicializa());
    Arv* a4 = arv_cria('f', inicializa(), inicializa());
    Arv* a5 = arv_cria('c', a3, a4);
    Arv* a = arv_cria('a', a2, a5);

    pre_ordem(a);

    arv_libera(a); // Liberação da memória alocada
    return 0;
}
