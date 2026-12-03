/* ------------ HYAN -----------------*/
struct Aluno{
    char nome[100];
    int matricula;
    int turma[20];
    char curso[50];
    Certificado certificados[100];
    int qtdCertificados;
};


/* ------------ YURE -----------------*/
struct Certificado {
    char categoria[50];
    char titulo[100];
    int cargaHoraria;
} ;