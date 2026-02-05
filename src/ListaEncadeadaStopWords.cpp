#include "ListaEncadeadaStopWords.h"

//Construtor
ListaEncadeadaStopWords::ListaEncadeadaStopWords()
{
    primeiro = new StopWords();
    ultimo = primeiro;
}

//Entrada: stopword
void ListaEncadeadaStopWords::InsereFinal(StopWords novo)
{
    StopWords* aux;
    aux = new StopWords();

    aux->SetValores(novo.GetPalavra(),novo.GetChave());
    
    if(tamanho == 0)
    {
        aux->prox = primeiro->prox;
        primeiro->prox = aux;
        ultimo = aux;
    }
    else
    {
        ultimo->prox = aux;
        ultimo = aux;
    }
    
    tamanho++;
}

//Entrada: palavra
//Saida: verdadeiro caso a palavra seja uma stopword que esteja na lista
bool ListaEncadeadaStopWords::naLista(string palavra)
{
    if(tamanho == 1)
    {
        if(primeiro->prox->GetPalavra() == palavra) return true;
        else return false;
    }
    else
    {
        StopWords* aux = primeiro->prox;
        while(aux != nullptr)
        {
            if(aux->GetPalavra() == palavra) return true;
            else aux = aux->prox;
        }
        return false;
    }
}

//Saida: verdadeira caso a lista esteja vazia e falso caso contrario
bool ListaEncadeadaStopWords::vazia()
{
    cout << tamanho;
    if(tamanho == 0) return true;
    else return false;
}

//Deleta todas as stopwords na lista menos a primeira
void ListaEncadeadaStopWords::Limpa()
{
    StopWords* p;
    p = primeiro->prox;
    while(p != nullptr)
    {
        primeiro->prox = p->prox;
        delete p;
        p = primeiro->prox;
    }
    ultimo = primeiro;
    tamanho = 0;
}

//Destrutor
ListaEncadeadaStopWords::~ListaEncadeadaStopWords()
{
    Limpa();
    delete primeiro;
}