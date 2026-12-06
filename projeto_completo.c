#include <stdio.h>

// [EXCLUIDO] Includes do main antigo: string.h nao e usado e o restante esta neste arquivo.
// #include <string.h>
// #include "funcoes.h"
// #include "struct.h"

/* ===== STRUCTS ===== */

/* ------------ YURE -----------------*/
/* Certificado vem primeiro porque Aluno usa esse tipo */
typedef struct {
    char categoria[50];
    char titulo[100];
    int cargaHoraria;
} Certificado;

/* ------------ HYAN -----------------*/
typedef struct {
    char nome[100];
    int matricula;
    char turma[20];             /* texto, por isso char e nao int */
    char curso[50];
    Certificado certificados[100];
    int qtdCertificados;
} Aluno;

/* ===== PROTOTIPOS ===== */
void cadastrarAluno(Aluno *aluno);
void listarAtividades(Aluno alunos[], int qtdAlunos);
int validarCargaHoraria(int horas);
void registrarAtividade(Aluno *aluno);
int calcularTotalHoras(Aluno *aluno);
int verificarSituacao(Aluno *aluno);
void exibirSituacao(Aluno *aluno);
void consultarAluno(Aluno alunos[], int qtdAlunos);

// [EXCLUIDO] Prototipos do funcoes.h do grupo: buscarAluno nunca foi implementada; arquivos nao sao pedidos no enunciado.
// int buscarAluno(Aluno alunos[], int qtdAlunos, int matricula);
// void salvarDados(Aluno alunos[], int qtdAlunos);
// int carregarDados(Aluno alunos[]);

/* ===== FUNCOES ===== */
/* ----------------------- HYAN | CADASTRO DE ALUNOS E CERTIFICADOS ---------------------------- */
void cadastrarAluno(Aluno *aluno) {
    printf("Nome: ");
    scanf(" %99[^\n]", aluno->nome);
    printf("Matricula: ");
    scanf("%d", &aluno->matricula);
    printf("Codigo da turma: ");
    scanf(" %19[^\n]", aluno->turma);
    printf("Curso: ");
    scanf(" %49[^\n]", aluno->curso);

    aluno->qtdCertificados = 0;
    printf("Aluno cadastrado!\n");
}
/* --------------------------------------------------------------------------------------------- */




// [EXCLUIDO] HYAN: usa struct Dados_aluno e cod_turma, que nao existem. Substituida por consultarAluno.
// void busca_aluno(struct Dados_aluno info_aluno[], int tamanho){
//     int escolha;
//     int encontrado = 0;
//
//     printf("Digite a matricula do aluno: ");
//     scanf("%d", &escolha);
//
//     for (int cont=0; cont< tamanho; cont++){
//         if(escolha== info_aluno[cont].matricula){
//             printf("\n------Aluno encontrado-------\n");
//             printf("Nome: %s ", info_aluno[cont].nome);
//             printf("Matricula: %d ", info_aluno[cont].matricula);
//             printf("Codigo da turma: %d ", info_aluno[cont].cod_turma);
//             printf("Curso: %s ", info_aluno[cont].curso);
//             encontrado =1;
//             break;
//         }
//     }
//
//     if (!encontrado){
//         printf("Esta matricula nao consta na instituicao");
//     }    
// }

/* ----------------------- LOBO | LISTAR ATIVIDADES E TOTAL DE HORAS --------------------------- */

/* Criação do void Listar atividades (antes o if estava solto)*/
void listarAtividades(Aluno alunos[], int qtdAlunos) {
    int matriculaBusca;
    int encontrado = 0;

    printf("Digite a matricula do aluno: ");
    if (scanf("%d", &matriculaBusca) != 1) {
        while (getchar() != '\n');
        printf("Matricula invalida. Digite apenas numeros.\n");
        return;
    }

    for (int i = 0; i < qtdAlunos; i++) {
        if (alunos[i].matricula == matriculaBusca) {

            printf("\n------ ATIVIDADES DO ALUNO ------\n");
            printf("Nome: %s\n", alunos[i].nome);
            printf("Matricula: %d\n", alunos[i].matricula);

            if (alunos[i].qtdCertificados == 0) {
                printf("\nNenhuma atividade cadastrada.\n");
            } else {

                for (int j = 0; j < alunos[i].qtdCertificados; j++) {
                    printf("\nAtividade %d\n", j + 1);
                    printf("Categoria: %s\n",
                           alunos[i].certificados[j].categoria);
                    printf("Titulo: %s\n",
                           alunos[i].certificados[j].titulo);
                    printf("Carga horaria: %d horas\n",
                           alunos[i].certificados[j].cargaHoraria);
                }
            }

            printf("\nTotal de horas acumuladas: %d horas\n",
                   calcularTotalHoras(&alunos[i]));

            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("Esta matricula nao consta na instituicao.\n");
    }
}

/* --------------------------------------------------------------------------------------------- */




/* -------------- YURE | REGISTRAR ATIVIDADES E VALIDAÇÃO DA CARGA HORARIA --------------------- */
int validarCargaHoraria(int horas) {
    if (horas > 0) {
        return 1;
    }
    return 0;
}

void registrarAtividade(Aluno *aluno) {
    int pos = aluno->qtdCertificados;

    if (pos >= 100) {
        printf("Limite de certificados atingido.\n");
        return;
    }

    printf("Categoria: ");
    scanf(" %49[^\n]", aluno->certificados[pos].categoria);

    printf("Titulo: ");
    scanf(" %99[^\n]", aluno->certificados[pos].titulo);

    printf("Carga horaria: ");
    scanf("%d", &aluno->certificados[pos].cargaHoraria);

    while (validarCargaHoraria(aluno->certificados[pos].cargaHoraria) == 0) {
        printf("Invalido! Digite um valor maior que 0: ");
        scanf("%d", &aluno->certificados[pos].cargaHoraria);
    }

    aluno->qtdCertificados++;
    printf("Certificado registrado!\n");
}
/* --------------------------------------------------------------------------------------------- */


/* ----------------- VINICIUS | VERIFICAÇÃO DE SITUAÇÃO E CONSULTAR ALUNO ---------------------- */
int calcularTotalHoras(Aluno *aluno) {
    int total = 0;

    for (int i = 0; i < aluno->qtdCertificados; i++) {
        total += aluno->certificados[i].cargaHoraria;
    }
    return total;
}


int verificarSituacao(Aluno *aluno) {
    if (calcularTotalHoras(aluno) >= 100) {
        return 1;
    }
    return 0;
}


void exibirSituacao(Aluno *aluno) {
    int total = calcularTotalHoras(aluno);

    printf("\nTotal acumulado: %dh\n", total);

    /* Ajuste na acentuação */
    if (verificarSituacao(aluno)) {
        printf("Carga horária de atividades complementares concluída.\n");
    } else {
        printf("Carga horária não concluída.\n");
        printf("Total realizado: %dh | Horas restantes: %dh\n",
               total, 100 - total);
    }
}


void consultarAluno(Aluno alunos[], int qtdAlunos) {
    int matricula;
    int encontrado = 0;

    printf("Digite a matricula do aluno: ");
    if (scanf("%d", &matricula) != 1) {
        while (getchar() != '\n');   
        printf("Matricula invalida. Digite apenas numeros.\n");
        return;
    }

    for (int i = 0; i < qtdAlunos; i++) {
        if (alunos[i].matricula == matricula) {
            printf("\n------ Aluno encontrado ------\n");
            printf("Nome: %s\n", alunos[i].nome);
            printf("Matricula: %d\n", alunos[i].matricula);
            printf("Turma: %s\n", alunos[i].turma);
            printf("Curso: %s\n", alunos[i].curso);

            printf("\nCertificados (%d):\n", alunos[i].qtdCertificados);
            if (alunos[i].qtdCertificados == 0) {
                printf("  Nenhum certificado registrado.\n");
            }
            for (int j = 0; j < alunos[i].qtdCertificados; j++) {
                printf("  %d) [%s] %s - %dh\n", j + 1,
                       alunos[i].certificados[j].categoria,
                       alunos[i].certificados[j].titulo,
                       alunos[i].certificados[j].cargaHoraria);
            }

            exibirSituacao(&alunos[i]);

            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("Esta matricula não consta na instituicao.\n");
    }
}

/* --------------------------------------------------------------------------------------------- */



/* ------------------------------------------- ARQUIVOS ---------------------------------------- */
/* excluido pois não pede no documento*/
/* --------------------------------------------------------------------------------------------- */


/* ----------------- HENRIQUE | MAIN PRINCIPAL ---------------------- */

/* Le um inteiro; se vier texto, limpa a linha e devolve -1 */
/* Foi adicionado a parte para conectar as funções com o INT MAIN*/
int lerInteiro(void) {
    int valor, lidos = scanf("%d", &valor);

    if (lidos == EOF) return 0;   /* fim da entrada: sai do programa */
    if (lidos != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return -1;
    }
    return valor;
}

/* Pede a matricula e devolve a posicao do aluno, ou -1 se nao existir */
int buscarPosicao(Aluno alunos[], int qtdAlunos) {
    printf("Digite a matricula do aluno: ");
    int matricula = lerInteiro();

    for (int i = 0; i < qtdAlunos; i++) {
        if (alunos[i].matricula == matricula) {
            return i;
        }
    }
    printf("Esta matricula nao consta na instituicao.\n");
    return -1;
}

int main(void) {
    Aluno alunos[50];
    int qtdAlunos = 0;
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
        opcao = lerInteiro();

        switch (opcao) {
            case 1:
                if (qtdAlunos < 50) {
                    cadastrarAluno(&alunos[qtdAlunos]);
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

            /* Correção de buscar_aluno para consultaraluno*/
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
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}