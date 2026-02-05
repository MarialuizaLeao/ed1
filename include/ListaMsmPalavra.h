#ifndef LISTAMSMPALAVRA_H
#define LISTAMSMPALAVRA_H

#include "Indice.h"

class ListaMsmPalavra
{
private:
    int tamanho;
    Indice* primeira;
    Indice* ultima;
    ListaMsmPalavra* proxLista;
    Indice* Posiciona(int pos, bool antes);
    void InsereInicioMsmPalavra(string palavra, int chave, int documento, int repeticao);
    void InsereMeioMsmPalavra(string palavra, int chave, int documento, int repeticao, int pos);
    void InsereFinalMsmPalavra(string palavra, int chave, int documento, int repeticao);

public:
    ListaMsmPalavra();
    ~ListaMsmPalavra();
    int GetTamanho();
    void Insere(string palavra, int chave, int documento, int repeticao);
    bool MsmPalavra(string palavra);
    void SetTdsPesos(int D);
    float PesoDaPalavraNoArquivo(int documento);
    bool Vazia();
    void Limpa();

friend class ListaMsmChave;
};

#endif