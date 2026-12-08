#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char placa[10];
    char marca[30];
    char modelo[30];
    int anofabricacao;
} veiculo;

#define ARQUIVO_BIN "veiculos.bin"
#define ANO_MINIMO 1920
#define MAX_VEICULOS 1000


void limpartela();
void pausar();
void exibircabecalho(char *titulo);
int verificarplacaexiste(char *placabuscada);
void cadastrarveiculo();
void relatoriopormarca();
void menurelatorios();
void listarveiculos();
int buscarindiceplaca(char *placabuscada);
int anoatual();
int anovalido(int ano);
int ler_ano(char *mensagem, int permitirzero);
void alterarveiculo();

int main() {
    int opcao;
    do {
        exibircabecalho("MENU PRINCIPAL");
        printf("1. Cadastrar Veiculo \n");
        printf("2. Listar Veiculos \n");
        printf("3. Alterar Veiculo \n");
        printf("4. Buscar Veiculo \n");
        printf("5. Excluir Veiculo \n");
        printf("6. Submenu de Relatorios\n");
        printf("0. Sair do Sistema\n");
        printf("==================================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarveiculo();
                break;
            case 2:
                listarveiculos();
                break;
            case 3:
                alterarveiculo();
                pausar();
                break;
            case 4:
                exibircabecalho("BUSCA DE VEICULO");
                pausar();
                break;
            case 5:
                exibircabecalho("EXCLUSAO DE VEICULO");
                pausar();
                break;
            case 6:
                menurelatorios();
                break;
            case 0:
                exibircabecalho("AGRADECO PELA PARTICIPACAO");
                printf("Saindo do sistema...Ate logo!\n");
                break;
            default:
                printf("\n Opcao invalida! Escolha entre 0 e 6.\n");
                pausar();
        }
    } while (opcao != 0);
    return 0;
}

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

void relatoriopormarca(){
    exibircabecalho("RELATORIO: Por Marca");

    char marca[30];
    printf("Digite a marca: ");
    scanf(" %[^\n]", marca);

    FILE *file = fopen(ARQUIVO_BIN, "rb");
    if (file == NULL) {
        printf("\nNao ha veiculos cadastrados!\n");
        pausar();
        return;
    }

    veiculo lista[MAX_VEICULOS];//defini um valor fixo para o tamanho do array, mas poderia ser dinamico
    veiculo v;
    int total = 0;
    while (total < MAX_VEICULOS && fread(&v, sizeof(veiculo), 1, file) == 1) {
        //aqui vai listar apenas os veiculos que possuem a marca digitada pelo usuario
        //nao é case sensitive
        if (strcasecmp(v.marca, marca) == 0) {
            lista[total] = v;
            total++;
        }
    }
    fclose(file);

    if (total == 0) {
        printf("\nNenhum veiculo encontrado da marca '%s'.\n", marca);
        pausar();
        return;
    }

    //usei o bubble sort para ordenar os veiculos por modelo em ordem alfabetica
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            if (strcasecmp(lista[j].modelo, lista[j + 1].modelo) > 0) {
            veiculo temp = lista[j];
            lista[j] = lista[j + 1];
            lista[j + 1] = temp;
            }
        }
    }

    printf("\nVeiculos da marca %s (ordem alfabetica por modelo):\n\n", marca);
    for (int i = 0; i < total; i++) {
        printf("Modelo: %s\n", lista[i].modelo);
        printf("Placa: %s\n", lista[i].placa);
        printf("Ano de Fabricacao: %d\n", lista[i].anofabricacao);
        printf("----------------------------------------\n");
    }
    printf("Total: %d veiculo(s)\n", total);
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
                relatoriopormarca();
                break;
            case 2:
                exibircabecalho("RELATORIO: Por Ano");
                printf(" Relatorio a ser implementado por Gustavo:)\n");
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

void listarveiculos() {
    exibircabecalho("LISTAGEM DE VEICULOS");

    FILE *file = fopen(ARQUIVO_BIN, "rb");
    if (file == NULL) {
        printf("\nNao ha veiculos cadastrados!\n");
        pausar();
        return;
    }

    veiculo v;
    int i = 0;
    while (fread(&v, sizeof(veiculo), 1, file) == 1) {
        printf("*Veiculo %d*\n", i + 1);
        printf("Placa: %s\n", v.placa);
        printf("Marca: %s\n", v.marca);
        printf("Modelo: %s\n", v.modelo);
        printf("Ano de Fabricacao: %d\n", v.anofabricacao);
        printf("----------------------------------------\n");
        i++;
    }
    fclose(file);

    if (i == 0) {
        printf("\nNao ha veiculos cadastrados!\n");
    }
    pausar();
}

int buscarindiceplaca(char *placabuscada) {
    FILE *file = fopen(ARQUIVO_BIN, "rb");
    if (file == NULL) {
        return -1;
    }

    veiculo v;
    int i = 0;
    while (fread(&v, sizeof(veiculo), 1, file) == 1) {
        if (strcasecmp(v.placa, placabuscada) == 0) {
            fclose(file);
            return i;
        }
        i++;
    }
    fclose(file);
    return -1;
}

int anoatual() {
    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);
    return t->tm_year + 1900;
}

int anovalido(int ano) {
    return ano >= ANO_MINIMO && ano <= anoatual() + 1;
}

int ler_ano(char *mensagem, int permitirzero) {
    int ano;
    while (1) {
        printf("%s", mensagem);
        if (scanf("%d", &ano) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);  // descarta entrada invalida
            ano = -1;
        }
        if ((permitirzero && ano == 0) || anovalido(ano)) {
            return ano;
        }
        printf("Ano invalido! Informe um ano entre %d e %d.\n", ANO_MINIMO, anoatual() + 1);
    }
}


void alterarveiculo(){
    exibircabecalho("ALTERACAO DE VEICULO");

    char chave_primaria[10];
    printf("Digite a placa do veiculo que deseja alterar: ");
    scanf(" %[^\n]", chave_primaria);

    int i = buscarindiceplaca(chave_primaria);
    if (i == -1) {
        printf("\nVeiculo com a placa '%s' nao encontrado!\n", chave_primaria);
        pausar();
        return;
    }

     veiculo alterado;
    FILE *file = fopen(ARQUIVO_BIN, "rb");
    if (file == NULL) {
        printf("\nERRO: Nao foi possivel abrir o arquivo!\n");
        pausar();
        return;
    }
    fseek(file, (long)i * sizeof(veiculo), SEEK_SET);
    fread(&alterado, sizeof(veiculo), 1, file);
    fclose(file);

    printf("\nDados atuais:\n");
    printf("Placa: %s\n", alterado.placa);
    printf("Marca: %s\n", alterado.marca);
    printf("Modelo: %s\n", alterado.modelo);
    printf("Ano de Fabricacao: %d\n", alterado.anofabricacao);
    printf("\nDigite os novos dados ('-' mantem o valor atual; no ano, use 0).\n\n");

    veiculo novo = alterado;
    char temporario[30];

   
    int placaok;
    do {
        placaok = 1;
        printf("Nova Placa [%s]: ", alterado.placa);
        scanf(" %[^\n]", temporario);

        if (strcmp(temporario, "-") != 0) {
           
            if (strcasecmp(temporario, alterado.placa) != 0 && verificarplacaexiste(temporario)) {
                printf("Ja existe um veiculo com a placa '%s'! Tente outra.\n", temporario);
                placaok = 0;
            } else {
                strcpy(novo.placa, temporario);
            }
        }
    } while (!placaok);

    printf("Nova Marca [%s]: ", alterado.marca);
    scanf(" %[^\n]", temporario);
    if (strcmp(temporario, "-") != 0) {
        strcpy(novo.marca, temporario);
    }

    printf("Novo Modelo [%s]: ", alterado.modelo);
    scanf(" %[^\n]", temporario);
    if (strcmp(temporario, "-") != 0) {
        strcpy(novo.modelo, temporario);
    }

    char msg_ano[60];
    sprintf(msg_ano, "Novo Ano de Fabricacao [%d]: ", alterado.anofabricacao);
    int ano = ler_ano(msg_ano, 1);
    if (ano != 0) {
        novo.anofabricacao = ano;
    }

    file = fopen(ARQUIVO_BIN, "r+b");
    if (file == NULL) {
        printf("\nERRO: Nao foi possivel abrir o arquivo para gravacao!\n");
        pausar();
        return;
    }
    fseek(file, (long)i * sizeof(veiculo), SEEK_SET);
    fwrite(&novo, sizeof(veiculo), 1, file);
    fclose(file);

    printf("\n Veiculo alterado com sucesso!\n");
    pausar();
}