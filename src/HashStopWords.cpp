#include "HashStopWords.h"

//Construtor
//Entrada: tamanho do hash
HashStopWords::HashStopWords(int qnt)
{
    this->qnt = qnt;
    TabelaStopWords = new ListaEncadeadaStopWords[qnt];
}

//Entrada: palavra
//Saida: chave da palavra
int HashStopWords::Hash(string palavra)
{
    const int p = 31;
    const int m = qnt;
    long long hash_value = 0;
    long long p_pow = 1;
    for (char c : palavra) {
        hash_value = (hash_value + (c - 'a' + 1) * p_pow) % m;
        p_pow = (p_pow * p) % m;
    }
    return hash_value;
}

//Entrada: palavra
void HashStopWords::Insere(string item)
{
    StopWords aux;
    int chave = Hash(item);
    aux.SetValores(item, chave);
    TabelaStopWords[chave].InsereFinal(aux);
}

//Entrada: palavra
//Saida: verdadeiro caso a palavra esteja no hash e falso caso contrario
bool HashStopWords::PalavraEhStopWord(string palavra)
{
    int pos = Hash(palavra);
    if(TabelaStopWords[pos].tamanho == 0)
    {
        return false;
    }
    if(TabelaStopWords[pos].naLista(palavra)) return true;
    else return false;
}

//Destrutor
HashStopWords::~HashStopWords()
{
    for(int i = 0; i < qnt; i++)
    {
        TabelaStopWords[i].Limpa();
    }
}