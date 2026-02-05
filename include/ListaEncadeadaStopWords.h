#ifndef LISTAENCADEADASTOPWORDS_H
#define LISTAENCADEADASTOPWORDS_H

#include "StopWords.h"

class ListaEncadeadaStopWords
{
private:
    StopWords* primeiro;
    StopWords* ultimo;
    int tamanho = 0;

public:
    ListaEncadeadaStopWords();
    ~ListaEncadeadaStopWords();
    void InsereFinal(StopWords novo);
    void Limpa();
    bool naLista(string palavra);
    bool vazia();

friend class HashStopWords;
};

#endif