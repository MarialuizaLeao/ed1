#ifndef LISTAMSMCHAVE_H
#define LISTAMSMCHAVE_H

#include "ListaMsmPalavra.h"

class ListaMsmChave
{
private:
    ListaMsmPalavra* primeira;
    ListaMsmPalavra* ultima;
    int tamanho;
    ListaMsmPalavra* ListaDaPalavra(string palavra);
    
public:
    ListaMsmChave();
    ~ListaMsmChave();
    bool Vazia();
    void Insere(string palavra, int chave, int documento, int repeticao);
    void SetTdsPesos(int D);
    float PesoDaPalavraNoArquivo(int documento, string palavra);
    void Limpa();

friend class Hash_LE;
};

#endif