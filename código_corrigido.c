#include <stdio.h>
#include <stdlib.h>
#include <string.h> // [ADICIONADO] Biblioteca padrão para manipulação de strings
#include <locale.h>

#define CARGA_MINIMA 100
#define MAX_ALUNOS 50
#define MAX_CERTIFICADOS 100
#define QTD_CATEGORIAS 7

typedef struct {
    char categoria[50];
    char titulo[100];
    int cargaHoraria;
} Certificado;

typedef struct {
    char nome[100];
    int matricula;
    char turma[20];
    char curso[50];
    Certificado certificados[MAX_CERTIFICADOS];
    int qtdCertificados;
} Aluno;

const char *CATEGORIAS[QTD_CATEGORIAS] = {
    "Eventos acadêmicos",
    "Cursos e oficinas",
    "Pesquisa e extensão",
    "Monitoria",
    "Publicações",
    "Experiência profissional",
    "Voluntariado"
};

int cadastrarAluno(Aluno *aluno, Aluno alunos[], int qtdAlunos);
void listarAtividades(Aluno alunos[], int qtdAlunos);
int validarCargaHoraria(int horas);
void registrarAtividade(Aluno *aluno);
// [CORRIGIDO] Adicionado 'const' nas funções que apenas leem dados (evita alterações acidentais)
int calcularTotalHoras(const Aluno *aluno);
int verificarSituacao(const Aluno *aluno);
void exibirSituacao(const Aluno *aluno);
void consultarAluno(Aluno alunos[], int qtdAlunos);
int lerInteiro(void);
int matriculaExiste(const Aluno alunos[], int qtdAlunos, int matricula);
void escolherCategoria(char destino[]);
void consultarTotal(Aluno alunos[], int qtdAlunos);
int buscarPosicao(const Aluno alunos[], int qtdAlunos);

// [CORRIGIDO] Parâmetro 'alunos' marcado como 'const'
int matriculaExiste(const Aluno alunos[], int qtdAlunos, int matricula) {
    for (int i = 0; i < qtdAlunos; i++) {
        if (alunos[i].matricula == matricula) {
            return 1;
        }
    }
    return 0;
}

int cadastrarAluno(Aluno *aluno, Aluno alunos[], int qtdAlunos) {
    int matricula;

    printf("Nome: ");
    // [CORRIGIDO] Verifica se scanf realmente leu 1 item (evita lixo de memória se falhar)
    if (scanf(" %99[^\n]", aluno->nome) != 1) {
        printf("Erro ao ler o nome.\n");
        return 0;
    }

    printf("Matricula: ");
    matricula = lerInteiro();
    while (matricula <= 0 || matriculaExiste(alunos, qtdAlunos, matricula)) {
        if (matricula <= 0) {
            printf("Invalido! Digite um numero maior que 0: ");
        } else {
            printf("Matricula ja cadastrada! Digite outra: ");
        }
        matricula = lerInteiro();
    }
    aluno->matricula = matricula;

    printf("Codigo da turma: ");
    // [CORRIGIDO] Validação do retorno do scanf
    if (scanf(" %19[^\n]", aluno->turma) != 1) {
        printf("Erro ao ler a turma.\n");
        return 0;
    }

    printf("Curso: ");
    // [CORRIGIDO] Validação do retorno do scanf
    if (scanf(" %49[^\n]", aluno->curso) != 1) {
        printf("Erro ao ler o curso.\n");
        return 0;
    }

    aluno->qtdCertificados = 0;
    printf("Aluno cadastrado!\n");
    return 1;
}

void listarAtividades(Aluno alunos[], int qtdAlunos) {
    // [CORRIGIDO] Substituída a leitura manual e o laço 'for' duplicado pela chamada a buscarPosicao()
    // [REMOVIDO] Variáveis 'matriculaBusca', 'encontrado' e o bloco 'if (!encontrado)' (já tratados em buscarPosicao)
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

    printf("\nTotal de horas acumuladas: %d horas\n",
           calcularTotalHoras(&alunos[pos]));
}

int validarCargaHoraria(int horas) {
    // [CORRIGIDO] Simplificado com operador ternário (removido o bloco if/else verboso)
    return horas > 0 ? 1 : 0;
}

void escolherCategoria(char destino[]) {
    int opcao;

    printf("Categoria:\n");
    for (int i = 0; i < QTD_CATEGORIAS; i++) {
        printf("  %d - %s\n", i + 1, CATEGORIAS[i]);
    }
    printf("Escolha: ");
    opcao = lerInteiro();

    while (opcao < 1 || opcao > QTD_CATEGORIAS) {
        printf("Invalido! Escolha de 1 a %d: ", QTD_CATEGORIAS);
        opcao = lerInteiro();
    }

    int k = 0;
    while (CATEGORIAS[opcao - 1][k] != '\0' && k < 49) {
        destino[k] = CATEGORIAS[opcao - 1][k];
        k++;
    }
    destino[k] = '\0';
}

void registrarAtividade(Aluno *aluno) {
    int pos = aluno->qtdCertificados;

    if (pos >= MAX_CERTIFICADOS) {
        printf("Limite de certificados atingido.\n");
        return;
    }

    escolherCategoria(aluno->certificados[pos].categoria);

    printf("Titulo: ");
    // [CORRIGIDO] Adicionada checagem do retorno de scanf()
    if (scanf(" %99[^\n]", aluno->certificados[pos].titulo) != 1) {
        printf("Erro ao ler o titulo.\n");
        return;
    }

    printf("Carga horaria: ");
    aluno->certificados[pos].cargaHoraria = lerInteiro();

    while (!validarCargaHoraria(aluno->certificados[pos].cargaHoraria)) {
        printf("Invalido! Digite um numero maior que 0: ");
        aluno->certificados[pos].cargaHoraria = lerInteiro();
    }

    aluno->qtdCertificados++;
    printf("Certificado registrado!\n");
}

// [CORRIGIDO] Parâmetro 'aluno' marcado como 'const'
int calcularTotalHoras(const Aluno *aluno) {
    int total = 0;

    for (int i = 0; i < aluno->qtdCertificados; i++) {
        total += aluno->certificados[i].cargaHoraria;
    }
    return total;
}

// [CORRIGIDO] Parâmetro 'aluno' marcado como 'const' e retorno simplificado
int verificarSituacao(const Aluno *aluno) {
    return calcularTotalHoras(aluno) >= CARGA_MINIMA ? 1 : 0;
}

// [CORRIGIDO] Parâmetro 'aluno' marcado como 'const'
void exibirSituacao(const Aluno *aluno) {
    int total = calcularTotalHoras(aluno);

    printf("\nTotal acumulado: %dh\n", total);

    // [CORRIGIDO] Usa diretamente a variável 'total' já calculada acima
    // [REMOVIDO] Chamada redundante a verificarSituacao(aluno), que recalculava todas as horas novamente
    if (total >= CARGA_MINIMA) {
        printf("Carga horária de atividades complementares concluída.\n");
    } else {
        printf("Carga horária não concluída.\n");
        printf("Total realizado: %dh | Horas restantes: %dh\n",
               total, CARGA_MINIMA - total);
    }
}

void consultarAluno(Aluno alunos[], int qtdAlunos) {
    // [CORRIGIDO] Reutiliza buscarPosicao() em vez de repetir a leitura e busca linear
    // [REMOVIDO] Variáveis 'matricula', 'encontrado' e o laço 'for' duplicado
    int pos = buscarPosicao(alunos, qtdAlunos);
    if (pos == -1) {
        return;
    }

    printf("\n------ Aluno encontrado ------\n");
    printf("Nome: %s\n", alunos[pos].nome);
    printf("Matricula: %d\n", alunos[pos].matricula);
    printf("Turma: %s\n", alunos[pos].turma);
    printf("Curso: %s\n", alunos[pos].curso);

    printf("\nCertificados (%d):\n", alunos[pos].qtdCertificados);
    if (alunos[pos].qtdCertificados == 0) {
        printf("  Nenhum certificado registrado.\n");
    }
    for (int j = 0; j < alunos[pos].qtdCertificados; j++) {
        printf("  %d) [%s] %s - %dh\n", j + 1,
               alunos[pos].certificados[j].categoria,
               alunos[pos].certificados[j].titulo,
               alunos[pos].certificados[j].cargaHoraria);
    }

    exibirSituacao(&alunos[pos]);
}

void consultarTotal(Aluno alunos[], int qtdAlunos) {
    int pos = buscarPosicao(alunos, qtdAlunos);

    if (pos != -1) {
        printf("\nAluno: %s\n", alunos[pos].nome);
        printf("Total de carga horária acumulada: %dh\n",
               calcularTotalHoras(&alunos[pos]));
    }
}

int lerInteiro(void) {
    int valor, c;
    int lidos = scanf("%d", &valor);

    if (lidos == EOF) {
        printf("\nEntrada encerrada.\n");
        exit(0);
    }

    while ((c = getchar()) != '\n' && c != EOF);

    if (lidos != 1) return -1;
    return valor;
}

// [CORRIGIDO] Parâmetro 'alunos' marcado como 'const'
int buscarPosicao(const Aluno alunos[], int qtdAlunos) {
    printf("Digite a matricula do aluno: ");
    int matricula = lerInteiro();

    // [ADICIONADO] Validação imediata para impedir busca no vetor quando o usuário digita letras ou <= 0
    if (matricula <= 0) {
        printf("Matricula invalida. Digite apenas numeros maiores que 0.\n");
        return -1;
    }

    for (int i = 0; i < qtdAlunos; i++) {
        if (alunos[i].matricula == matricula) {
            return i;
        }
    }
    printf("Esta matrícula não consta na instituição.\n");
    return -1;
}

int main(void) {
    setlocale(LC_ALL, "Portuguese");

    static Aluno alunos[MAX_ALUNOS];
    int qtdAlunos = 0;
    int opcao, pos;

    do {
        printf("\n=== SISTEMA DE GERENCIAMENTO DE ATIVIDADES COMPLEMENTARES ===\n");
        printf("1 - Cadastrar/identificar aluno\n");
        printf("2 - Registrar certificado/atividade\n");
        printf("3 - Listar atividades de um aluno\n");
        printf("4 - Consultar total de carga horária\n");
        printf("5 - Consultar situação de conclusão\n");
        printf("6 - Pesquisar aluno por matrícula\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        opcao = lerInteiro();

        switch (opcao) {
            case 1:
                if (qtdAlunos < MAX_ALUNOS) {
                    if (cadastrarAluno(&alunos[qtdAlunos], alunos, qtdAlunos)) {
                        qtdAlunos++;
                    }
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
                listarAtividades(alunos, qtdAlunos);
                break;

            case 4:
                consultarTotal(alunos, qtdAlunos);
                break;

            case 5:
                pos = buscarPosicao(alunos, qtdAlunos);
                if (pos != -1) {
                    exibirSituacao(&alunos[pos]);
                }
                break;

            case 6:
                consultarAluno(alunos, qtdAlunos);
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