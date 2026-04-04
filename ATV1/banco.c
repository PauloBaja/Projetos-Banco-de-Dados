#include <stdio.h>
#include <string.h>
#include <stdlib.h>


typedef struct aluno {
    char matricula[50];
    char nome[100];
    int ano, semestre;
    char tipo[50], status[50], nivel[50], curso[100];
    char modalidade[50], unidade[100], gestora[100];
} aluno;

void acesso(int numero, aluno *BANCO) {
    aluno *a = &BANCO[numero];

    printf("\n=== Dados do aluno ===\n");
    printf("matricula: \"%s\"\n", a->matricula);
    printf("nome_discente: \"%s\"\n", a->nome);
    printf("ano_ingresso: %d\n", a->ano);
    printf("periodo_ingresso: %d\n", a->semestre);
    printf("tipo_discente: \"%s\"\n", a->tipo);
    printf("status_discente: \"%s\"\n", a->status);
    printf("nivel_ensino: \"%s\"\n", a->nivel);
    printf("nome_curso: \"%s\"\n", a->curso);
    printf("modalidade_educacao: \"%s\"\n", a->modalidade);
    printf("nome_unidade: \"%s\"\n", a->unidade);
    printf("nome_unidade_gestora: \"%s\"\n", a->gestora);
}

int main(int argc, char *argv[]) {

    // Verifica argumentos
    if (argc < 3) {
        printf("Uso: %s <arquivo.csv> <saida.txt>\n", argv[0]);
        return 1;
    }

    FILE *csv = fopen(argv[1], "r");
    FILE *txt = fopen(argv[2], "a");

    // Verifica arquivos
    if (!csv) {
        printf("Erro ao abrir arquivo CSV\n");
        return 1;
    }

    if (!txt) {
        printf("Erro ao criar arquivo TXT\n");
        fclose(csv);
        return 1;
    }

    aluno *BANCO = malloc(7000 * sizeof(aluno));
    if (!BANCO) {
        printf("Erro de alocação de memória\n");
        fclose(csv);
        fclose(txt);
        return 1;
    }

    int i = 1;
    char linha[512];

    // Ignora cabeçalho
    fgets(linha, sizeof(linha), csv);

    // Leitura do CSV com proteção de tamanho
    while (i < 6623){
        fscanf(csv,
        "\"%49[^\"]\",\"%99[^\"]\",\"%d\",\"%d\",\"%49[^\"]\",\"%49[^\"]\",\"%49[^\"]\",\"%99[^\"]\",\"%49[^\"]\",\"%99[^\"]\",\"%99[^\"]\"\n",
        BANCO[i].matricula,
        BANCO[i].nome,
        &BANCO[i].ano,
        &BANCO[i].semestre,
        BANCO[i].tipo,
        BANCO[i].status,
        BANCO[i].nivel,
        BANCO[i].curso,
        BANCO[i].modalidade,
        BANCO[i].unidade,
        BANCO[i].gestora);
    
        i++;
    }

    printf("Total de alunos carregados: %d\n", i);
    int X= 3;
    // Exemplo de acesso seguro
    if (i > 0) {
        acesso(X, BANCO);

        // Também grava no arquivo TXT
        fprintf(txt, "matricula: \"%s\"\n", BANCO[X].matricula);
        fprintf(txt, "nome: \"%s\"\n", BANCO[X].nome);
    } else {
        printf("Nao ha alunos suficientes para acessar o indice 1\n");
    }

    // Liberação de recursos
    free(BANCO);
    fclose(csv);
    fclose(txt);

    return 0;
}

