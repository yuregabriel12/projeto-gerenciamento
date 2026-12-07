#include "struct.h"

/* Prototipos: avisam o compilador que as funcoes existem (o codigo delas esta no funcoes.c) */
void cadastrarAluno(Aluno alunos[], int qtdAlunos);
int buscarPosicao(Aluno alunos[], int qtdAlunos);
int calcularTotalHoras(Aluno *aluno);
void listarAtividades(Aluno alunos[], int qtdAlunos);
int validarCargaHoraria(int horas);
void registrarAtividade(Aluno *aluno);
int verificarSituacao(Aluno *aluno);
void exibirSituacao(Aluno *aluno);
void consultarAluno(Aluno alunos[], int qtdAlunos);
