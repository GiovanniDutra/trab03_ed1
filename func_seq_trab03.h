#ifndef FUNC_SEQ_TRAB03_H_INCLUDED
#define FUNC_SEQ_TRAB03_H_INCLUDED

#define MAX_PALAVRAS 1000
#define TAM_MAX_PALAVRA 50
#define MAX_OCORRENCIAS 100
#define MAX_LINHAS 1000
#define TAM_LINHA 500

typedef struct
{
    int pos;
    int line;
    int indice_linha;
} Ocorrencia;

typedef struct
{
    char palavra[TAM_MAX_PALAVRA];
    Ocorrencia ocorrencias[MAX_OCORRENCIAS];
    int num_ocorrencias;
} Palavra;

typedef struct
{
    Palavra palavras[MAX_PALAVRAS];
    int num_palavras;
    char linhas[MAX_LINHAS][TAM_LINHA];
    int num_linhas;
} Arquivo_invertido;

static int verificacao(unsigned char c)
{
    return (isalnum(c) || c >= 128);
}

void verificar_palavra(char *palavra)
{
    int i, j = 0;

    for (i = 0; palavra[i]; i++)
    {
        unsigned char c = (unsigned char)palavra[i];
        if (verificacao(c))
        {
            palavra[j] = palavra[i];
            j++;
        }
    }
    palavra[j] = '\0';
}

int encontra_palavra(Arquivo_invertido *ai, const char *palavra)
{
    for (int i = 0; i < ai->num_palavras; i++)
    {
        if (strcmp(ai->palavras[i].palavra, palavra) == 0)
        {
            return i;
        }
    }
    return -1;
}

void add_ocorrencia(Arquivo_invertido *ai, const char *palavra, Ocorrencia o)
{
    int indice = encontra_palavra(ai, palavra);

    if (indice == -1)
    {
        if (ai->num_palavras >= MAX_PALAVRAS)
        {
            printf("Limite atingido!\n");
            return;
        }
        indice = ai->num_palavras++;
        strcpy(ai->palavras[indice].palavra, palavra);
        ai->palavras[indice].num_ocorrencias = 0;
    }

    if (ai->palavras[indice].num_ocorrencias < MAX_OCORRENCIAS)
    {
        ai->palavras[indice].ocorrencias[ai->palavras[indice].num_ocorrencias++] = o;
    }
}

int processar_arquivo(const char *nomeArquivo, Arquivo_invertido *ai)
{
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (!arquivo)
    {
        return -1;
    }

    ai->num_palavras = 0;
    ai->num_linhas = 0;

    char linha[TAM_LINHA];
    int posicao_global = 1;

    while (fgets(linha, sizeof(linha), arquivo))
    {
        int linha_index = ai->num_linhas;
        if (linha_index >= MAX_LINHAS)
        {
            break;
        }
        strncpy(ai->linhas[linha_index], linha, TAM_LINHA - 1);
        ai->linhas[linha_index][TAM_LINHA - 1] = '\0';
        ai->num_linhas++;

        int len = (int)strlen(ai->linhas[linha_index]);
        int i = 0;
        int word_index_in_line = 0;

        while (i < len)
        {
            while (i < len && !verificacao((unsigned char)ai->linhas[linha_index][i]))
                i++;
            if (i >= len)
                break;
            int start = i;
            while (i < len && verificacao((unsigned char)ai->linhas[linha_index][i]))
                i++;
            int end = i;
            int toklen = end - start;
            if (toklen <= 0)
                continue;

            char token[TAM_MAX_PALAVRA];
            int copy_len = toklen < (TAM_MAX_PALAVRA - 1) ? toklen : (TAM_MAX_PALAVRA - 1);
            memcpy(token, &ai->linhas[linha_index][start], copy_len);
            token[copy_len] = '\0';

            verificar_palavra(token);

            if (strlen(token) > 0)
            {
                Ocorrencia o;
                o.pos = posicao_global;
                o.line = linha_index;
                o.indice_linha = word_index_in_line;

                add_ocorrencia(ai, token, o);

                posicao_global++;
                word_index_in_line++;
            }
        }
    }

    fclose(arquivo);
    return 0;
}

void mostrar_trecho(Arquivo_invertido *ai, Ocorrencia o, int k)
{
    if (o.line < 0 || o.line >= ai->num_linhas)
    {
        printf("Linha inválida\n");
        return;
    }

    char copia[TAM_LINHA];
    strcpy(copia, ai->linhas[o.line]);

    char tokens[500][TAM_MAX_PALAVRA];
    int nt = 0;
    int len = (int)strlen(copia);
    int i = 0;

    while (i < len && nt < 500)
    {
        while (i < len && !verificacao((unsigned char)copia[i]))
            i++;
        if (i >= len)
            break;
        int start_tok = i;
        while (i < len && verificacao((unsigned char)copia[i]))
            i++;
        int end_tok = i;
        int toklen = end_tok - start_tok;
        if (toklen <= 0)
            continue;

        int copy_len = toklen < (TAM_MAX_PALAVRA - 1) ? toklen : (TAM_MAX_PALAVRA - 1);
        memcpy(tokens[nt], &copia[start_tok], copy_len);
        tokens[nt][copy_len] = '\0';
        nt++;
    }

    int start = o.indice_linha - k;
    if (start < 0)
        start = 0;
    int end = o.indice_linha + k;
    if (end >= nt)
        end = nt - 1;

    for (int i = start; i <= end; i++)
    {
        if (i == o.indice_linha)
            printf("'");
        printf("%s", tokens[i]);
        if (i == o.indice_linha)
            printf("'");
        if (i < end)
            printf(" ");
    }
    printf("\n");
}

#endif