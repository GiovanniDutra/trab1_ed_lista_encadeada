#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TAM_MAX_NOME 50
#define MAX_PESSOAS 110000000


void inserir_inicio(const char* nome, int rg);
void inserir_final(const char* nome, int rg);
void inserir_posicao(const char* nome, int rg, int pos);
void retirar_inicio();
void retirar_final();
void retirar_posicao(int pos);
void encontra_rg(int rg);
void mostra_lista();
void salva_lista(const char* arq);
void ler_lista(const char* arq);

typedef struct Noh {
    char nome[TAM_MAX_NOME];
    int rg;
    struct Noh* prox;
} Noh;

Noh* inicio = NULL;
int tam = 0;
int silencioso = 0;

int main() {
    char nome[TAM_MAX_NOME];
    int rg, posicao;
    char arquivo[100];
    int sistema = 1;
    int opcoes;

    while (sistema) {
        printf("\n-----MENU-----\n");
        printf("1 - Insercao no inicio\n");
        printf("2 - Insercao no final\n");
        printf("3 - Insercao na posicao N\n");
        printf("4 - Retirar do inicio\n");
        printf("5 - Retirar do final\n");
        printf("6 - Retirar na posicao N\n");
        printf("7 - Procurar por RG\n");
        printf("8 - Mostrar lista\n");
        printf("9 - Salvar lista em arquivo\n");
        printf("10 - Ler lista de arquivo\n");
        printf("0 - Sair do sistema\n");
        printf("Opcao: ");
        scanf("%d", &opcoes);

        if (opcoes == 0) {
            printf("Saindo do sistema\n");
            break;
        }
        else if (opcoes == 1) {
            printf("Nome: ");
            scanf("%s", nome);
            printf("RG: ");
            scanf("%d", &rg);
            inserir_inicio(nome, rg);
        }
        else if (opcoes == 2) {
            printf("Nome: ");
            scanf("%s", nome);
            printf("RG: ");
            scanf("%d", &rg);
            inserir_final(nome, rg);
        }
        else if (opcoes == 3) {
            printf("Nome: ");
            scanf("%s", nome);
            printf("RG: ");
            scanf("%d", &rg);
            printf("Posicao: ");
            scanf("%d", &posicao);
            inserir_posicao(nome, rg, posicao);
        }
        else if (opcoes == 4) {
            retirar_inicio();
        }
        else if (opcoes == 5) {
            retirar_final();
        }
        else if (opcoes == 6) {
            printf("Posicao: ");
            scanf("%d", &posicao);
            retirar_posicao(posicao);
        }
        else if (opcoes == 7) {
            printf("RG: ");
            scanf("%d", &rg);
            encontra_rg(rg);
        }
        else if (opcoes == 8) {
            mostra_lista();
        }
        else if (opcoes == 9) {
            printf("Nome do arquivo: ");
            scanf("%s", arquivo);
            salva_lista(arquivo);
        }
        else if (opcoes == 10) {
            printf("Nome do arquivo: ");
            scanf("%s", arquivo);
            ler_lista(arquivo);
        }
        else {
            printf("Opcao invalida");
            break;
        }
    }
    return 0;
}

void inserir_inicio(const char* nome, int rg) {
    clock_t comeco = clock();
    
    int comp = 0;
    int movim = 0;

    Noh* novo = (Noh*)malloc(sizeof(Noh));
    
    strcpy(novo->nome, nome);
    movim++;

    novo->rg = rg;
    movim++;

    novo->prox = inicio;
    movim++;
    
    inicio = novo;
    movim++;
    tam++;

    clock_t fim = clock();

    double temp_exec = (double)(fim - comeco) / CLOCKS_PER_SEC;
    printf("Inserido: %s, %d | C(n): %d | M(n): %d | Tempo: %.6f seg | Posicao: 0\n", nome, rg, comp, movim, temp_exec);
}

void inserir_final(const char* nome, int rg) {
    clock_t comeco = clock();
    
    int comp = 0;
    int movim = 0;

    Noh* novo = (Noh*)malloc(sizeof(Noh));
    movim++;

    strcpy(novo->nome, nome);
    movim++;

    novo->rg = rg;
    movim++;

    novo->prox = NULL;
    movim++;

    if (inicio == NULL) {
        comp++;

        inicio = novo;
    } 
    else {
        Noh* atual = inicio;
        movim++;

        while (atual->prox != NULL) {
            atual = atual->prox;
            comp++;
        }
        atual->prox = novo;
        movim++;
    }
    tam++;

    clock_t fim = clock();

    double temp_exec = (double)(fim - comeco) / CLOCKS_PER_SEC;
    
    if(!silencioso) {
        printf("Inserido: %s, %d | C(n): %d | M(n): %d | Tempo: %.6f seg | Posicao: %d\n", nome, rg, comp, movim, temp_exec, tam - 1);
    }
}

void inserir_posicao(const char* nome, int rg, int pos) {
    clock_t comeco = clock();

    int comp = 0;
    int movim = 0;

    comp++;
    if (pos < 0 || pos > tam) {
        printf("Posicao invalida\n");
        return;
    }

    Noh* novo = (Noh*)malloc(sizeof(Noh));
    movim++;

    strcpy(novo->nome, nome);
    movim++;

    novo->rg = rg;
    movim++;

    if (pos == 0) {
        novo->prox = inicio;
        movim++;
        
        inicio = novo;
        movim++;
    } 
    else {
        Noh* atual = inicio;
        movim++;

        for (int i = 0; i < pos - 1; i++) {
            atual = atual->prox;
            comp++;
        }
        novo->prox = atual->prox;
        movim++;

        atual->prox = novo;
        movim++;
    }
    tam++;

    clock_t fim = clock();

    double temp_exec = (double)(fim - comeco) / CLOCKS_PER_SEC;
    printf("Inserido %d: %s, %d | C(n): %d | M(n): %d | Tempo: %.6f seg\n", pos, nome, rg, comp, movim, temp_exec);
}

void retirar_inicio() {
    clock_t comeco = clock();
    
    int comp = 0;
    int movim = 0;

    comp++;
    if (inicio == NULL) {
        printf("Lista vazia\n");
        return;
    }

    Noh* temp = inicio;
    movim++;

    printf("Removido inicio: %s, %d\n", temp->nome, temp->rg);
    inicio = inicio -> prox;
    movim++;

    free(temp);
    movim++;

    tam--;

    clock_t fim = clock();

    double temp_exec = (double)(fim - comeco) / CLOCKS_PER_SEC;
    printf("C(n): %d | M(n): %d | Tempo: %.6f seg\n", comp, movim, temp_exec);
}

void retirar_final() {
    clock_t comeco = clock();

    int comp = 0;
    int movim = 0;

    comp++;
    if (inicio == NULL) {
        printf("Lista vazia\n");
        return;
    }

    Noh* atual = inicio;
    movim++;

    Noh* anterior = NULL;

    while (atual->prox != NULL) {
        anterior = atual;
        atual = atual->prox;
        comp++;
    }

    printf("Removido final: %s, %d\n", atual->nome, atual->rg);
    
    if (anterior == NULL) {
        inicio = NULL;
        movim++;
    } 
    else {
        anterior->prox = NULL;
        movim++;
    }
    free(atual);
    movim++;

    tam--;

    clock_t fim = clock();

    double temp_exec = (double)(fim - comeco) / CLOCKS_PER_SEC;
    printf("C(n): %d | M(n): %d | Tempo: %.6f seg\n", comp, movim, temp_exec);
}

void retirar_posicao(int pos) {
    clock_t comeco = clock();

    int comp = 0;
    int movim = 0;
    
    comp++;
    if (inicio == NULL || pos < 0 || pos >= tam) {
        printf("Posicao invalida ou lista vazia\n");
        return;
    }

    Noh* atual = inicio;
    movim++;

    Noh* anterior = NULL;

    for (int i = 0; i < pos; i++) {
        anterior = atual;
        atual = atual->prox;
        comp++;
    }

    printf("Removido %d: %s, %d\n", pos, atual->nome, atual->rg);
    
    if (anterior == NULL) {
        inicio = atual->prox;
        movim++;
    } 
    else {
        anterior->prox = atual->prox;
        movim++;
    }
    free(atual);
    movim++;

    tam--;

    clock_t fim = clock();

    double temp_exec = (double)(fim - comeco) / CLOCKS_PER_SEC;
    printf("C(n): %d | M(n): %d | Tempo: %.6f seg\n", comp, movim, temp_exec);
}

void encontra_rg(int rg) {
    clock_t comeco = clock();
    
    int comp = 0;
    int movim = 0;
    int pos = 0;

    Noh* atual = inicio;
    movim++;

    while (atual != NULL) {
        comp++;
        
        if (atual->rg == rg) {
            double temp_exec = (double)(clock() - comeco) / CLOCKS_PER_SEC;
            printf("Encontrado: %s, %d\nC(n): %d | Tempo: %.6f seg | Posicao: %d\n", atual->nome, atual->rg, comp, temp_exec, pos);
            return;
        }
        atual = atual->prox;
        movim++;
        pos++;
    }

    printf("RG nao encontrado\n");
}

void mostra_lista() {
    clock_t comeco = clock();
    
    int comp = 0;
    int movim = 0;

    comp++;
    if (inicio == NULL) {
        printf("Sem pessoas cadastradas\n");
    } 
    else {
        Noh* atual = inicio;
        movim++;

        int pos = 0;
        
        while (atual != NULL) {
            printf("Nome: %s\nRG: %d\n", atual->nome, atual->rg);
            atual = atual->prox;
            movim++;
            pos++;
        }
    }

    clock_t fim = clock();

    double temp_exec = (double)(fim - comeco) / CLOCKS_PER_SEC;
    printf("C(n): %d | Tempo: %.6f seg\n", comp, temp_exec);
}

void salva_lista(const char* arq) {
    clock_t comeco = clock();

    int comp = 0;
    int movim = 0;

    FILE* f = fopen(arq, "w");
    comp++;

    if (!f) {
        printf("Erro ao salvar\n");
        return;
    }

    Noh* atual = inicio;
    movim++;

    while (atual != NULL) {
        fprintf(f, "%s,%d\n", atual->nome, atual->rg);
        atual = atual->prox;
        movim++;
    }
    fclose(f);
    movim++;

    printf("Lista salva: %s\n", arq);

    clock_t fim = clock();

    double temp_exec = (double)(fim - comeco) / CLOCKS_PER_SEC;
    printf("Tempo execucao: %.6f seg\n", temp_exec);
}

void ler_lista(const char* arquivo) {
    clock_t comeco = clock();

    int comp = 0;
    int movim = 0;

    FILE* f = fopen(arquivo, "r");
    comp++;

    if (!f) {
        printf("Erro ao abrir arquivo '%s'\n", arquivo);
        return;
    }

    while (inicio != NULL) {
        retirar_inicio();
    }

    char nome[TAM_MAX_NOME];
    int rg;

    silencioso = 1;
    while (fscanf(f, " %49[^,],%d", nome, &rg) == 2) {
        comp++;
        inserir_final(nome, rg);
    }
    silencioso = 0;

    fclose(f);
    movim++;

    clock_t fim = clock();
    double temp_exec = (double)(fim - comeco) / CLOCKS_PER_SEC;

    printf("Lista carregada: '%s'\n", arquivo);
    printf("Tempo execucao: %.6f seg | C(n): %d | M(n): %d\n", temp_exec, comp, movim);
}












