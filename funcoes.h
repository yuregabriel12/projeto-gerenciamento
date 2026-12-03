#include "struct.h" 


/* ----------------------- HYAN | CADASTRO DE ALUNOS E CERTIFICADOS ---------------------------- */
void cadastrarAluno(Aluno *aluno);
int buscarAluno(Aluno alunos[], int qtdAlunos, int matricula);
/* --------------------------------------------------------------------------------------------- */



/* ----------------------- LOBO | LISTAR ATIVIDADES E TOTAL DE HORAS --------------------------- */
void listarAtividades(Aluno *aluno);
int calcularTotalHoras(Aluno *aluno);
/* --------------------------------------------------------------------------------------------- */



/* -------------- YURE | REGISTRAR ATIVIDADES E VALIDAÇÃO DA CARGA HORARIA --------------------- */
int validarCargaHoraria(int horas);
void registrarAtividade(Aluno *aluno);
/* --------------------------------------------------------------------------------------------- */




/* ----------------- VINICIUS | VERIFICAÇÃO DE SITUAÇÃO E CONSULTAR ALUNO ---------------------- */
void verificarSituacao(Aluno *aluno);
void consultarAluno(Aluno *aluno);
/* --------------------------------------------------------------------------------------------- */


/* ------------------------------------------- ARQUIVOS ---------------------------------------- */
void salvarDados(Aluno alunos[], int qtdAlunos);
int carregarDados(Aluno alunos[]);
/* --------------------------------------------------------------------------------------------- */








