#include "Hash.h"

//Construtor
//Entrada: tamanho do hash
Hash_LE::Hash_LE(int qntPalavras)
{
    tamanho = qntPalavras;
    Tabela = new ListaMsmChave[tamanho];
}

//Destrutor
Hash_LE::~Hash_LE()
{
    for(int i = 0; i < tamanho; i++)
    {
        Tabela[i].Limpa();
    }
}

//Entrada: palavra, numedo do documento e sua recorrencia
void Hash_LE::Insere(string item, int documento, int recorrencia)
{
    int pos;
    pos = Hash(item);
    Tabela[pos].Insere(item, pos, documento, recorrencia);
}

//Entrada: numero total de documentos
void Hash_LE::SetPesos(int D)
{
    for(int i = 0; i < tamanho; i++)
    {
        if(!Tabela[i].Vazia()) Tabela[i].SetTdsPesos(D);
    } 
}

//Entrada: numero do arquivo e a palavra
//Saida: peso da palavra no arquivo
float Hash_LE::PesoDaPalavraNoArquivo(int documento, string palavra)
{
    int pos;
    pos = Hash(palavra);
    float peso;
    peso = Tabela[pos].PesoDaPalavraNoArquivo(documento, palavra);
    return peso;
}

//Entrada: palavra
//Saida: chave da palavra
int Hash_LE::Hash(string palavra)
{
    const int p = 31;
    const int m = tamanho;
    long long hash_value = 0;
    long long p_pow = 1;
    for (char c : palavra) {
        hash_value = (hash_value + (c - 'a' + 1) * p_pow) % m;
        p_pow = (p_pow * p) % m;
    }
    return hash_value;
}

//Entrada: palavra
//Saida: verdadeiro caso a palavra esteja no hash e falso caso contrario
bool Hash_LE::PossuiPalavra(string palavra)
{
    int pos;
    pos = Hash(palavra);
    ListaMsmPalavra* aux = Tabela[pos].ListaDaPalavra(palavra);
    if(aux == nullptr) return false;
    else return true;
}
