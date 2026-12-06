#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char placa[10];
    char marca[30];
    char modelo[30];
    int anofabricacao;
} veiculo;
#define ARQUIVO_BIN "veiculos.bin"
void limpartela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pausar() {
    printf("\nPressione ENTER para continuar...");
    getchar();
    getchar();
}

void exibircabecalho(char *titulo) {
    limpartela();
    printf("==================================================\n");
    printf("  SISTEMA DE GERENCIAMENTO DE VEICULOS\n");
    printf("==================================================\n");
    printf("  => %s\n", titulo);
    printf("==================================================\n\n");
}

int verificarplacaexiste(char *placabuscada) {
    FILE *file = fopen(ARQUIVO_BIN, "rb");
    if (file == NULL) {
        return 0;
    }

    veiculo v;
    while (fread(&v, sizeof(veiculo), 1, file) == 1) {
        if (strcasecmp(v.placa, placabuscada) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

void cadastrarveiculo() {
    exibircabecalho("CADASTRO DE NOVO VEICULO");

    veiculo novo;

    printf("Digite a Placa: ");
    scanf(" %[^\n]", novo.placa);

    if (verificarplacaexiste(novo.placa)) {
        printf("\n Ja existe um veiculo cadastrado com a placa '%s'!\n", novo.placa);
        pausar();
        return;
    }
    printf("Digite a Marca: ");
    scanf(" %[^\n]", novo.marca);

    printf("Digite o Modelo: ");
    scanf(" %[^\n]", novo.modelo);

    printf("Digite o Ano de Fabricacao: ");
    scanf("%d", &novo.anofabricacao);

    FILE *file = fopen(ARQUIVO_BIN, "ab");
    if (file == NULL) {
        printf("\nERRO: Nao foi possivel abrir o arquivo para gravacao!\n");
        pausar();
        return;
    }

    fwrite(&novo, sizeof(veiculo), 1, file);
    fclose(file);

    printf("\n Veiculo cadastrado com sucesso!\n");
    pausar();
}

void menurelatorios() {
    int opcao;
    do {
        exibircabecalho("SUBMENU DE RELATORIOS");
        printf("1. Listar Veiculos por Marca\n");
        printf("2. Listar Veiculos por Ano de Fabricacao\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("--------------------------------------------------\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                exibircabecalho("RELATORIO: Por Marca");
                printf(" Relatorio a ser implementado por Augusto e Gustavo:) \n");
                pausar();
                break;
            case 2:
                exibircabecalho("RELATORIO: Por Ano");
                printf(" Relatorio a ser implementado por Augusto e Gustavo:)\n");
                pausar();
                break;
            case 0:
                break;
            default:
                printf("\nOpcao invalida!\n");
                pausar();
        }
    } while (opcao != 0);
}

int main() {
    int opcao;
    do {
        exibircabecalho("MENU PRINCIPAL");
        printf("1. Cadastrar Veiculo \n");
        printf("2. Listar / Alterar Veiculos \n");
        printf("3. Buscar / Excluir Veiculo \n");
        printf("4. Submenu de Relatorios\n");
        printf("0. Sair do Sistema\n");
        printf("==================================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarveiculo();
                break;
            case 2:
                exibircabecalho("LISTAGEM E ALTERACAO");
                pausar();
                break;
            case 3:
                exibircabecalho("BUSCA E EXCLUSAO");
                pausar();
                break;
            case 4:
                menurelatorios();
                break;
            case 0:
                exibircabecalho("AGRADEÇO PELA PARTICIPAÇAO");
                printf("Saindo do sistema...Ate logo!\n");
                break;
            default:
                printf("\n Opcao invalida! Escolha entre 0 e 4.\n");
                pausar();
        }
    } while (opcao != 0);
    return 0;
}
