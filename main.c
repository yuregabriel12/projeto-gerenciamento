#include <stdio.h>
#include "funcoes.h"

/* ======================= MAIN (Henrique) ======================= */
int main(void) {
    Aluno alunos[50];    // ate 50 alunos
    int qtdAlunos = 0;   // quantos alunos ja foram cadastrados
    int opcao, pos;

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
            case 1:
                if (qtdAlunos < 50) {
                    cadastrarAluno(alunos, qtdAlunos);
                    qtdAlunos++;
                } else {
                    printf("Limite de alunos atingido.\n");
                }
                break;

            case 2:
                pos = buscarPosicao(alunos, qtdAlunos);
                if (pos != -1) {
                    registrarAtividade(&alunos[pos]);
                }
                break;

            case 3:
                consultarAluno(alunos, qtdAlunos);
                break;

            case 4:
                listarAtividades(alunos, qtdAlunos);
                break;

            case 5:
                pos = buscarPosicao(alunos, qtdAlunos);
                if (pos != -1) {
                    exibirSituacao(&alunos[pos]);
                }
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opção inválida.\n");
        }
    } while (opcao != 0);   // repete o menu ate digitar 0

    return 0;
}
