#ifndef PALAVRA_H
#define PALAVRA_H

#include <iostream>
#include <string>   
#include <new> 
#include <math.h> 

using namespace std;

class Indice
{
private:
    string palavra;
    int chave;
    int documento;
    int repeticao;
    float peso;
    Indice* prox;
    
public:
    Indice();
    void SetValores(string Indice, int chave, int documento, int repeticao);
    void SetPeso(int D, int frequenciaDoc);
    string GetPalavra();
    int GetChave();
    int GetDocumento();
    int GetRepeticao();
    float GetPeso();

friend class ListaMsmPalavra;
};

#endif