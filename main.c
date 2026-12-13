#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MIN_SENHA 4
#define MAX_SENHA 128

// Conjuntos de caracteres disponíveis
static const char MINUSC[] = "abcdefghijklmnopqrstuvwxyz";
static const char MAIUSC[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
static const char NUMS[] = "0123456789";
static const char ESPECIAIS[] = "!@#$%&*";

// Avalia o nível de segurança da senha gerada
static void avaliarSeguranca(int tamanho, int tiposSelecionados) {
    printf("\nNivel de seguranca: ");
    if (tamanho < 8 || tiposSelecionados < 2) {
        printf("Fraca\n");
    } else if (tamanho < 12 || tiposSelecionados < 3) {
        printf("Media\n");
    } else if (tamanho < 16) {
        printf("Forte\n");
    } else {
        printf("Muito forte\n");
    }
}

// Embaralha os caracteres usando Fisher-Yates
static void embaralhar(char *str, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char tmp = str[i];
        str[i] = str[j];
        str[j] = tmp;
    }
}

// Lê uma opção binária (0 ou 1) com validação
static int lerOpcaoBinaria(const char *pergunta, int *destino) {
    printf("%s (1 = sim / 0 = nao): ", pergunta);
    if (scanf("%d", destino) != 1 || (*destino != 0 && *destino != 1)) {
        printf("Entrada invalida. Informe 0 (nao) ou 1 (sim).\n");
        return 0;
    }
    return 1;
}

// Gera a senha garantindo ao menos um caractere de cada categoria selecionada
static int gerarSenha(int tamanho, int usarMinusc, int usarMaiusc, int usarNums, int usarEspeciais) {
    char conjunto[256] = "";
    const char *categorias[4];
    int numCategorias = 0;

    if (usarMinusc) {
        strcat(conjunto, MINUSC);
        categorias[numCategorias++] = MINUSC;
    }
    if (usarMaiusc) {
        strcat(conjunto, MAIUSC);
        categorias[numCategorias++] = MAIUSC;
    }
    if (usarNums) {
        strcat(conjunto, NUMS);
        categorias[numCategorias++] = NUMS;
    }
    if (usarEspeciais) {
        strcat(conjunto, ESPECIAIS);
        categorias[numCategorias++] = ESPECIAIS;
    }

    size_t lenConjunto = strlen(conjunto);
    if (lenConjunto == 0) {
        printf("Nenhum tipo de caractere selecionado.\n");
        return 1;
    }

    char *senha = (char *)malloc((size_t)(tamanho + 1) * sizeof(char));
    if (senha == NULL) {
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    int idx = 0;
    // Garante pelo menos 1 caractere de cada categoria escolhida
    for (int c = 0; c < numCategorias && idx < tamanho; c++) {
        size_t catLen = strlen(categorias[c]);
        senha[idx++] = categorias[c][rand() % catLen];
    }

    // Preenche o restante aleatoriamente
    while (idx < tamanho) {
        senha[idx++] = conjunto[rand() % lenConjunto];
    }
    senha[tamanho] = '\0';

    embaralhar(senha, tamanho);

    printf("\nSenha gerada: %s\n", senha);
    avaliarSeguranca(tamanho, numCategorias);

    free(senha);
    return 0;
}

int main(void) {
    srand((unsigned int)time(NULL));

    int tamanho = 0;
    int minusc = 0, maiusc = 0, num = 0, espec = 0;

    printf("=====================================\n");
    printf("   Gerador de Senhas em C - CLI\n");
    printf("=====================================\n");

    printf("\nInforme o tamanho da senha (%d a %d): ", MIN_SENHA, MAX_SENHA);
    if (scanf("%d", &tamanho) != 1 || tamanho < MIN_SENHA || tamanho > MAX_SENHA) {
        printf("Tamanho invalido. Informe um valor entre %d e %d.\n", MIN_SENHA, MAX_SENHA);
        return 1;
    }

    if (!lerOpcaoBinaria("Incluir letras minusculas?", &minusc)) return 1;
    if (!lerOpcaoBinaria("Incluir letras maiusculas?", &maiusc)) return 1;
    if (!lerOpcaoBinaria("Incluir numeros?", &num)) return 1;
    if (!lerOpcaoBinaria("Incluir caracteres especiais (!@#$%%&*)?", &espec)) return 1;

    return gerarSenha(tamanho, minusc, maiusc, num, espec);
}
