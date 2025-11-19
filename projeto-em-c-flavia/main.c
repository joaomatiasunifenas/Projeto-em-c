#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char modelo[50];
    char marca[50];
    int ano;
    float preco;
} Carro;

void limpaBuffer();
void ler_string(char *str, int tamanho);
int tamanho(FILE *arquivo);
void cadastrar(FILE *arquivo);
void consultar(FILE *arquivo);

int main() {
    FILE *arquivo = fopen("carros.bin", "r+b");

    if (arquivo == NULL) {
        arquivo = fopen("carros.bin", "w+b");
        if (arquivo == NULL) {
            printf("Erro ao abrir ou criar arquivo!\n");
            return 1;
        }
    }

    int opcao;

    do {
        printf("\n======= LOJA DE CARROS =======\n");
        printf("1 - Cadastrar carro\n");
        printf("2 - Consultar carro\n");
        printf("3 - Mostrar quantidade de registros\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limpaBuffer();

        switch (opcao) {
            case 1:
                cadastrar(arquivo);
                break;
            case 2:
                consultar(arquivo);
                break;
            case 3:
                printf("Total de carros cadastrados: %d\n", tamanho(arquivo));
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opção inválida!\n");
        }

    } while (opcao != 0);

    fclose(arquivo);
    return 0;
}

void limpaBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void ler_string(char *str, int tamanho) {
    fgets(str, tamanho, stdin);
    str[strcspn(str, "\n")] = '\0';
}

int tamanho(FILE *arquivo) {
    fseek(arquivo, 0, SEEK_END);
    long bytes = ftell(arquivo);
    return bytes / sizeof(Carro);
}

void cadastrar(FILE *arquivo) {
    Carro C;

    printf("Modelo: ");
    ler_string(C.modelo, 50);

    printf("Marca: ");
    ler_string(C.marca, 50);

    printf("Ano: ");
    scanf("%d", &C.ano);
    limpaBuffer();

    printf("Preço: ");
    scanf("%f", &C.preco);
    limpaBuffer();

    fseek(arquivo, 0, SEEK_END);
    fwrite(&C, sizeof(Carro), 1, arquivo);

    printf("Carro cadastrado com sucesso!\n");
}

void consultar(FILE *arquivo) {
    int indice;
    Carro C;

    printf("Informe o índice do carro (0 a %d): ", tamanho(arquivo) - 1);
    scanf("%d", &indice);
    limpaBuffer();

    if (indice < 0 || indice >= tamanho(arquivo)) {
        printf("Índice inválido!\n");
        return;
    }

    fseek(arquivo, indice * sizeof(Carro), SEEK_SET);
    fread(&C, sizeof(Carro), 1, arquivo);

    printf("\n===== DADOS DO CARRO =====\n");
    printf("Modelo: %s\n", C.modelo);
    printf("Marca: %s\n", C.marca);
    printf("Ano: %d\n", C.ano);
    printf("Preço: R$ %.2f\n", C.preco);
}
