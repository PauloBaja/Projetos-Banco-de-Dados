#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct aluno{
    char matricula[50];
    char nome[100];
    int ano, semestre;
    char tipo[50], status[50], nivel[50], curso[100];
    char modalidade[50], unidade[100], gestora[100];
} aluno;

void acesso(int numero, aluno *BANCO){
    aluno *a = &BANCO[numero];

    printf("A seguir sera exibido no terminal as informacoes do aluno buscado:\n");
    printf("matricula:\"%s\",\n nome_discente:\"%s\"\n,ano_ingresso:\"%d\"\n,periodo_ingresso:\"%d\"\n,tipo_discente:\"%s\"\n,status_discente:\"%s\"\n,nivel_ensino:\"%s\"\n,nome_curso:\"%s\"\n,modalidade_educacao:\"%s\"\n,nome_unidade:\"%s\"\n,nome_unidade_gestora:\"%s\"\n",
        a->matricula,a->nome,a->ano,a->semestre,a->tipo,a->status,a->nivel,a->curso,a->modalidade,a->unidade,a->gestora);
}
int main(int argc, char *argv[]) {

    FILE *csv = fopen(argv[1], "r");
    FILE *txt   = fopen(argv[2], "w");

     aluno *BANCO;     
     BANCO = malloc(7000 * sizeof(aluno)); 
    int i = 0;

char linha[512];
fgets(linha, sizeof(linha), csv);

while (fscanf(csv,
    "\"%[^\"]\",\"%[^\"]\",\"%d\",\"%d\",\"%[^\"]\",\"%[^\"]\",\"%[^\"]\",\"%[^\"]\",\"%[^\"]\",\"%[^\"]\",\"%[^\"]\"\n",
    BANCO[i].matricula, BANCO[i].nome, &BANCO[i].ano,
    &BANCO[i].semestre, BANCO[i].tipo, BANCO[i].status,
    BANCO[i].nivel, BANCO[i].curso, BANCO[i].modalidade,
    BANCO[i].unidade, BANCO[i].gestora) == 11)
{
    i++;
}
    acesso(2,BANCO);
    fclose(csv); 
    return 0;
}