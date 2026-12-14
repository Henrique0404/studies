#include <stdio.h>

//funcao que marca X onde não pode mais inserir
void proibe(char matriz[][],int tamanho, int qtdrainhas)
{
    //bloqueio da coluna atual (check)
    int i,j;
    for(i=0;i<tamanho;i++)
    {
        if(matriz[qtdrainhas][i]=='R')
        {
            for(j=0;j<tamanho;j++)
            {
                if(matriz[j][i]=='.')
                {
                    matriz[j][i]='X';
                }
            }
        }
    }
    //bloqueio da diagonal "principal"
    for(i=0;i<tamanho;i++)
    {
        if(matriz[qtdrainhas][i]=='R')
        {
            for(j=0;j<tamanho;j++)
            {
                if(i+j<tamanho && qtdrainhas+j<tamanho)
                {
                    matriz[qtdrainhas+j][i+j]='X';
                }
            }
        }
    }
    //bloqueio da diagonal "secundária"
    for(i=0;i<tamanho;i++)
    {
        if(matriz[qtdrainhas][i]=='R')
        {
            for(j=0;j<tamanho;j++)
            {
                if(qtdrainhas+j<tamanho && i-j>=0)
                {
                    matriz[qtdrainhas+j][i-j]='X';
                }
            }
        }
    }
}

//funcao que remove os 'X' da tentativa falha
void liberar()
{

}

int insere(char matriz[][], int tamanho, int *qtdrainhas)
{
    int i;
    *qtdrainhas++;
    for(i=0;i<tamanho;i++)
    {
        if(matriz[*qtdrainhas][i]=='.')
        {
            matriz[*qtdrainhas][i]='R';
            return 0;
        }
    }
    return 1;
}

int main()
{
    int i, j, tam, rainhas_adc=0;
    printf("Tabuleiro nxn. Qual o valor de n?\n");
    scanf("%d",&tam);
    char tabuleiro_oculto[tam][tam];
    //tabuleiro:
    for(i=0;i<tam;i++)
    {
        for(j=0;j<tam;j++)
        {
            tabuleiro_oculto[i][j]='.';
        }
    }
    tabuleiro_oculto[0][0]='R';
    rainhas_adc++;
    for(i=0;i<tam;i++)
    {
        for(j=0;j<tam;j++)
        {
            printf("%c ",tabuleiro_oculto[i][j]);
        }
        printf("\n");
    }
    //máquina principal
    int quantidade_loop=1;
    while(rainhas_adc!=tam)
    {
        proibe(tabuleiro_oculto, tam, rainhas_adc);
        if(insere(tabuleiro_oculto, tam, rainhas_adc))
        {
            quantidade_loop++;
        }
        if(quantidade_loop==tam)
        {
            break;
        }
    }

    for(i=0;i<tam;i++)
    {
        for(j=0;j<tam;j++)
        {
            printf("%c ",tabuleiro_oculto[i][j]);
        }
        printf("\n");
    }

    /*
    lógica: tenta->erra->tenta_outro_caminho

    lógica2:rainha1 posicionada -> proibe casas -> linha++ e insere
            se insere falhar:
                encontra a linha e coluna da rainha anterior e manda para liberar.
                após liberar, insere na próxima coluna disponível.            
     
    lógica3:
    e se precisar retornar mais de uma vez? Só encontrar a linha e coluna em "liberar".

    liberar:
    procurar de baixo para cima o primeiro 'R' e liberar os 'X' relacionados a ele. além disso, marcar com 'X' onde estava o 'R' anterior.

    insere:
    recebe linha e adiciona 'R' no primeiro '.' que encontrar dentre as colunas da linha.

    proibe:
    recebe a matriz, a linha e a coluna. Marca com 'X' nas diagonais e na vertical. Não precisa marcar a horizontal.

    como aplicar o "erra"? O que acontece quando erra? R: Toda coluna da próxima linha está com 'X'.
    if(inserir==0)
    {
        liberar();
    }
    como bloquear diagonais e a coluna?
    if(inserir==1)
    {
        retorna: proibido(linha,coluna)
    }
    função inserir deve verificar locais "Proibidos". "Proibidos" pode ser uma matriz oculta que guarda 'X' nos locais impossibilitados.
    se não houver 'X', então há local para inserir

    Inserir uma rainha por linha (i=0;i<tam;i++)
    Laço while para não parar até que qtd_rainhas==tam.
    */
    //printf("Vamos inserir uma rainha no tabuleiro na posicao (1,1).\n\n\n");
    return 0;
}