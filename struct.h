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
    Certificado certificados[100];
    int qtdCertificados;
} Aluno;
