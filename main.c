#include <stdio.h>
#include <string.h>
#include "funcoes.h"
#include "struct.h"

int main () {
    Aluno alunos[50];
    int qtdAlunos = 0;
    int opcao;

    do {
        printf("\n=== ATIVIDADES COMPLEMENTARES ===\n");
        printf("1 - Cadastrar aluno\n");
        printf("2 - Cadastrar certificado\n");
        printf("3 - Consultar aluno por matricula\n");
        printf("4 - Listar atividades registradas\n");
        printf("5 - Consultar situação do aluno\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:   /* cadastra na próxima posição livre do vetor (limite de 50) */
                if (qtdAlunos < 50) {
                    cadastrarAluno(&alunos[qtdAlunos]);
                    qtdAlunos++;
                } else {
                    printf("Limite de alunos atingido.\n");
                }
                break;

            case 3:   /* consulta por matrícula, só entre os alunos já cadastrados */
                busca_aluno(alunos, qtdAlunos);
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}
/* --------------------------------------------------------------------------------------------- */
