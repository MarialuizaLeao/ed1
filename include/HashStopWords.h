#ifndef HASHSTOPWORDS_H
#define HASHSTOPWORD_H

#include "ListaEncadeadaStopWords.h"

class HashStopWords
{
private:
    int qnt;
    int Hash(string palavra);
    ListaEncadeadaStopWords* TabelaStopWords;
public:
    HashStopWords(int qnt);
    ~HashStopWords();
    bool PalavraEhStopWord(string palavra);
    void Insere(string item);
};

#endif