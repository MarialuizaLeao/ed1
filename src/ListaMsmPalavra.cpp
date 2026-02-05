#include "ListaMsmPalavra.h"

//Entrada: numero total de documentos
void ListaMsmPalavra::SetTdsPesos(int D)
{
    Indice* aux = primeira->prox;
    for(int i = 0; i < tamanho; i++)
    {
        aux->SetPeso(D, tamanho);
        aux = aux->prox;
    }
}

//Saida: tamanho da lista
int ListaMsmPalavra::GetTamanho()
{
    return tamanho;
}

//Entrada: numero do documento
//Saida: peso da palavra naquele documento
float ListaMsmPalavra::PesoDaPalavraNoArquivo(int documento)
{
    int i = 0;
    Indice* aux = primeira->prox;
    while(i < tamanho)
    {
        if(aux->GetDocumento() == documento) return aux->GetPeso();
        aux = aux->prox;
        i++;
    }
    return 0;
}

//Construtor
ListaMsmPalavra::ListaMsmPalavra()
{
    primeira = new Indice();
    ultima = primeira;
    tamanho = 0;
    proxLista = nullptr;
}

//Construtor
ListaMsmPalavra::~ListaMsmPalavra()
{
    Limpa();
}

//Entrada: posicao e se deve parar antes ou depois
//Saida: ponteiro para a palavra antes ou depois da posicao desejada
Indice* ListaMsmPalavra::Posiciona(int pos,bool antes = false)
{
    Indice* p;
    if((pos > tamanho) || (pos <= 0))
    {

    }
    p = primeira;
    for(int i = 1; i < pos; i++)
    {
        p = p->prox;
    }
    if(!antes)
    {
        p = p->prox;
    }
    return p;
}

//Entrada: palavra, sua chave, numero do documento e sua repeticao
void ListaMsmPalavra::Insere(string palavra, int chave, int documento, int repeticao)
{
    int pos = 1;
    int i = tamanho;
    Indice* aux = primeira->prox;
    while(i--)
    {
        if(aux->GetRepeticao() < repeticao) break;
        pos++;
        aux = aux->prox;
    }
    if(pos == 1) InsereInicioMsmPalavra(palavra, chave, documento, repeticao);
    else
    {
        if(pos == tamanho) InsereFinalMsmPalavra(palavra, chave, documento, repeticao);
        else InsereMeioMsmPalavra(palavra, chave, documento, repeticao, pos);
    }
}

//Entrada: palavra, sua chave, numero do documento e sua repeticao
void ListaMsmPalavra::InsereInicioMsmPalavra(string palavra, int chave, int documento, int repeticao)
{
    Indice* nova;
    nova = new Indice();
    nova->SetValores(palavra,chave,documento,repeticao);
    nova->prox = primeira->prox;
    primeira->prox = nova;
    tamanho++;

    if(nova->prox == nullptr)
    {
        ultima = nova;
    }
}

//Entrada: palavra, sua chave, numero do documento e sua repeticao
void ListaMsmPalavra::InsereFinalMsmPalavra(string palavra, int chave, int documento, int repeticao)
{
    Indice* nova;
    nova = new Indice();
    nova->SetValores(palavra,chave,documento,repeticao);
    ultima->prox = nova;
    ultima = nova;
    tamanho++;
}

//Entrada: palavra, sua chave, numero do documento, sua repeticao e posicao a ser inserida na lista
void ListaMsmPalavra::InsereMeioMsmPalavra(string palavra, int chave, int documento, int repeticao, int pos)
{
    Indice* p;
    Indice* nova;
    p = Posiciona(pos, true);
    nova  = new Indice();
    nova->SetValores(palavra,chave,documento,repeticao);
    nova->prox = p->prox;
    p->prox = nova;
    tamanho++;

    if(nova->prox == nullptr)
    {
        ultima = nova;
    }
}

//Saida: verdadeiro caso a lista esteja vazia e falso caso contrario
bool ListaMsmPalavra::Vazia()
{
    if(tamanho == 0) return true;
    else return false;
}

//Entrada: palavra
//Saida: verdadeiro caso a palavra da lista seja igual a palavra passada como parametro e falso caso contrario
bool ListaMsmPalavra::MsmPalavra(string palavra)
{
    if(primeira->prox->palavra == palavra) return true;
    else return false;
}

//Deleta as palavras da lista deixando so a primeira
void ListaMsmPalavra::Limpa()
{
    Indice* p;
    p = primeira->prox;
    while(p != nullptr)
    {
        primeira->prox = p->prox;
        delete p;
        p = primeira->prox;
    }
    ultima = primeira;
    tamanho = 0;
}