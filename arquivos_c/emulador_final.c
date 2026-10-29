/*
 EMULADOR DE MAQUINA FINITA BINARIA DE PONTO FLUTUANTE
 Disciplina : Matematica Computacional
 Atividade de Implementacao
 Nome: Henrique de Souza Aguiar
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_MANTISSA    64   /* maior valor de n aceito                      */
#define MAX_INT_BITS   128   /* maior qtd de bits para a parte inteira       */
#define MAX_FRAC_BITS  128   /* qtd de bits gerados para a parte fracionaria */
#define MAX_COMBINADO  (MAX_INT_BITS + MAX_FRAC_BITS)
#define MAX_PERIODO     32   /* maior periodo de "dizima" que o programa busca (bonus) */
#define DIGITOS_EXIBIR  40   /* qtd maxima de digitos exibidos na conversao crua  */

#define OVERLINE "\u0305"

typedef struct {
    int n; /* precisao da mantissa (quantidade de bits)  */
    int l; /* menor expoente representavel                */
    int u; /* maior expoente representavel                */
} MaquinaFP;

typedef struct {
    int bits[MAX_COMBINADO];
    int intLen;
    int totalBits;
    int terminou;
} BinarioCru;

typedef struct {
    int mantissa[MAX_MANTISSA];
    int expoente;
    int aproximacao;
} Normalizado;

static void   descartarToken(void);
static void   lerConfiguracao(MaquinaFP *m);
static void   imprimirConfiguracao(const MaquinaFP *m);
static int    lerProximoToken(char *buf, size_t tam);

static void   decimalParaBinarioCru(double valorAbs, BinarioCru *r);
static void   imprimirBitsCru(const BinarioCru *r);
static void   imprimirBinarioCru(const BinarioCru *r, const char *rotulo);
static int    buscarPeriodo(const BinarioCru *r, int *inicioPeriodo, int *tamPeriodo);
static void   imprimirDizimaBonus(const BinarioCru *r);

static void   normalizar(const BinarioCru *r, int n, Normalizado *out);
static void   mantissaParaString(const int *mant, int n, char *destino);
static void   imprimirNormalizado(const char *rotulo, int sinalBit, int n, const Normalizado *nz);

static void   inverterBits(const int *entrada, int n, int *saida);
static void   somarUm(int *mant, int n, int *expoente);
static void   renormalizar(int *mant, int *expoente, int n);

static double mantissaParaDecimal(const int *mant, int n, int expoente, int sinal);
static void   imprimirObservacoes(int aproximacao, const char *erro);
static void   processarNumero(const char *tokenOriginal, double valor, const MaquinaFP *cfg);

int main(void) {
    MaquinaFP cfg;
    char resp[16];

    printf("EMULADOR DE MAQUINA FINITA BINARIA DE PONTO FLUTUANTE\n");
    printf("Observacao: utilize ponto (.) como separador decimal (ex: -6.5).\n");

    do {
        lerConfiguracao(&cfg);
        imprimirConfiguracao(&cfg);

        printf("\nDigite os numeros decimais a converter (um por vez).\n");
        printf("Digite 'N' para encerrar a insercao de numeros nesta configuracao.\n\n");

        char token[128];
        while (1) {
            printf("Numero (ou N para parar): ");
            if (!lerProximoToken(token, sizeof(token))) {
                return 0;
            }
            if (strcmp(token, "N") == 0 || strcmp(token, "n") == 0) {
                break;
            }

            char *fim;
            double valor = strtod(token, &fim);
            if (fim == token) {
                printf("  -> Entrada invalida (nao e um numero). Tente novamente.\n\n");
                continue;
            }
            processarNumero(token, valor, &cfg);
        }

        printf("\nDeseja configurar uma nova maquina (novos n, l, u)? (S/N): ");
        if (!lerProximoToken(resp, sizeof(resp))) return 0;

    } while (resp[0] == 'S' || resp[0] == 's');

    printf("\nEncerrando o emulador. Ate mais!\n");
    return 0;
}

static void descartarToken(void) {
    char lixo[128];
    if (scanf("%127s", lixo) != 1) { /* nada a fazer */ }
}

static int lerProximoToken(char *buf, size_t tam) {
    char formato[16];
    snprintf(formato, sizeof(formato), "%%%zus", tam - 1);
    return scanf(formato, buf) == 1;
}

static void lerConfiguracao(MaquinaFP *m) {
    while (1) {
        printf("\nInforme n (quantidade de bits da mantissa, 1..%d): ", MAX_MANTISSA);
        if (scanf("%d", &m->n) != 1) { descartarToken(); continue; }

        printf("Informe l (menor expoente): ");
        if (scanf("%d", &m->l) != 1) { descartarToken(); continue; }

        printf("Informe u (maior expoente): ");
        if (scanf("%d", &m->u) != 1) { descartarToken(); continue; }

        if (m->n < 1 || m->n > MAX_MANTISSA) {
            printf("  -> n deve estar entre 1 e %d. Tente novamente.\n", MAX_MANTISSA);
            continue;
        }
        if (m->l >= m->u) {
            printf("  -> l deve ser menor que u. Tente novamente.\n");
            continue;
        }
        break;
    }
}

static void imprimirConfiguracao(const MaquinaFP *m) {
    printf("\nConfiguracao atual da maquina: F(2, %d, %d, %d)\n", m->n, m->l, m->u);
    printf("  Base (beta)       : 2\n");
    printf("  Bits da mantissa  : %d\n", m->n);
    printf("  Expoente minimo   : %d\n", m->l);
    printf("  Expoente maximo   : %d\n", m->u);
}


static void decimalParaBinarioCru(double valorAbs, BinarioCru *r) {
    memset(r->bits, 0, sizeof(r->bits));
    r->intLen = 0;
    r->totalBits = 0;
    r->terminou = 0;

    double parteInt = floor(valorAbs);
    double parteFrac = valorAbs - parteInt;
    if (parteInt > 0.0) {
        unsigned long long ip = (unsigned long long) parteInt;
        int pilha[MAX_INT_BITS];
        int topo = 0;
        while (ip > 0 && topo < MAX_INT_BITS) {
            pilha[topo++] = (int) (ip % 2);
            ip /= 2;
        }
        for (int i = 0; i < topo; i++) {
            r->bits[i] = pilha[topo - 1 - i];
        }
        r->intLen = topo;
    } 
    double f = parteFrac;
    int i;
    for (i = 0; i < MAX_FRAC_BITS; i++) {
        f *= 2.0;
        int bit = (f >= 1.0) ? 1 : 0;
        if (bit) f -= 1.0;
        r->bits[r->intLen + i] = bit;
        if (f == 0.0) { r->terminou = 1; i++; break; }
    }
    r->totalBits = r->intLen + i;
}

static void imprimirBitsCru(const BinarioCru *r) {
    if (r->intLen == 0) {
        printf("0,");
    } else {
        for (int i = 0; i < r->intLen; i++) printf("%d", r->bits[i]);
        printf(",");
    }
    int fracLen = r->totalBits - r->intLen;
    int mostrar = (fracLen < DIGITOS_EXIBIR) ? fracLen : DIGITOS_EXIBIR;
    for (int i = 0; i < mostrar; i++) {
        printf("%d", r->bits[r->intLen + i]);
    }
    if (!r->terminou || mostrar < fracLen) printf("...");
}

static void imprimirBinarioCru(const BinarioCru *r, const char *rotulo) {
    printf("%s", rotulo);
    imprimirBitsCru(r);
    printf("\n");
}

static int buscarPeriodo(const BinarioCru *r, int *inicioPeriodo, int *tamPeriodo) {
    int fracLen = r->totalBits - r->intLen;
    const int *frac = &r->bits[r->intLen];

    const int MARGEM_FINAL = 8;
    int limite = fracLen - MARGEM_FINAL;
    if (limite < 16) return 0;

    for (int p = 1; p <= MAX_PERIODO && p * 4 <= limite; p++) {
        for (int s = 0; s <= 16 && s + p * 3 <= limite; s++) {
            int ok = 1;
            for (int i = s; i < limite - p && ok; i++) {
                if (frac[i] != frac[i + p]) ok = 0;
            }
            if (ok) {
                *inicioPeriodo = s;
                *tamPeriodo = p;
                return 1;
            }
        }
    }
    return 0;
}

static void imprimirDizimaBonus(const BinarioCru *r) {
    int inicio, tamanho;
    if (!buscarPeriodo(r, &inicio, &tamanho)) return;

    const int *frac = &r->bits[r->intLen];
    printf("  (bonus) Dizima identificada: ");
    if (r->intLen == 0) {
        printf("0,");
    } else {
        for (int i = 0; i < r->intLen; i++) printf("%d", r->bits[i]);
        printf(",");
    }
    for (int i = 0; i < inicio; i++) printf("%d", frac[i]);
    for (int i = 0; i < tamanho; i++) {
        printf("%d" OVERLINE, frac[inicio + i]);
    }
    printf("\n");
}


static void normalizar(const BinarioCru *r, int n, Normalizado *out) {
    memset(out->mantissa, 0, sizeof(out->mantissa));
    out->aproximacao = 0;

    int idx = -1;
    for (int i = 0; i < r->totalBits; i++) {
        if (r->bits[i] == 1) { idx = i; break; }
    }

    if (idx == -1) {
        /* nenhum bit 1: numero igual a zero */
        out->expoente = 0;
        return;
    }

    out->expoente = r->intLen - idx;

    for (int i = 0; i < n; i++) {
        int pos = idx + i;
        out->mantissa[i] = (pos < r->totalBits) ? r->bits[pos] : 0;
    }

    for (int pos = idx + n; pos < r->totalBits; pos++) {
        if (r->bits[pos] == 1) { out->aproximacao = 1; break; }
    }
    if (!r->terminou && idx + n >= r->totalBits) {
        out->aproximacao = 1;
    }
}

static void mantissaParaString(const int *mant, int n, char *destino) {
    for (int i = 0; i < n; i++) destino[i] = (char) ('0' + mant[i]);
    destino[n] = '\0';
}

static void imprimirNormalizado(const char *rotulo, int sinalBit, int n, const Normalizado *nz) {
    char mant[MAX_MANTISSA + 1];
    mantissaParaString(nz->mantissa, n, mant);
    printf("%s%d ,%s * 2^%d\n", rotulo, sinalBit, mant, nz->expoente);
}

static void inverterBits(const int *entrada, int n, int *saida) {
    for (int i = 0; i < n; i++) saida[i] = entrada[i] ? 0 : 1;
}

static void somarUm(int *mant, int n, int *expoente) {
    int carry = 1;
    for (int i = n - 1; i >= 0 && carry; i--) {
        int soma = mant[i] + carry;
        mant[i] = soma % 2;
        carry = soma / 2;
    }
    if (carry) {
        mant[0] = 1;
        for (int i = 1; i < n; i++) mant[i] = 0;
        (*expoente)++;
    }
}

static void renormalizar(int *mant, int *expoente, int n) {
    if (mant[0] == 1) return; /* ja esta normalizada */

    int idx = -1;
    for (int i = 0; i < n; i++) {
        if (mant[i] == 1) { idx = i; break; }
    }
    if (idx == -1) {
        return;
    }

    int deslocamento = idx;
    for (int i = 0; i < n; i++) {
        int origem = i + deslocamento;
        mant[i] = (origem < n) ? mant[origem] : 0;
    }
    *expoente -= deslocamento;
}

static double mantissaParaDecimal(const int *mant, int n, int expoente, int sinal) {
    double valor = 0.0;
    double potencia = 0.5; /* 2^-1, peso do bit a1 */
    for (int i = 0; i < n; i++) {
        if (mant[i]) valor += potencia;
        potencia /= 2.0;
    }
    valor *= pow(2.0, expoente);
    return sinal ? -valor : valor;
}

static void imprimirObservacoes(int aproximacao, const char *erro) {
    if (!aproximacao && !erro) return;
    printf("Obs.: ");
    if (aproximacao) printf("Aproximacao");
    if (erro) printf("%s%s", aproximacao ? " e " : "", erro);
    printf("\n");
}

static void processarNumero(const char *tokenOriginal, double valor, const MaquinaFP *cfg) {
    printf("\n---------------------------------------------\n");
    printf("Numero decimal informado: %s\n", tokenOriginal);

    int sinal = (valor < 0.0) ? 1 : 0;
    double valorAbs = fabs(valor);

    if (valorAbs == 0.0) {
        char mantZero[MAX_MANTISSA + 1];
        for (int i = 0; i < cfg->n; i++) mantZero[i] = '0';
        mantZero[cfg->n] = '\0';
        printf("Numero normalizado: 0 ,%s * 2^0\n", mantZero);
        printf("Valor decimal armazenado: 0\n");
        return;
    }

    BinarioCru cru;
    decimalParaBinarioCru(valorAbs, &cru);

    imprimirBinarioCru(&cru, sinal ? "Conversao para binario (modulo)" : "Conversao para binario :");
    imprimirDizimaBonus(&cru);

    Normalizado nzSA;
    normalizar(&cru, cfg->n, &nzSA);

    int foraDaFaixa = 0;
    const char *tipoErro = NULL;
    if (nzSA.expoente < cfg->l)      { foraDaFaixa = 1; tipoErro = "Underflow"; }
    else if (nzSA.expoente > cfg->u) { foraDaFaixa = 1; tipoErro = "Overflow";  }

    if (!sinal) {
        imprimirNormalizado("Numero normalizado: ", 0, cfg->n, &nzSA);

        if (foraDaFaixa) {
            imprimirObservacoes(nzSA.aproximacao, tipoErro);
            return;
        }

        double armazenado = mantissaParaDecimal(nzSA.mantissa, cfg->n, nzSA.expoente, 0);
        printf("Valor decimal armazenado: %.15g\n", armazenado);
        imprimirObservacoes(nzSA.aproximacao, NULL);

    } else {
        printf("S/A (sem normalizar): 1 ");
        imprimirBitsCru(&cru);
        printf("\n");

        imprimirNormalizado("S/A normalizado: ", 1, cfg->n, &nzSA);

        if (foraDaFaixa) {
            imprimirObservacoes(nzSA.aproximacao, tipoErro);
            return;
        }

        int mantC1[MAX_MANTISSA];
        inverterBits(nzSA.mantissa, cfg->n, mantC1);
        int expC1 = nzSA.expoente;

        char strC1antes[MAX_MANTISSA + 1];
        mantissaParaString(mantC1, cfg->n, strC1antes);

        renormalizar(mantC1, &expC1, cfg->n);

        char strC1depois[MAX_MANTISSA + 1];
        mantissaParaString(mantC1, cfg->n, strC1depois);

        if (strcmp(strC1antes, strC1depois) == 0) {
            printf("C1 normalizado: 1 ,%s * 2^%d\n", strC1depois, expC1);
        } else {
            printf("C1 normalizado: 1 ,%s * 2^%d  ->  1 ,%s * 2^%d (renormalizado)\n",
                   strC1antes, nzSA.expoente, strC1depois, expC1);
        }

        int mantC2[MAX_MANTISSA];
        memcpy(mantC2, mantC1, sizeof(int) * (size_t) cfg->n);
        int expC2 = expC1;
        somarUm(mantC2, cfg->n, &expC2);

        char strC2[MAX_MANTISSA + 1];
        mantissaParaString(mantC2, cfg->n, strC2);
        printf("C2 normalizado: 1 ,%s * 2^%d\n", strC2, expC2);

        double armazenado = mantissaParaDecimal(nzSA.mantissa, cfg->n, nzSA.expoente, 1);
        printf("Valor decimal armazenado: %.15g\n", armazenado);
        imprimirObservacoes(nzSA.aproximacao, NULL);
    }
}