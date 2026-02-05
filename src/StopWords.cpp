#include "StopWords.h"

//Construtor
StopWords::StopWords()
{
    palavra = "";
    chave = -1;
    prox = nullptr;
}

//Entrada: palavra e sua chave
void StopWords::SetValores(string palavra, int chave)
{
    this->palavra = palavra;
    this->chave = chave;
}

//Saida: chave da palavra
int StopWords::GetChave()
{
    return chave;
}

//Saida: palavra
string StopWords::GetPalavra()
{
    return palavra;
}