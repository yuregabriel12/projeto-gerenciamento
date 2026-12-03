#include <stdio.h>
struct Dados_aluno {
    char nome[150];
    int matricula;
    int cod_turma;
    char curso[80];
};

void cadastro_aluno (struct Dados_aluno info_aluno[], int tamanho){
    for (int cont=0; cont<tamanho; cont ++){
        printf("Digite o nome do aluno: ");
        scanf(" %149[^\n]", info_aluno[cont].nome);
        
        printf("Digite a matricula: ");
        scanf("%d", &info_aluno[cont].matricula);
        
        printf("Digite o codigo da turma: ");
        scanf("%d", &info_aluno[cont].cod_turma);
        
        printf("Digite o curso: ");
        scanf(" %79[^\n]", info_aluno[cont].curso);
    }
}
 
void busca_aluno (struct Dados_aluno info_aluno[], int tamanho){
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

 
            
int main(){
    struct Dados_aluno info_aluno[3];
    
 cadastro_aluno(info_aluno, 3);
 busca_aluno(info_aluno, 3);
    return 0;
}