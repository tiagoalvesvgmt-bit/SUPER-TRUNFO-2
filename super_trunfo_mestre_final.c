#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// --- Definição da Estrutura da Carta ---
typedef struct {
    char nome[50];
    float area;
    unsigned long int populacao;
    float pib;
    float idh;
} Carta;

// Array de strings com os nomes dos atributos para o menu dinâmico
const char* atributos_nomes[] = {
    "Area",
    "Populacao",
    "PIB",
    "IDH"
};
#define NUM_ATRIBUTOS 4

// --- Protótipos das Funções ---
void cadastrar_carta(Carta* carta, int numero);
int escolher_atributo(int ordem_escolha, int atributo_ja_escolhido);
void comparar_cartas_avancado(const Carta* carta1, const Carta* carta2, int attr1_idx, int attr2_idx);

// --- Função Principal (main) ---
int main() {
    Carta carta1, carta2;
    int escolha1, escolha2;

    printf("--- Super Trunfo Nivel Mestre: Logica Avancada ---\n\n");

    // 1. Cadastro das duas cartas
    cadastrar_carta(&carta1, 1);
    cadastrar_carta(&carta2, 2);

    // 2. Escolha dos dois atributos dinamicamente
    escolha1 = escolher_atributo(1, -1); // Primeira escolha (-1 = nenhum atributo excluido)
    escolha2 = escolher_atributo(2, escolha1); // Segunda escolha (excluindo a primeira)

    // 3. Comparacao e exibicao dos resultados
    comparar_cartas_avancado(&carta1, &carta2, escolha1, escolha2);

    return 0;
}

// --- Funções de Implementação ---

/**
 * @brief Obtém os dados de uma carta do usuário.
 * @param carta Ponteiro para a struct Carta a ser preenchida.
 * @param numero O número da carta (1 ou 2) para exibição.
 */
void cadastrar_carta(Carta* carta, int numero) {
    printf("--- Cadastro da Carta %d ---\n", numero);
    printf("Nome do pais: ");
    scanf(" %49[^\n]", carta->nome);
    printf("Area (float): ");
    scanf("%f", &carta->area);
    printf("Populacao (unsigned long int): ");
    scanf("%lu", &carta->populacao);
    printf("PIB (float): ");
    scanf("%f", &carta->pib);
    printf("IDH (float): ");
    scanf("%f", &carta->idh);
    while (getchar() != '\n'); // Limpa o buffer
    printf("\n");
}

/**
 * @brief Exibe um menu dinamico e retorna a escolha do usuario.
 * @param ordem_escolha A ordem da escolha (1 ou 2).
 * @param atributo_ja_escolhido O indice do atributo a ser excluido.
 * @return O indice do atributo escolhido (0-3).
 */
int escolher_atributo(int ordem_escolha, int atributo_ja_escolhido) {
    int escolha;
    printf("Escolha o %d.o atributo para comparacao:\n", ordem_escolha);
    for (int i = 0; i < NUM_ATRIBUTOS; i++) {
        if (i != atributo_ja_escolhido) {
            printf("%d. %s\n", i + 1, atributos_nomes[i]);
        }
    }
    printf("Sua escolha: ");
    do {
        scanf("%d", &escolha);
        if (escolha - 1 == atributo_ja_escolhido || escolha < 1 || escolha > NUM_ATRIBUTOS) {
            printf("Escolha invalida. Tente novamente: ");
        }
    } while (escolha - 1 == atributo_ja_escolhido || escolha < 1 || escolha > NUM_ATRIBUTOS);
    while (getchar() != '\n');
    printf("\n");
    return escolha - 1; // Retorna o indice do array
}

/**
 * @brief Compara duas cartas usando dois atributos e logica complexa.
 * @param carta1 Ponteiro para a primeira carta.
 * @param carta2 Ponteiro para a segunda carta.
 * @param attr1_idx Indice do primeiro atributo escolhido.
 * @param attr2_idx Indice do segundo atributo escolhido.
 */
void comparar_cartas_avancado(const Carta* carta1, const Carta* carta2, int attr1_idx, int attr2_idx) {
    printf("--- Analise de Comparacao ---\n");
    printf("Comparando %s e %s entre:\n", atributos_nomes[attr1_idx], atributos_nomes[attr2_idx]);
    printf("  Carta 1: %s\n", carta1->nome);
    printf("  Carta 2: %s\n", carta2->nome);

    // Arrays para facilitar a comparacao
    float valores_c1[NUM_ATRIBUTOS] = {carta1->area, (float)carta1->populacao, carta1->pib, carta1->idh};
    float valores_c2[NUM_ATRIBUTOS] = {carta2->area, (float)carta2->populacao, carta2->pib, carta2->idh};

    // Usando operadores ternarios para determinar o vencedor de cada atributo individualmente
    int vencedor_attr1 = (valores_c1[attr1_idx] > valores_c2[attr1_idx]) ? 1 : (valores_c1[attr1_idx] < valores_c2[attr1_idx]) ? 2 : 0;
    int vencedor_attr2 = (valores_c1[attr2_idx] > valores_c2[attr2_idx]) ? 1 : (valores_c1[attr2_idx] < valores_c2[attr2_idx]) ? 2 : 0;

    // Logica de decisao aninhada e encadeada para determinar o vencedor geral
    if (vencedor_attr1 == 1) { // Carta 1 venceu no primeiro atributo
        printf("\nA Carta 1 venceu com o atributo %s (%.2f vs %.2f).\n",
               atributos_nomes[attr1_idx], valores_c1[attr1_idx], valores_c2[attr1_idx]);
        printf("VENCEDOR: Carta 1 (%s)\n", carta1->nome);
    }
    else if (vencedor_attr1 == 2) { // Carta 2 venceu no primeiro atributo
        printf("\nA Carta 2 venceu com o atributo %s (%.2f vs %.2f).\n",
               atributos_nomes[attr1_idx], valores_c2[attr1_idx], valores_c1[attr1_idx]);
        printf("VENCEDOR: Carta 2 (%s)\n", carta2->nome);
    }
    else { // Houve um empate no primeiro atributo
        printf("\nHouve um empate no atributo %s (%.2f vs %.2f).\n",
               atributos_nomes[attr1_idx], valores_c1[attr1_idx], valores_c2[attr1_idx]);

        // Entrando na logica de desempate com o segundo atributo
        if (vencedor_attr2 == 1) {
             printf("A Carta 1 venceu no desempate com o atributo %s (%.2f vs %.2f).\n",
                    atributos_nomes[attr2_idx], valores_c1[attr2_idx], valores_c2[attr2_idx]);
             printf("VENCEDOR: Carta 1 (%s)\n", carta1->nome);
        }
        else if (vencedor_attr2 == 2) {
             printf("A Carta 2 venceu no desempate com o atributo %s (%.2f vs %.2f).\n",
                    atributos_nomes[attr2_idx], valores_c2[attr2_idx], valores_c1[attr2_idx]);
             printf("VENCEDOR: Carta 2 (%s)\n", carta2->nome);
        }
        else {
             printf("Houve um empate em ambos os atributos!\n");
             printf("RESULTADO: EMPATE\n");
        }
    }
}
