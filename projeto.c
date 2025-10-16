#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#define MAX_VENDAS_DIARIAS 100  // Define o número máximo de vendas diárias
#define MESES_NO_ANO 12          // Define o número de meses no ano

// Enumeração para os tipos de itens
typedef enum {
    REFEICAO,
    QUENTINHA,
    BEBIDA
} TipoItem;

// Estrutura para uma venda
typedef struct {
    TipoItem tipo;   // Tipo do item vendido
    float preco;     // Preço do item
    float peso;      // Peso do item (apenas para refeição e quentinha)
    int quantidade;  // Quantidade vendida
    int dia;         // Dia da venda
    int mes;         // Mês da venda
    int ano;         // Ano da venda
} ItemVenda;

// Estrutura para manter o mês e o valor de vendas mensais correspondentes
typedef struct {
    int mes;
    float valorVendas;
} VendasMensais;

// Função para calcular o preço total de uma venda
float calcularPrecoTotal(ItemVenda item) {
    float precoTotal = 0;

    // Se for uma quentinha, calcula o preço fixo mais o valor da embalagem
    if (item.tipo == QUENTINHA) {
        precoTotal = 20.0 * item.quantidade + 0.5 * item.quantidade;
    } else {
        precoTotal = item.preco * item.quantidade;  // Calcula o preço total baseado no preço unitário e na quantidade
    }

    return precoTotal;
}

// Função para exibir o relatório mensal de vendas
void relatorioMensal(float vendasMensais[], int mes) {
    printf("\n=== Relatório Mensal ===\n");
    printf("Mês %d: R$ %.2f\n", mes, vendasMensais[mes - 1]); // Exibe o total de vendas para o mês especificado
}

// Função para exibir o relatório anual de vendas ordenado
void relatorioAnualOrdenado(float vendasMensais[], int ano) {
    printf("\n=== Relatório Anual Ordenado ===\n");

    // Create an array of structures to store the month and its sales
    struct {
        int mes;
        float valorVendas;
    } meses[MESES_NO_ANO];

    // Copy the sales data to the new array
    for (int i = 0; i < MESES_NO_ANO; i++) {
        meses[i].mes = i + 1;
        meses[i].valorVendas = vendasMensais[i];
    }

    // Sort the array in descending order based on sales
    for (int i = 0; i < MESES_NO_ANO - 1; i++) {
        for (int j = 0; j < MESES_NO_ANO - i - 1; j++) {
            if (meses[j].valorVendas < meses[j + 1].valorVendas) {
                // Swap the month and sales values
                int tempMes = meses[j].mes;
                float tempValorVendas = meses[j].valorVendas;
                meses[j].mes = meses[j + 1].mes;
                meses[j].valorVendas = meses[j + 1].valorVendas;
                meses[j + 1].mes = tempMes;
                meses[j + 1].valorVendas = tempValorVendas;
            }
        }
    }

    // Print the sorted array
    for (int i = 0; i < MESES_NO_ANO; i++) {
        printf("Mês %d: R$ %.2f\n", meses[i].mes, meses[i].valorVendas);
    }
}

// Função principal
int main() {
    setlocale(LC_ALL, "Portuguese"); // Define a localidade para português

    ItemVenda vendasDiarias[MAX_VENDAS_DIARIAS]; // Array para armazenar as vendas diárias
    float vendasMensais[MESES_NO_ANO] = {0};     // Array para armazenar as vendas mensais de cada mês
    int totalVendasDiarias = 0;                  // Variável para armazenar o número total de vendas em um dia
    float totalValorDiario = 0;                  // Variável para armazenar o valor total de vendas em um dia

    int opcao;
    int dia_relatorio, mes_relatorio, ano_relatorio; // Variáveis para a data do relatório

    do {
        printf("\n=== Menu ===\n");
        printf("1. Registrar Vendas\n");
        printf("2. Exibir Relatório Diário\n");
        printf("3. Exibir Relatório Mensal\n");
        printf("4. Exibir Relatório Anual\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: {
                // Seção para registrar vendas
                printf("=== Registro de Vendas Diárias ===\n");
                printf("Por favor, insira as informações de cada venda:\n");

                int numVendas;
                printf("Quantas vendas deseja registrar hoje? ");
                scanf("%d", &numVendas); // Pede ao usuário o número de vendas a serem registradas
                while ((getchar())!= '\n'); // Limpa o buffer do teclado

                // Loop para registrar cada venda
                for (int i = 0; i < numVendas; i++) {
                    printf("\nVenda %d:\n", i + 1);
                    printf("Tipo (0 - Refeição, 1 - Quentinha, 2 - Bebida): ");
                    int tipo;
                    scanf("%d", &tipo); // Pede ao usuário o tipo de venda
                    while ((getchar())!= '\n'); // Limpa o buffer do teclado
                    if (tipo < 0 || tipo > 2) { // Verifica se o tipo é válido
                        printf("Tipo inválido. Por favor, escolha um tipo válido.\n");
                        i--; // Decrementa o contador para que a venda seja registrada novamente
                        continue; // Continua para a próxima iteração do loop
                    }
                    vendasDiarias[i].tipo = (TipoItem)tipo; // Define o tipo da venda

                    // Se for uma quentinha, o preço e o peso são fixos
                    if (vendasDiarias[i].tipo == QUENTINHA) {
                        vendasDiarias[i].preco = 20.0; // Preço fixo para quentinha
                        vendasDiarias[i].peso = 0.5; // Peso fixo para quentinha
                    } else {
                        printf("Preço: R$ ");
                        scanf("%f", &vendasDiarias[i].preco); // Pede o preço
                        while ((getchar())!= '\n'); // Limpa o buffer do teclado
                    }

                    // Se não for uma bebida ou quentinha, pergunte pelo peso
                    if (vendasDiarias[i].tipo != BEBIDA && vendasDiarias[i].tipo != QUENTINHA) {
                        printf("Peso (em kg): ");
                        scanf("%f", &vendasDiarias[i].peso); // Pede o peso
                        while ((getchar())!= '\n'); // Limpa o buffer do teclado
                    }

                    printf("Quantidade: ");
                    scanf("%d", &vendasDiarias[i].quantidade); // Pede a quantidade vendida
                    while ((getchar())!= '\n'); // Limpa o buffer do teclado

                    printf("DATA DA VENDA (dd/mm/aaaa): ");
                    scanf("%d/%d/%d", &vendasDiarias[i].dia, &vendasDiarias[i].mes, &vendasDiarias[i].ano); // Pede a data da venda
                    while ((getchar())!= '\n'); // Limpa o buffer do teclado

                    // Atualiza as variáveis de total diário
                    totalVendasDiarias += vendasDiarias[i].quantidade;
                    totalValorDiario += calcularPrecoTotal(vendasDiarias[i]);

                    vendasMensais[vendasDiarias[i].mes - 1] += calcularPrecoTotal(vendasDiarias[i]); // Adiciona o total da venda ao mês correspondente
                }

                break;
            }
            case 2:
                // Seção para exibir relatório diário
                printf("\n=== Relatório Diário ===\n");
                // Pede a data ao usuário
                printf("Digite a data para o relatório (dd/mm/aaaa): ");
                scanf("%d/%d/%d", &dia_relatorio, &mes_relatorio, &ano_relatorio);

                int totalVendasDiariasData = 0;
                float totalValorDiarioData = 0;
                float totalPesoDiarioData = 0; // Variável para armazenar o peso total
                // Loop para calcular o total de vendas, valor diário e peso diário para a data informada
                for (int i = 0; i < MAX_VENDAS_DIARIAS; i++) {
                    if (vendasDiarias[i].dia == dia_relatorio && vendasDiarias[i].mes == mes_relatorio && vendasDiarias[i].ano == ano_relatorio) {
                        totalVendasDiariasData += vendasDiarias[i].quantidade;
                        totalValorDiarioData += calcularPrecoTotal(vendasDiarias[i]);
                        if (vendasDiarias[i].tipo != BEBIDA && vendasDiarias[i].tipo != QUENTINHA) {
                            totalPesoDiarioData += vendasDiarias[i].peso * vendasDiarias[i].quantidade;
                        }
                    }
                }

                printf("Total de vendas diárias: %d\n", totalVendasDiariasData);
                printf("Total de valor diário: R$ %.2f\n", totalValorDiarioData);
                printf("Total de peso diário: %.2f kg\n", totalPesoDiarioData); // Exibe o peso total
                break;
            case 3:
                // Seção para exibir relatório mensal
                printf("Digite o mês para o relatório mensal: ");
                scanf("%d", &mes_relatorio);
                relatorioMensal(vendasMensais, mes_relatorio);
                break;
            case 4:
                // Seção para exibir relatório anual
                printf("Digite o ano para o relatório anual: ");
                scanf("%d", &ano_relatorio);

                // Inicializa as vendas mensais do ano selecionado como zero
                for (int i = 0; i < MESES_NO_ANO; i++) {
                    vendasMensais[i] = 0;
                }

                // Adiciona as vendas do ano selecionado às vendas mensais
                for (int i = 0; i < MAX_VENDAS_DIARIAS; i++) {
                    if (vendasDiarias[i].ano == ano_relatorio) {
                        vendasMensais[vendasDiarias[i].mes - 1] += calcularPrecoTotal(vendasDiarias[i]);
                    }
                }

                relatorioAnualOrdenado(vendasMensais, ano_relatorio); // Passa o ano desejado para a função
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida. Por favor, escolha uma opção válida.\n");
        }
} while (opcao != 0);

    return 0;
}