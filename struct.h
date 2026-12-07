/* ======================= STRUCTS =======================
   O Certificado vem primeiro porque o Aluno usa ele la dentro. */

/* Yure: ficha de cada certificado */
typedef struct {
    char categoria[50];
    char titulo[100];
    int cargaHoraria;
} Certificado;

/* Hyan: ficha do aluno (guarda ate 100 certificados) */
typedef struct {
    char nome[100];
    int matricula;
    int turma;
    char curso[50];
    Certificado certificados[100];
    int qtdCertificados;   // quantos certificados ja foram registrados
} Aluno;
