#include "ListaMsmChave.h"

//Construtor
ListaMsmChave::ListaMsmChave()
{
    primeira = new ListaMsmPalavra();
    ultima = primeira;
    tamanho = 0;
}

//Destrutor
ListaMsmChave::~ListaMsmChave()
{
    Limpa();
    delete primeira;
}

//Deleta todas as listas encadeadas menos a primeira
void ListaMsmChave::Limpa()
{
    ListaMsmPalavra* p;
    p = primeira->proxLista;
    while(p != nullptr)
    {
        primeira->proxLista = p->proxLista;
        delete p;
        p = primeira->proxLista;
    }
    ultima = primeira;
    tamanho = 0;
}

//Saida: verdadeiro caso nenhuma lista encadiada tenha sido criada e falso caso contrario
bool ListaMsmChave::Vazia()
{
    if(tamanho == 0) return true;
    else return false;
}

//Entrada: numero total de documentos
void ListaMsmChave::SetTdsPesos(int D)
{
    ListaMsmPalavra* aux = primeira->proxLista;
    for(int i = 0; i < tamanho; i++)
    {
        aux->SetTdsPesos(D);
        aux = aux->proxLista;
    }
}

//Entrada: numero do documento e a palavra
//Saida: peso da pelavra no documento desejado
float ListaMsmChave::PesoDaPalavraNoArquivo(int documento, string palavra)
{
    ListaMsmPalavra* aux = ListaDaPalavra(palavra);
    float peso = aux->PesoDaPalavraNoArquivo(documento);
    return peso;
}

//Entrada: palavra
//Saida: ponteiro para a lista encadiada da palavra
ListaMsmPalavra* ListaMsmChave::ListaDaPalavra(string palavra)
{
    ListaMsmPalavra* aux = primeira->proxLista;
    for(int i = 0; i < tamanho; i++)
    {
        if(aux->MsmPalavra(palavra)) return aux;
        aux = aux->proxLista;
    }
    return nullptr;
}

//Entrada: palavra, sua chave, documento de origem e sua reprticao
void ListaMsmChave::Insere(string palavra, int chave, int documento, int repeticao)
{
    if(Vazia())
    {
        ListaMsmPalavra* nova;
        nova = new ListaMsmPalavra();
        nova->InsereInicioMsmPalavra(palavra, chave, documento, repeticao);
        nova->proxLista = primeira->proxLista;
        primeira->proxLista = nova;
        tamanho++;
        ultima = nova;
    }
    //caso a posicao tiver ocupada e tiver mais d uma lista
    else
    {
        ListaMsmPalavra* aux = ListaDaPalavra(palavra);
        //encontrar uma lista da msm palavra
        if(aux != nullptr)
        {
            aux->Insere(palavra, chave, documento, repeticao);
        } 
        //caso nao estiver uma lista para esta palavra criar uma nova no final da lista de listas
        else
        {
            ListaMsmPalavra* nova;
            nova = new ListaMsmPalavra();
            //inserir no comeco dessa lista
            nova->InsereInicioMsmPalavra(palavra, chave, documento, repeticao);
            ultima->proxLista = nova;
            ultima = nova;
            tamanho++;
        }
    }
}