#include "funcoes.h"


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
void busca_aluno(struct Dados_aluno info_aluno[], int tamanho){
    int escolha;
    int encontrado = 0;
    
    printf("Digite a matricula do aluno: ");
    scanf("%d", &escolha);
 
    for (int cont=0; cont< tamanho; cont++){
        if(escolha== info_aluno[cont].matricula){
            printf("\n------Aluno encontrado-------\n");
            printf("Nome: %s ", info_aluno[cont].nome);
            printf("Matricula: %d ", info_aluno[cont].matricula);
            printf("Codigo da turma: %d ", info_aluno[cont].cod_turma);
            printf("Curso: %s ", info_aluno[cont].curso);
            encontrado =1;
            break;
        }
    }

    if (!encontrado){
        printf("Esta matricula nao consta na instituicao");
    }    
}
/* --------------------------------------------------------------------------------------------- */




/* ----------------------- LOBO | LISTAR ATIVIDADES E TOTAL DE HORAS --------------------------- */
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
    if (calcularTotalHoras(aluno) >= HORAS_NECESSARIAS) {
        return 1;
    }
    return 0;
}


void exibirSituacao(Aluno *aluno) {
    int total = calcularTotalHoras(aluno);

    printf("\nTotal acumulado: %dh\n", total);

    if (verificarSituacao(aluno)) {
        printf("Carga horaria de atividades complementares concluida.\n");
    } else {
        printf("Carga horaria nao concluida.\n");
        printf("Total realizado: %dh | Horas restantes: %dh\n",
               total, HORAS_NECESSARIAS - total);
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
        printf("Esta matricula nao consta na instituicao.\n");
    }
}

/* --------------------------------------------------------------------------------------------- */




/* ------------------------------------------- ARQUIVOS ---------------------------------------- */
void salvarDados(Aluno alunos[], int qtdAlunos) {
    FILE *arq;

    arq = fopen("dados.bin", "wb");
    if (arq == NULL) {
        printf("Erro ao salvar o arquivo.\n");
        return;
    }

    fwrite(&qtdAlunos, sizeof(int), 1, arq);
    fwrite(alunos, sizeof(Aluno), qtdAlunos, arq);
    fclose(arq);
}

/* Le o arquivo e devolve quantos alunos foram carregados */
int carregarDados(Aluno alunos[]) {
    FILE *arq;
    int qtdAlunos = 0;

    arq = fopen("dados.bin", "rb");
    if (arq == NULL) {
        return 0;   /* arquivo ainda nao existe: comeca vazio */
    }

    fread(&qtdAlunos, sizeof(int), 1, arq);
    fread(alunos, sizeof(Aluno), qtdAlunos, arq);
    fclose(arq);

    return qtdAlunos;
}
/* --------------------------------------------------------------------------------------------- */
