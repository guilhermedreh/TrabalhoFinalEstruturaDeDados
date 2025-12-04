#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUARTOS 10

typedef struct {
    int numero;
    char tipo[20];     
    char hospede[100];
    int dias;
    int status; // 0 = livre | 1 = ocupado
} Quarto;

typedef struct {
    Quarto quartos[MAX_QUARTOS];
    int total;
} Hotel;

void inicializar_hotel(Hotel *h) {
    h->total = 0;
}

int buscar_quarto(Hotel *h, int numero) {
    for (int i = 0; i < h->total; i++) {
        if (h->quartos[i].numero == numero) {
            return i;
        }
    }
    return -1;
}

void ordenar_quartos(Hotel *h) {
    Quarto aux;
    for (int i = 0; i < h->total - 1; i++) {
        for (int j = i + 1; j < h->total; j++) {
            if (h->quartos[i].numero > h->quartos[j].numero) {
                aux = h->quartos[i];
                h->quartos[i] = h->quartos[j];
                h->quartos[j] = aux;
            }
        }
    }
}

int inserir_quarto(Hotel *h, Quarto q) {
    if (h->total >= MAX_QUARTOS) {
        printf("ERRO: Limite maximo de quartos atingido.\n");
        return 0;
    }

    if (buscar_quarto(h, q.numero) != -1) {
        printf("ERRO: Quarto ja cadastrado.\n");
        return 0;
    }

    h->quartos[h->total] = q;
    h->total++;
    ordenar_quartos(h);

    printf("Quarto %d cadastrado com sucesso.\n", q.numero);
    return 1;
}

void listar_quartos_disponiveis(Hotel *h) {
    int encontrou = 0;

    printf("\n--- QUARTOS DISPONIVEIS ---\n");
    for (int i = 0; i < h->total; i++) {
        if (h->quartos[i].status == 0) {
            printf("Numero: %d | Tipo: %s\n",
                   h->quartos[i].numero,
                   h->quartos[i].tipo);
            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("Nenhum quarto disponivel no momento.\n");
    }
}

int reservar_quarto(Hotel *h, int numero, char hospede[], int dias) {
    int pos = buscar_quarto(h, numero);

    if (pos == -1) {
        printf("ERRO: Quarto nao encontrado.\n");
        return 0;
    }

    if (h->quartos[pos].status == 1) {
        printf("ERRO: Quarto ja esta ocupado.\n");
        return 0;
    }

    strcpy(h->quartos[pos].hospede, hospede);
    h->quartos[pos].dias = dias;
    h->quartos[pos].status = 1;

    printf("Reserva realizada com sucesso.\n");
    return 1;
}

int liberar_quarto(Hotel *h, int numero) {
    int pos = buscar_quarto(h, numero);

    if (pos == -1) {
        printf("ERRO: Quarto nao encontrado.\n");
        return 0;
    }

    h->quartos[pos].status = 0;
    strcpy(h->quartos[pos].hospede, "");
    h->quartos[pos].dias = 0;

    printf("Quarto %d liberado com sucesso.\n", numero);
    return 1;
}

void obter_dados_quarto(Quarto *q) {
    printf("\nCadastro de Quarto\n");

    printf("Numero do quarto: ");
    scanf("%d", &q->numero);

    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    printf("Tipo (simples, duplo, luxo): ");
    fgets(q->tipo, 20, stdin);
    q->tipo[strcspn(q->tipo, "\n")] = 0;

    strcpy(q->hospede, "");
    q->dias = 0;
    q->status = 0;
}

void exibir_menu() {
    printf("\n==============================\n");
    printf("SISTEMA DE RESERVA DE QUARTOS\n");
    printf("==============================\n");
    printf("1 - Cadastrar Quarto\n");
    printf("2 - Listar Quartos Disponiveis\n");
    printf("3 - Reservar Quarto\n");
    printf("4 - Liberar Quarto\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");
}

int main() {
    Hotel hotel;
    inicializar_hotel(&hotel);

    int opcao;
    Quarto q;
    int numero, dias;
    char hospede[100];

    do {
        exibir_menu();
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                obter_dados_quarto(&q);
                inserir_quarto(&hotel, q);
                break;

            case 2:
                listar_quartos_disponiveis(&hotel);
                break;

            case 3:
                printf("Numero do quarto: ");
                scanf("%d", &numero);

                int c;
                while ((c = getchar()) != '\n' && c != EOF);

                printf("Nome do hospede: ");
                fgets(hospede, 100, stdin);
                hospede[strcspn(hospede, "\n")] = 0;

                printf("Dias de estadia: ");
                scanf("%d", &dias);

                reservar_quarto(&hotel, numero, hospede, dias);
                break;

            case 4:
                printf("Numero do quarto a liberar: ");
                scanf("%d", &numero);
                liberar_quarto(&hotel, numero);
                break;

            case 0:
                printf("\nPrograma encerrado.\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    return 0;
}
