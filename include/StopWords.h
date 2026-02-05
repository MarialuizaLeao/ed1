#ifndef STOPWORDS_H
#define STOPWORDS_H

#include <iostream>
#include <string>   
#include <new>  

using namespace std;

class StopWords
{
private:
    string palavra;
    int chave;
    StopWords* prox = nullptr;
public:
    StopWords();
    void SetValores(string palavra, int chave);
    int GetChave();
    string GetPalavra();

friend class ListaEncadeadaStopWords;
};

#endif