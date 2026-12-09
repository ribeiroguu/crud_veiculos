#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct {
    char placa[10];
    char marca[30];
    char modelo[30];
    int ano_fabricacao;
} Veiculo;

#define ARQUIVO_BIN "veiculos.bin"
#define ARQUIVO_TMP "veiculos.tmp"
#define ANO_MINIMO 1920
#define MAX_VEICULOS 1000

/* ---------- Utilitarios de tela e entrada ---------- */
void limparTela();
void pausar();
void exibirCabecalho(const char *titulo);
void descartarRestoLinha();
void lerTexto(const char *mensagem, char *destino, int tamanho);
int lerInteiro(const char *mensagem, int *valor);
int anoAtual();
int anoValido(int ano);
int lerAno(const char *mensagem, int permitir_zero);

/* ---------- Utilitarios de texto ---------- */
int compararSemCaixa(const char *a, const char *b);
void normalizarPlaca(char *placa);

/* ---------- Ordenacao ---------- */
void trocarVeiculos(Veiculo *a, Veiculo *b);
void quickSort(Veiculo *lista, int inicio, int fim,
               int (*comparar)(const Veiculo *, const Veiculo *));
int compararPorModelo(const Veiculo *a, const Veiculo *b);

/* ---------- Acesso ao arquivo ---------- */
int buscarIndicePlaca(const char *placa_buscada, Veiculo *encontrado);
int verificarPlacaExiste(const char *placa_buscada);

/* ---------- Funcionalidades ---------- */
void cadastrarVeiculo();
void listarVeiculos();
void alterarVeiculo();
void exibirVeiculo(const Veiculo *v);
void menuBusca();
void buscarVeiculoPorModelo();
void buscarVeiculoPorPlaca();
void excluirVeiculo();
void menuRelatorios();
void relatorioPorMarca();
void relatorioPorAno();

int main() {
    int opcao;
    do {
        exibirCabecalho("MENU PRINCIPAL");
        printf("1. Cadastrar Veiculo \n");
        printf("2. Listar Veiculos \n");
        printf("3. Alterar Veiculo \n");
        printf("4. Buscar Veiculo \n");
        printf("5. Excluir Veiculo \n");
        printf("6. Submenu de Relatorios\n");
        printf("0. Sair do Sistema\n");
        printf("==================================================\n");
        if (!lerInteiro("Escolha uma opcao: ", &opcao)) {
            opcao = -1;
        }

        switch (opcao) {
            case 1:
                cadastrarVeiculo();
                break;
            case 2:
                listarVeiculos();
                break;
            case 3:
                alterarVeiculo();
                break;
            case 4:
                menuBusca();
                break;
            case 5:
                excluirVeiculo();
                break;
            case 6:
                menuRelatorios();
                break;
            case 0:
                exibirCabecalho("AGRADECO PELA PARTICIPACAO");
                printf("Saindo do sistema...Ate logo!\n");
                break;
            default:
                printf("\n Opcao invalida! Escolha entre 0 e 6.\n");
                pausar();
        }
    } while (opcao != 0);
    return 0;
}

/* =================================================
   UTILITARIOS DE TELA E ENTRADA
   ================================================= */

void limparTela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Leitura usando fgets para já chegar limpa
void pausar() {
    printf("\nPressione ENTER para continuar...");
    descartarRestoLinha();
}

void exibirCabecalho(const char *titulo) {
    limparTela();
    printf("==================================================\n");
    printf("  SISTEMA DE GERENCIAMENTO DE VEICULOS\n");
    printf("==================================================\n");
    printf("  => %s\n", titulo);
    printf("==================================================\n\n");
}

void descartarRestoLinha() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Le uma linha de texto com limite de tamanho (evita estouro de buffer).
// Rejeita texto vazio e texto maior que o campo, pedindo de novo.
void lerTexto(const char *mensagem, char *destino, int tamanho) {
    while (1) {
        printf("%s", mensagem);
        if (fgets(destino, tamanho, stdin) == NULL) {
            destino[0] = '\0';
            return;
        }

        char *quebra = strchr(destino, '\n');
        if (quebra != NULL) {
            *quebra = '\0';
        } else if (!feof(stdin)) {
            descartarRestoLinha();
            printf("Texto muito longo! Maximo de %d caracteres.\n", tamanho - 1);
            continue;
        }

        if (destino[0] != '\0') {
            return;
        }
        printf("O campo nao pode ficar vazio.\n");
    }
}

// Retorna 1 se leu um inteiro valido, 0 caso contrario
int lerInteiro(const char *mensagem, int *valor) {
    char linha[32];
    char extra;

    printf("%s", mensagem);
    if (fgets(linha, sizeof(linha), stdin) == NULL) {
        return 0;
    }
    if (strchr(linha, '\n') == NULL && !feof(stdin)) {
        descartarRestoLinha();
        return 0;
    }
    // "%d %c" == 1 garante que nao ha lixo depois do numero (ex.: "12abc")
    return sscanf(linha, "%d %c", valor, &extra) == 1;
}

int anoAtual() {
    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);
    return t->tm_year + 1900;
}

int anoValido(int ano) {
    return ano >= ANO_MINIMO && ano <= anoAtual() + 1;
}

int lerAno(const char *mensagem, int permitir_zero) {
    int ano;
    while (1) {
        if (!lerInteiro(mensagem, &ano)) {
            ano = -1;
        }
        if ((permitir_zero && ano == 0) || anoValido(ano)) {
            return ano;
        }
        printf("Ano invalido! Informe um ano entre %d e %d.\n", ANO_MINIMO, anoAtual() + 1);
    }
}

/* =================================================
   UTILITARIOS DE TEXTO
   ================================================= */

int compararSemCaixa(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        int diferenca = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (diferenca != 0) {
            return diferenca;
        }
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

// Grava todas as placas em maiusculas para manter um formato unico
void normalizarPlaca(char *placa) {
    for (int i = 0; placa[i] != '\0'; i++) {
        placa[i] = (char)toupper((unsigned char)placa[i]);
    }
}

/* =================================================
   ORDENACAO (QUICK SORT MANUAL)
   ================================================= */

void trocarVeiculos(Veiculo *a, Veiculo *b) {
    Veiculo temp = *a;
    *a = *b;
    *b = temp;
}

// Quick sort para melhor otimização e permitir tratar mais dados. O pivo e o elemento do meio, para evitar o pior caso O(n^2) em listas ja ordenadas.
void quickSort(Veiculo *lista, int inicio, int fim,
               int (*comparar)(const Veiculo *, const Veiculo *)) {
    if (inicio >= fim) {
        return;
    }

    int meio = inicio + (fim - inicio) / 2;
    trocarVeiculos(&lista[meio], &lista[fim]);

    int i = inicio;
    for (int j = inicio; j < fim; j++) {
        if (comparar(&lista[j], &lista[fim]) < 0) {
            trocarVeiculos(&lista[i], &lista[j]);
            i++;
        }
    }
    trocarVeiculos(&lista[i], &lista[fim]); 

    quickSort(lista, inicio, i - 1, comparar);
    quickSort(lista, i + 1, fim, comparar);
}

// Ordena por modelo e desempata por marca (ex.: "Onix" da Chevrolet antes de outro "Onix")
int compararPorModelo(const Veiculo *a, const Veiculo *b) {
    int resultado = compararSemCaixa(a->modelo, b->modelo);
    if (resultado != 0) {
        return resultado;
    }
    return compararSemCaixa(a->marca, b->marca);
}

/* =================================================
   ACESSO AO ARQUIVO
   ================================================= */

// Retorna o indice do registro (ou -1) e, se "encontrado" nao for NULL, copia o veiculo para ele. Desse modo, uma única leitura no arquivo revolve
int buscarIndicePlaca(const char *placa_buscada, Veiculo *encontrado) {
    FILE *file = fopen(ARQUIVO_BIN, "rb");
    if (file == NULL) {
        return -1;
    }

    Veiculo v;
    int i = 0;
    while (fread(&v, sizeof(Veiculo), 1, file) == 1) {
        // comparacao sem caixa (ignora a diferença de maiusculo e minúsculo) mantem compatibilidade com placas antigas gravadas em minusculas
        if (compararSemCaixa(v.placa, placa_buscada) == 0) {
            if (encontrado != NULL) {
                *encontrado = v;
            }
            fclose(file);
            return i;
        }
        i++;
    }
    fclose(file);
    return -1;
}

int verificarPlacaExiste(const char *placa_buscada) {
    return buscarIndicePlaca(placa_buscada, NULL) != -1;
}

/* =================================================
   FUNCIONALIDADES
   ================================================= */

void cadastrarVeiculo() {
    exibirCabecalho("CADASTRO DE NOVO VEICULO");

    Veiculo novo = {0}; // zera a struct para nao gravar lixo de memoria no arquivo

    lerTexto("Digite a Placa: ", novo.placa, sizeof(novo.placa));
    normalizarPlaca(novo.placa);

    if (verificarPlacaExiste(novo.placa)) {
        printf("\n Ja existe um veiculo cadastrado com a placa '%s'!\n", novo.placa);
        pausar();
        return;
    }

    lerTexto("Digite a Marca: ", novo.marca, sizeof(novo.marca));
    lerTexto("Digite o Modelo: ", novo.modelo, sizeof(novo.modelo));
    novo.ano_fabricacao = lerAno("Digite o Ano de Fabricacao: ", 0);

    FILE *file = fopen(ARQUIVO_BIN, "ab");
    if (file == NULL) {
        printf("\nERRO: Nao foi possivel abrir o arquivo para gravacao!\n");
        pausar();
        return;
    }

    fwrite(&novo, sizeof(Veiculo), 1, file);
    fclose(file);

    printf("\n Veiculo cadastrado com sucesso!\n");
    pausar();
}

void listarVeiculos() {
    exibirCabecalho("LISTAGEM DE VEICULOS");

    FILE *file = fopen(ARQUIVO_BIN, "rb");
    if (file == NULL) {
        printf("\nNao ha veiculos cadastrados!\n");
        pausar();
        return;
    }

    Veiculo v;
    int i = 0;
    while (fread(&v, sizeof(Veiculo), 1, file) == 1) {
        printf("*Veiculo %d*\n", i + 1);
        printf("Placa: %s\n", v.placa);
        printf("Marca: %s\n", v.marca);
        printf("Modelo: %s\n", v.modelo);
        printf("Ano de Fabricacao: %d\n", v.ano_fabricacao);
        printf("----------------------------------------\n");
        i++;
    }
    fclose(file);

    if (i == 0) {
        printf("\nNao ha veiculos cadastrados!\n");
    }
    pausar();
}

void alterarVeiculo() {
    exibirCabecalho("ALTERACAO DE VEICULO");

    char chave_primaria[10];
    lerTexto("Digite a placa do veiculo que deseja alterar: ", chave_primaria, sizeof(chave_primaria));
    normalizarPlaca(chave_primaria);

    Veiculo alterado;
    int i = buscarIndicePlaca(chave_primaria, &alterado);
    if (i == -1) {
        printf("\nVeiculo com a placa '%s' nao encontrado!\n", chave_primaria);
        pausar();
        return;
    }

    printf("\nDados atuais:\n");
    printf("Placa: %s\n", alterado.placa);
    printf("Marca: %s\n", alterado.marca);
    printf("Modelo: %s\n", alterado.modelo);
    printf("Ano de Fabricacao: %d\n", alterado.ano_fabricacao);
    printf("\nDigite os novos dados ('-' mantem o valor atual; no ano, use 0).\n\n");

    Veiculo novo = alterado;
    char mensagem[80];
    char placa_temp[sizeof(novo.placa)];
    char texto_temp[sizeof(novo.marca)];

    int placa_ok;
    do {
        placa_ok = 1;
        snprintf(mensagem, sizeof(mensagem), "Nova Placa [%s]: ", alterado.placa);
        lerTexto(mensagem, placa_temp, sizeof(placa_temp));

        if (strcmp(placa_temp, "-") != 0) {
            normalizarPlaca(placa_temp);
            if (compararSemCaixa(placa_temp, alterado.placa) != 0 && verificarPlacaExiste(placa_temp)) {
                printf("Ja existe um veiculo com a placa '%s'! Tente outra.\n", placa_temp);
                placa_ok = 0;
            } else {
                strcpy(novo.placa, placa_temp);
            }
        }
    } while (!placa_ok);

    snprintf(mensagem, sizeof(mensagem), "Nova Marca [%s]: ", alterado.marca);
    lerTexto(mensagem, texto_temp, sizeof(texto_temp));
    if (strcmp(texto_temp, "-") != 0) {
        strcpy(novo.marca, texto_temp);
    }

    snprintf(mensagem, sizeof(mensagem), "Novo Modelo [%s]: ", alterado.modelo);
    lerTexto(mensagem, texto_temp, sizeof(texto_temp));
    if (strcmp(texto_temp, "-") != 0) {
        strcpy(novo.modelo, texto_temp);
    }

    snprintf(mensagem, sizeof(mensagem), "Novo Ano de Fabricacao [%d]: ", alterado.ano_fabricacao);
    int ano = lerAno(mensagem, 1);
    if (ano != 0) {
        novo.ano_fabricacao = ano;
    }

    FILE *file = fopen(ARQUIVO_BIN, "r+b");
    if (file == NULL) {
        printf("\nERRO: Nao foi possivel abrir o arquivo para gravacao!\n");
        pausar();
        return;
    }
    fseek(file, (long)i * sizeof(Veiculo), SEEK_SET);
    fwrite(&novo, sizeof(Veiculo), 1, file);
    fclose(file);

    printf("\n Veiculo alterado com sucesso!\n");
    pausar();
}

// Imprime os dados de um veiculo (reaproveitado por busca e exclusao)
void exibirVeiculo(const Veiculo *v) {
    printf("Placa: %s\n", v->placa);
    printf("Marca: %s\n", v->marca);
    printf("Modelo: %s\n", v->modelo);
    printf("Ano de Fabricacao: %d\n", v->ano_fabricacao);
}

void menuBusca() {
    int opcao;
    do {
        exibirCabecalho("BUSCA DE VEICULO");
        printf("1. Buscar por Modelo\n");
        printf("2. Buscar por Placa\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("--------------------------------------------------\n");
        if (!lerInteiro("Escolha uma opcao: ", &opcao)) {
            opcao = -1;
        }

        switch (opcao) {
            case 1:
                buscarVeiculoPorModelo();
                break;
            case 2:
                buscarVeiculoPorPlaca();
                break;
            case 0:
                break;
            default:
                printf("\nOpcao invalida!\n");
                pausar();
        }
    } while (opcao != 0);
}

// READ: busca pelo modelo.
void buscarVeiculoPorModelo() {
    exibirCabecalho("BUSCA POR MODELO");

    char modelo[30];
    lerTexto("Digite o modelo: ", modelo, sizeof(modelo));

    FILE *file = fopen(ARQUIVO_BIN, "rb");
    if (file == NULL) {
        printf("\nNao ha veiculos cadastrados!\n");
        pausar();
        return;
    }

    Veiculo v;
    int encontrados = 0;
    while (fread(&v, sizeof(Veiculo), 1, file) == 1) {
        if (compararSemCaixa(v.modelo, modelo) == 0) {
            if (encontrados == 0) {
                printf("\nVeiculos encontrados:\n\n");
            }
            exibirVeiculo(&v);
            printf("----------------------------------------\n");
            encontrados++;
        }
    }
    fclose(file);

    if (encontrados == 0) {
        printf("\nNenhum veiculo encontrado com o modelo '%s'.\n", modelo);
    } else {
        printf("Total: %d veiculo(s)\n", encontrados);
    }
    pausar();
}

// READ: busca pela placa.
void buscarVeiculoPorPlaca() {
    exibirCabecalho("BUSCA POR PLACA");

    char placa[10];
    lerTexto("Digite a placa: ", placa, sizeof(placa));
    normalizarPlaca(placa);

    Veiculo encontrado;
    if (buscarIndicePlaca(placa, &encontrado) == -1) {
        printf("\nNenhum veiculo encontrado com a placa '%s'.\n", placa);
    } else {
        printf("\nVeiculo encontrado:\n\n");
        exibirVeiculo(&encontrado);
    }
    pausar();
}

// DELETE: exclusao fisica pela placa.
// Copia todos os registros, exceto o excluido, para um arquivo temporario e depois substitui o original por ele.
void excluirVeiculo() {
    exibirCabecalho("EXCLUSAO DE VEICULO");

    char placa[10];
    lerTexto("Digite a placa do veiculo que deseja excluir: ", placa, sizeof(placa));
    normalizarPlaca(placa);

    Veiculo excluido;
    if (buscarIndicePlaca(placa, &excluido) == -1) {
        printf("\nVeiculo com a placa '%s' nao encontrado!\n", placa);
        pausar();
        return;
    }

    printf("\nVeiculo encontrado:\n");
    exibirVeiculo(&excluido);

    char confirmacao[4];
    lerTexto("\nConfirma a exclusao? (S/N): ", confirmacao, sizeof(confirmacao));
    if (toupper((unsigned char)confirmacao[0]) != 'S') {
        printf("\nExclusao cancelada.\n");
        pausar();
        return;
    }

    FILE *origem = fopen(ARQUIVO_BIN, "rb");
    FILE *destino = fopen(ARQUIVO_TMP, "wb");
    if (origem == NULL || destino == NULL) {
        printf("\nERRO: Nao foi possivel abrir os arquivos para exclusao!\n");
        if (origem != NULL) fclose(origem);
        if (destino != NULL) fclose(destino);
        pausar();
        return;
    }

    Veiculo v;
    while (fread(&v, sizeof(Veiculo), 1, origem) == 1) {
        if (compararSemCaixa(v.placa, placa) != 0) {
            fwrite(&v, sizeof(Veiculo), 1, destino);
        }
    }
    fclose(origem);
    fclose(destino);

    if (remove(ARQUIVO_BIN) != 0 || rename(ARQUIVO_TMP, ARQUIVO_BIN) != 0) {
        printf("\nERRO: Nao foi possivel atualizar o arquivo de dados!\n");
        pausar();
        return;
    }

    printf("\n Veiculo excluido com sucesso!\n");
    pausar();
}

void menuRelatorios() {
    int opcao;
    do {
        exibirCabecalho("SUBMENU DE RELATORIOS");
        printf("1. Listar Veiculos por Marca\n");
        printf("2. Listar Veiculos por Ano de Fabricacao\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("--------------------------------------------------\n");
        if (!lerInteiro("Escolha uma opcao: ", &opcao)) {
            opcao = -1;
        }

        switch (opcao) {
            case 1:
                relatorioPorMarca();
                break;
            case 2:
                relatorioPorAno();
                break;
            case 0:
                break;
            default:
                printf("\nOpcao invalida!\n");
                pausar();
        }
    } while (opcao != 0);
}

void relatorioPorMarca() {
    exibirCabecalho("RELATORIO: Por Marca");

    char marca[30];
    lerTexto("Digite a marca: ", marca, sizeof(marca));

    FILE *file = fopen(ARQUIVO_BIN, "rb");
    if (file == NULL) {
        printf("\nNao ha veiculos cadastrados!\n");
        pausar();
        return;
    }

    Veiculo lista[MAX_VEICULOS];
    Veiculo v;
    int total = 0;
    while (total < MAX_VEICULOS && fread(&v, sizeof(Veiculo), 1, file) == 1) {
        // aqui vai listar apenas os veiculos que possuem a marca digitada pelo usuario nao é case sensitive
        if (compararSemCaixa(v.marca, marca) == 0) {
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

    quickSort(lista, 0, total - 1, compararPorModelo);

    printf("\nVeiculos da marca %s (ordem alfabetica por modelo):\n\n", marca);
    for (int i = 0; i < total; i++) {
        printf("Modelo: %s\n", lista[i].modelo);
        printf("Placa: %s\n", lista[i].placa);
        printf("Ano de Fabricacao: %d\n", lista[i].ano_fabricacao);
        printf("----------------------------------------\n");
    }
    printf("Total: %d veiculo(s)\n", total);
    pausar();
}

// Mesma estrutura do relatorio por marca: filtrar -> ordenar -> imprimir.
void relatorioPorAno() {
    exibirCabecalho("RELATORIO: Por Ano de Fabricacao");

    int ano = lerAno("Digite o ano de fabricacao: ", 0);

    FILE *file = fopen(ARQUIVO_BIN, "rb");
    if (file == NULL) {
        printf("\nNao ha veiculos cadastrados!\n");
        pausar();
        return;
    }

    Veiculo lista[MAX_VEICULOS];
    Veiculo v;
    int total = 0;
    while (total < MAX_VEICULOS && fread(&v, sizeof(Veiculo), 1, file) == 1) {
        if (v.ano_fabricacao == ano) {
            lista[total] = v;
            total++;
        }
    }
    fclose(file);

    if (total == 0) {
        printf("\nNenhum veiculo encontrado do ano %d.\n", ano);
        pausar();
        return;
    }

    quickSort(lista, 0, total - 1, compararPorModelo);

    printf("\nVeiculos de %d (ordem alfabetica por modelo):\n\n", ano);
    for (int i = 0; i < total; i++) {
        printf("Modelo: %s\n", lista[i].modelo);
        printf("Marca: %s\n", lista[i].marca);
        printf("Placa: %s\n", lista[i].placa);
        printf("----------------------------------------\n");
    }
    printf("Total: %d veiculo(s)\n", total);
    pausar();
}