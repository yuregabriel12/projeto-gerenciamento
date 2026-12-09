#include <stdio.h>

typedef struct {
    char categoria[50];
    char titulo[100];
    int cargaHoraria;
} Certificado;


typedef struct {
    char nome[100];
    int matricula;
    int turma;
    char curso[50];
    Certificado certificados[100];
    int qtdCertificados;  
} Aluno;

void cadastrarAluno(Aluno alunos[], int qtdAlunos) {
    Aluno *aluno = &alunos[qtdAlunos];  
    int valida = 0;                     

    printf("Nome: ");
    scanf(" %99[^\n]", aluno->nome);   


    while (valida == 0) {
        printf("Matricula: ");
        scanf("%d", &aluno->matricula);
        valida = 1;                     

        if (aluno->matricula <= 0) {
            printf("Matricula invalida! Digite um numero maior que 0.\n");
            valida = 0;
        }

    
        for (int i = 0; i < qtdAlunos; i++) {
            if (alunos[i].matricula == aluno->matricula) {
                printf("Ja existe um aluno com essa matricula!\n");
                valida = 0;
            }
        }
    }

    printf("Codigo da turma: ");
    scanf("%d", &aluno->turma);
    printf("Curso: ");
    scanf(" %49[^\n]", aluno->curso);

    aluno->qtdCertificados = 0;        
    printf("Aluno cadastrado!\n");
}


int buscarPosicao(Aluno alunos[], int qtdAlunos) {
    int matricula;

    printf("Digite a matricula do aluno: ");
    scanf("%d", &matricula);

    for (int i = 0; i < qtdAlunos; i++) {
        if (alunos[i].matricula == matricula) {
            return i;
        }
    }

    printf("Esta matricula nao consta na instituicao.\n");
    return -1;
}

int calcularTotalHoras(Aluno *aluno) {
    int total = 0;

    for (int i = 0; i < aluno->qtdCertificados; i++) {
        total += aluno->certificados[i].cargaHoraria;  
    }
    return total;
}

void listarAtividades(Aluno alunos[], int qtdAlunos) {
    int pos = buscarPosicao(alunos, qtdAlunos);

    if (pos == -1) {
        return;  
    }

    printf("\n------ ATIVIDADES DO ALUNO ------\n");
    printf("Nome: %s\n", alunos[pos].nome);
    printf("Matricula: %d\n", alunos[pos].matricula);

    if (alunos[pos].qtdCertificados == 0) {
        printf("\nNenhuma atividade cadastrada.\n");
    } else {
       
        for (int j = 0; j < alunos[pos].qtdCertificados; j++) {
            printf("\nAtividade %d\n", j + 1);  
            printf("Categoria: %s\n", alunos[pos].certificados[j].categoria);
            printf("Titulo: %s\n", alunos[pos].certificados[j].titulo);
            printf("Carga horaria: %d horas\n", alunos[pos].certificados[j].cargaHoraria);
        }
    }

    printf("\nTotal de horas acumuladas: %d horas\n", calcularTotalHoras(&alunos[pos]));
}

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

    printf("\n=== CATEGORIAS ===\n"
       "- Eventos acadêmicos\n"
       "- Cursos e oficinas\n"
       "- Pesquisa e extensão\n"
       "- Monitoria\n"
       "- Publicações\n"
       "- Experiência profissional\n"
       "- Voluntariado\n"
       "Escreva sua categoria: ");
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


int verificarSituacao(Aluno *aluno) {
    if (calcularTotalHoras(aluno) >= 100) {
        return 1;
    }
    return 0;
}

void exibirSituacao(Aluno *aluno) {
    int total = calcularTotalHoras(aluno);

    printf("\nTotal acumulado: %dh\n", total);

    if (verificarSituacao(aluno)) {
        printf("Carga horária de atividades complementares concluída.\n");
    } else {
        printf("Carga horária não concluída.\n");
        printf("Total realizado: %dh | Horas restantes: %dh\n", total, 100 - total);
    }
}

void consultarAluno(Aluno alunos[], int qtdAlunos) {
    int pos = buscarPosicao(alunos, qtdAlunos);

    if (pos == -1) {
        return;
    }

    printf("\n------ Aluno encontrado ------\n");
    printf("Nome: %s\n", alunos[pos].nome);
    printf("Matricula: %d\n", alunos[pos].matricula);
    printf("Turma: %d\n", alunos[pos].turma);
    printf("Curso: %s\n", alunos[pos].curso);

    printf("\nCertificados (%d):\n", alunos[pos].qtdCertificados);
    if (alunos[pos].qtdCertificados == 0) {
        printf("Nenhum certificado registrado.\n");
    }
    for (int j = 0; j < alunos[pos].qtdCertificados; j++) {
        printf("  %d) [%s] %s - %dh\n", j + 1,
               alunos[pos].certificados[j].categoria,
               alunos[pos].certificados[j].titulo,
               alunos[pos].certificados[j].cargaHoraria);
    }

    exibirSituacao(&alunos[pos]);   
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
    } while (opcao != 0);   

    return 0;
}
