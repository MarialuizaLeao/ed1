#include "Indice.h"

//Construtor
Indice::Indice()
{
    palavra = "";
    chave = -1;
    documento = 0;
    repeticao = 0;
    peso = 0;
    prox = nullptr;   
}

//Entrada: palavra, sua chave, documento de origem e repeticao
void Indice::SetValores(string palavra, int chave, int documento, int repeticao)
{
    this->palavra = palavra;
    this->chave = chave;
    this->documento = documento;
    this->repeticao = repeticao;
}

//Saida: palavra
string Indice::GetPalavra()
{
    return palavra;
}

//Saida: chave da palavra
int Indice::GetChave()
{
    return chave;
}

//Saida: numero do documento de origem
int Indice::GetDocumento()
{
    return documento;
}

//Saida: repeticao da palavra 
int Indice::GetRepeticao()
{
    return repeticao;
}

//Saida: peso da palavra
float Indice::GetPeso()
{
    return peso;
}

//Entrada: numero total de documentos e o numero de documentos que possuem essa msm palavra
void Indice::SetPeso(int D, int frequenciaDoc)
{

    float raridade = log((float)D / frequenciaDoc);
    peso = repeticao * raridade;
}