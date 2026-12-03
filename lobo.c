int calcularTotalHoras(Taluno aluno)

{
    int soma = 0;
    for(int i = 0; i < aluno.total_certificado; i++)
    {
        soma += aluno.Certificados[i].carga_horaria;
    }
    return soma;

    void listarAtividade()
    {
        int mat_busca, busca;
    }
}