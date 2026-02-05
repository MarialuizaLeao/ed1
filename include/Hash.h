#ifndef HASH_H
#define HASH_H

#include "ListaMsmChave.h"

class Hash_LE
{
private:

    int Hash(string palavra);
    ListaMsmChave* Tabela;
    int tamanho;

public:
    int inferno = 0;
    Hash_LE(int qnt);
    ~Hash_LE();
    void Insere(string item, int documento, int recorencia);
    void Remove(string palavra);
    void SetPesos(int D);
    float PesoDaPalavraNoArquivo(int documento, string palavra);
    bool PossuiPalavra(string Indice);
};

#endif