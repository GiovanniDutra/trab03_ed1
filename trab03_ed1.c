#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#include "func_seq_trab03.h"

int main(){
    Arquivo_invertido ai;
    ai.num_palavras = 0;
    ai.num_linhas = 0;

    int arquivo_carregado = 0;
    int indice_busca_atual = -1;
    int posicao_ocorrencia_atual = 0;
    char palavra_busca_atual[TAM_MAX_PALAVRA] = "";

    char nomeArquivo[256];
    char palavra[TAM_MAX_PALAVRA];

    int sistema = 1, opcao;

    while (sistema)
    {
        printf("-------MENU-------\n");
        printf("0- Sair do Sistema\n");
        printf("1- Ler um arquivo texto\n");
        printf("2- Apresentar arquivo invertido\n");
        printf("3- Procurar uma palavra\n");
        printf("4- Procurar proxima ocorrencia\n");
        printf("\nOpcao: ");
        scanf("%d", &opcao);

        if (opcao == 0)
        {
            printf("Saindo do sistema\n");
            break;
        }
        else if (opcao == 1)
        {
            printf("Nome do arquivo: ");
            scanf("%s", nomeArquivo);

            ai.num_palavras = 0;
            ai.num_linhas = 0;
            indice_busca_atual = -1;
            posicao_ocorrencia_atual = 0;
            strcpy(palavra_busca_atual, "");

            int status = processar_arquivo(nomeArquivo, &ai);
            if (status == 0)
            {
                printf("Arquivo lido.\n\n");
                arquivo_carregado = 1;
            }
            else
            {
                printf("Erro ao abrir o arquivo '%s'.\n", nomeArquivo);
                arquivo_carregado = 0;
            }
        }
        else if (opcao == 2)
        {
            if (!arquivo_carregado)
            {
                printf("\nNenhum arquivo carregado\n");
            }
            else
            {
                printf("\nArquivo Invertido:\n");
                printf("----------------\n");
                for (int p = 0; p < ai.num_palavras; p++)
                {
                    printf("%s: ", ai.palavras[p].palavra);
                    for (int j = 0; j < ai.palavras[p].num_ocorrencias; j++)
                    {
                        printf("%d", ai.palavras[p].ocorrencias[j].pos);
                        if (j < ai.palavras[p].num_ocorrencias - 1)
                            printf(", ");
                    }
                    printf("\n");
                }
            }
        }
        else if (opcao == 3)
        {
            if (!arquivo_carregado)
            {
                printf("\nNenhum arquivo carregado\n");
            }
            else
            {
                printf("Digite a palavra a procurar: ");
                scanf("%s", palavra);

                int idx = encontra_palavra(&ai, palavra);
                if (idx == -1)
                {
                    printf("\nPalavra '%s' nao encontrada.\n", palavra);
                    indice_busca_atual = -1;
                    posicao_ocorrencia_atual = 0;
                }
                else
                {
                    strcpy(palavra_busca_atual, palavra);
                    indice_busca_atual = idx;
                    posicao_ocorrencia_atual = 0;

                    printf("\nPalavra '%s' encontrada %d vezes.\n",
                           palavra, ai.palavras[idx].num_ocorrencias);
                    printf("Posicoes: ");
                    for (int j = 0; j < ai.palavras[idx].num_ocorrencias; j++)
                    {
                        printf("%d", ai.palavras[idx].ocorrencias[j].pos);
                        if (j < ai.palavras[idx].num_ocorrencias - 1)
                            printf(", ");
                    }
                    printf("\n\nPrimeira ocorrencia:\n");
                    printf("Posicao global: %d\n", ai.palavras[idx].ocorrencias[0].pos);
                    printf("Contexto: ");
                    mostrar_trecho(&ai, ai.palavras[idx].ocorrencias[0], 3);
                }
            }
        }
        else if (opcao == 4)
        {
            if (!arquivo_carregado)
            {
                printf("\nNenhum arquivo carregado! Use opcao 1 primeiro.\n");
            }
            else if (indice_busca_atual == -1)
            {
                printf("\nNenhuma palavra em busca! Use opcao 3 primeiro.\n");
            }
            else
            {
                int idx = indice_busca_atual;
                posicao_ocorrencia_atual++;

                if (posicao_ocorrencia_atual >= ai.palavras[idx].num_ocorrencias)
                {
                    printf("\nNao ha mais ocorrencias de '%s'.\n", palavra_busca_atual);
                    posicao_ocorrencia_atual = ai.palavras[idx].num_ocorrencias - 1;
                }
                else
                {
                    printf("\nProxima ocorrencia de '%s':\n", palavra_busca_atual);
                    printf("Posicao global: %d\n",
                           ai.palavras[idx].ocorrencias[posicao_ocorrencia_atual].pos);
                    printf("Contexto: ");
                    mostrar_trecho(&ai, ai.palavras[idx].ocorrencias[posicao_ocorrencia_atual], 3);
                }
            }
        }
        else
        {
            printf("Opcao invalida\n");
            continue;
        }
    }

    return 0;
}
