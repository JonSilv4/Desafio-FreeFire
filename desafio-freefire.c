#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMP 100

typedef struct {
    char nome[50];
    char tipo[50];
    int prioridade;
} Componente;

int comparacoes = 0; // contador global de comparações

void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// =================== FUNÇÕES DE CADASTRO E EXIBIÇÃO ===================

void cadastrarComponentes(Componente *comp, int *n) {
    if (*n >= MAX_COMP) {
        printf("Limite máximo atingido!\n");
        return;
    }

    printf("Nome do componente: ");
    fgets(comp[*n].nome, 50, stdin);
    comp[*n].nome[strcspn(comp[*n].nome, "\n")] = '\0';

    printf("Tipo do componente: ");
    fgets(comp[*n].tipo, 50, stdin);
    comp[*n].tipo[strcspn(comp[*n].tipo, "\n")] = '\0';

    printf("Prioridade (1 = alta, 10 = baixa): ");
    scanf("%d", &comp[*n].prioridade);
    limparBufferEntrada();

    (*n)++;
    printf("Componente adicionado!\n");
}

void listarComponentes(Componente *comp, int n) {
    if (n == 0) {
        printf("Nenhum componente cadastrado.\n");
        return;
    }

    printf("\n=== LISTA DE COMPONENTES ===\n");
    for (int i = 0; i < n; i++) {
        printf("%d. Nome: %-20s | Tipo: %-15s | Prioridade: %d\n",
               i + 1, comp[i].nome, comp[i].tipo, comp[i].prioridade);
    }
}

// =================== CRITÉRIO DE COMPARAÇÃO ===================

int comparar(const Componente *a, const Componente *b, int criterio) {
    comparacoes++;
    if (criterio == 1)      return strcmp(a->nome, b->nome);
    else if (criterio == 2) return strcmp(a->tipo, b->tipo);
    else                    return a->prioridade - b->prioridade;
}

// =================== ALGORITMOS DE ORDENAÇÃO ===================

void bubbleSort(Componente *vet, int n, int criterio) {
    comparacoes = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (comparar(&vet[j], &vet[j + 1], criterio) > 0) {
                Componente temp = vet[j];
                vet[j] = vet[j + 1];
                vet[j + 1] = temp;
            }
        }
    }
}

void insertionSort(Componente *vet, int n, int criterio) {
    comparacoes = 0;
    for (int i = 1; i < n; i++) {
        Componente chave = vet[i];
        int j = i - 1;
        while (j >= 0 && comparar(&vet[j], &chave, criterio) > 0) {
            vet[j + 1] = vet[j];
            j--;
        }
        vet[j + 1] = chave;
    }
}

void selectionSort(Componente *vet, int n, int criterio) {
    comparacoes = 0;
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (comparar(&vet[j], &vet[min], criterio) < 0)
                min = j;
        }
        if (min != i) {
            Componente temp = vet[i];
            vet[i] = vet[min];
            vet[min] = temp;
        }
    }
}

// =================== BUSCA BINÁRIA ===================

int buscaBinaria(Componente *vet, int n, const char *chave, int criterio) {
    int ini = 0, fim = n - 1, meio;
    while (ini <= fim) {
        meio = (ini + fim) / 2;
        comparacoes++;
        int cmp;

        if (criterio == 1)
            cmp = strcmp(vet[meio].nome, chave);
        else if (criterio == 2)
            cmp = strcmp(vet[meio].tipo, chave);
        else
            cmp = vet[meio].prioridade - atoi(chave); // prioridade como número

        if (cmp == 0) return meio;
        else if (cmp < 0) ini = meio + 1;
        else fim = meio - 1;
    }
    return -1;
}

// =================== MENU DE ORDENAÇÃO E BUSCA ===================

void ordenarComponentes(Componente *comp, int n) {
    if (n == 0) {
        printf("Nenhum componente para ordenar.\n");
        return;
    }

    int algoritmo, criterio;
    printf("\nEscolha o algoritmo de ordenação:\n");
    printf("1. Bubble Sort\n");
    printf("2. Insertion Sort\n");
    printf("3. Selection Sort\n");
    printf("Escolha: ");
    scanf("%d", &algoritmo);
    limparBufferEntrada();

    printf("\nCritério de ordenação:\n");
    printf("1. Nome\n");
    printf("2. Tipo\n");
    printf("3. Prioridade\n");
    printf("Escolha: ");
    scanf("%d", &criterio);
    limparBufferEntrada();

    clock_t inicio = clock();

    switch (algoritmo) {
        case 1: bubbleSort(comp, n, criterio); break;
        case 2: insertionSort(comp, n, criterio); break;
        case 3: selectionSort(comp, n, criterio); break;
        default: printf("Opção inválida!\n"); return;
    }

    clock_t fim = clock();
    double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

    printf("\nComponentes ordenados com sucesso!\n");
    printf("Comparações: %d | Tempo: %.6f segundos\n", comparacoes, tempo);
}

void buscarComponente(Componente *comp, int n) {
    if (n == 0) {
        printf("Nenhum componente cadastrado.\n");
        return;
    }

    int criterio;
    printf("\nCritério da busca binária:\n");
    printf("1. Nome\n");
    printf("2. Tipo\n");
    printf("3. Prioridade\n");
    printf("Escolha: ");
    scanf("%d", &criterio);
    limparBufferEntrada();

    char chave[50];
    printf("Digite o valor da chave: ");
    fgets(chave, 50, stdin);
    chave[strcspn(chave, "\n")] = '\0';

    int pos = buscaBinaria(comp, n, chave, criterio);

    if (pos != -1)
        printf("Componente encontrado: %s (%s), prioridade %d.\n",
               comp[pos].nome, comp[pos].tipo, comp[pos].prioridade);
    else
        printf("Componente \"%s\" não encontrado.\n", chave);

    printf("Comparações realizadas: %d\n", comparacoes);
}

// =================== MAIN ===================

int main() {
    Componente componentes[MAX_COMP];
    int total = 0, opcao;

    do {
        printf("\n===== TORRE DE RESGATE - FASE FINAL =====\n");
        printf("1. Cadastrar componente\n");
        printf("2. Listar componentes\n");
        printf("3. Ordenar componentes\n");
        printf("4. Buscar item-chave\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limparBufferEntrada();

        switch (opcao) {
            case 1: cadastrarComponentes(componentes, &total); break;
            case 2: listarComponentes(componentes, total); break;
            case 3: ordenarComponentes(componentes, total); break;
            case 4: buscarComponente(componentes, total); break;
            case 0: printf("Encerrando a montagem da torre...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 0);

    return 0;
}
