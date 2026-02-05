#include "Msgassert.h"
#include "HashStopWords.h"
#include "ListaEncadeadaStopWords.h"
#include "StopWords.h"
#include "Hash.h"
#include "ListaMsmChave.h"
#include "ListaMsmPalavra.h"
#include "Indice.h"
#include "Leitura.cpp"

#include <iostream>
#include <string.h>
#include <fstream>
#include <dirent.h>
#include <math.h>
#include <getopt.h>

using namespace std;

//variaveis globais para opcoes
char arquivoConsulta[100];
char arquivoRanking[100];
char arquivoCorpus[100];
char arquivoStopWords[100];

//Leitura dos argumentos passados pela linha de comando
void parse_args(int argc,char ** argv);

//Detectar o tamanho da pasta corpus
int TamanhoDoCorpus(const char * corpus);

//Estruturas para facilitar a leitura e insercao das palavras no hash
struct Recorencia
{
    int qnt = 0;
    string palavra = "";
};

struct PalavrasPorArquivo{
    int qnt = 0; 
    void DecidirTam(int qnt);
    Recorencia* palavras;
};

int main(int argc, char **argv){

    parse_args(argc, argv);

    ifstream arquivoStopwords(arquivoStopWords);
    string palavra;
    int qnt = 0;

    erroAssert(arquivoStopwords.is_open(), "Nao foi possivel abrir o arquivo de StopWords");

    //Contagem da quantidade de palavras StopWord
    while(!arquivoStopwords.eof())
    {
        arquivoStopwords >> palavra;
        qnt++;
    }

    //Colocando o cursor no inicio do arquivo novamente
    arquivoStopwords.clear();
    arquivoStopwords.seekg(0, ios::beg);

    //Declaracao do hash de stopwords com a quantidade de palavras que serao inseridas
    HashStopWords stopword(qnt);

    //Insercao das stopwords dentro do hash de stopwords
    while(!arquivoStopwords.eof())
    {
        arquivoStopwords >> palavra;
        stopword.Insere(palavra);
    }

    arquivoStopwords.close();

    string corpus = arquivoCorpus;
    int qntArquivos = TamanhoDoCorpus(corpus.c_str());
    string nomeArquivos[qntArquivos]; //Guarda o nome dos arquivos
    ifstream arquivos[qntArquivos]; //Guarda os arquivos

    DIR *dp;
    dp = opendir(corpus.c_str()); //Abrir o diretorio corpus

    struct dirent *ep;
    int i=0;

    //Inserir os arquivos e seus respectivos nomes nos vetores
    while ((ep = readdir (dp)) != NULL)
    {
        if(strcmp(ep->d_name,".") && strcmp(ep->d_name,"..")) 
        {
                arquivos[i].open(corpus + "/" + ep->d_name);
                erroAssert(arquivos[i].is_open(), "Nao foi possivel abrir o arquivo do corpus");
                string extensao = ep->d_name;
                if(extensao.substr(extensao.size() - 4, 4) == ".txt") extensao.erase(extensao.size() - 4, 4);
                nomeArquivos[i] = extensao;
                i++;
        }            
    }

    //Ordena os arquivos pelo nome dentro do vetor para que fique na ordem certa
    for(int i = 0; i < qntArquivos - 1; i++)
    {
        for(int j = 1; j < qntArquivos - i; j++)
        {
            if(nomeArquivos[j] > nomeArquivos[j - 1])
            {
                string aux = nomeArquivos[j - 1];
                nomeArquivos[j - 1] = nomeArquivos[j];
                nomeArquivos[j] = aux;
                arquivos[j - 1].swap(arquivos[j]);
            }
        }
    }

    PalavrasPorArquivo indice[qntArquivos]; //Guarda as palavras e a frequencia em cada arquivo
    int qntPalavrasArquivo[qntArquivos];
    string todasPalavrasSemRepeticao[9999];
    int totalPalavrasSemRepeticao = 0;

    //Contagem do numero de palavras que nao sao StopWords no total e em cada arquivo
    for(int k = 0; k < qntArquivos; k++)
    {
        int qntEsseArquivo = 0;
        string qntPalavrasSemRepeticao[1000];
        arquivos[k].seekg(0, ios::beg);

        while (!arquivos[k].eof())
        {
            //Para ignorar a quebra d linha

            arquivos[k] >> palavra;
            string array[1000] = {};
            string *ptr = QuebraDePalavras(array, palavra); //Um vetor com a palavra ou palavras tratadas

            bool inseriu = false;

            for(int j = 0; !ptr[j].empty();j++)
            {
                if(!stopword.PalavraEhStopWord(ptr[j])) //Testa para ver se eh uma StopWord
                {
                    if(totalPalavrasSemRepeticao == 0)
                    {
                        todasPalavrasSemRepeticao[totalPalavrasSemRepeticao] = ptr[j];
                        totalPalavrasSemRepeticao++;
                    }
                    if(qntEsseArquivo == 0) //Caso seja a primeira palavra do arquivo eh inserido no começo
                    {
                        qntPalavrasSemRepeticao[0] = ptr[j];
                        qntEsseArquivo++;
                    }
                    else 
                    {
                        for(int i = 0; i < qntEsseArquivo; i++) //Compara com tds as palavras ja lidas desse arquivo
                        {
                            if(qntPalavrasSemRepeticao[i] == ptr[j])
                            {
                                inseriu = true; //Caso seja igual ela ja foi inserida
                                break;
                            }
                        }
                        if(!inseriu) //Se a palavra ja nao foi inserida ela deve ser inserida no final
                        {
                            qntPalavrasSemRepeticao[qntEsseArquivo] = ptr[j];
                            qntEsseArquivo++;
                        }
                        
                    }
                    bool nova = true;
                    for(int i = 0; i < totalPalavrasSemRepeticao; i++)
                    {
                        if(todasPalavrasSemRepeticao[i] == ptr[j])
                        {
                            nova = false;
                            break;
                        }
                    }
                    if(nova)
                    {
                        todasPalavrasSemRepeticao[totalPalavrasSemRepeticao] = ptr[j];
                        totalPalavrasSemRepeticao++;
                    }
                }
            }
        }
        qntPalavrasArquivo[k] = qntEsseArquivo;
    }

    Hash_LE hash(totalPalavrasSemRepeticao); //Hash com a quantidade total de palavras nos arquivos

    //Le os arquivos novamente adicionando no vetor indices e depois inserindo no hash
    for(int k = 0; k < qntArquivos; k++)
    {
        indice[k].DecidirTam(qntPalavrasArquivo[k]);
        int tam = 0;
        arquivos[k].clear();
        arquivos[k].seekg(0, ios::beg);

        while (!arquivos[k].eof())
        {
            //Para ignorar a quebra de linha

            arquivos[k] >> palavra;
            string array[1000] = {};
            string *ptr = QuebraDePalavras(array, palavra); //Um vetor com a palavra ou palavras tratadas
            bool inceriu = false;

            for(int j = 0; !ptr[j].empty(); j++)
            {
                if(!stopword.PalavraEhStopWord(ptr[j]) ) //Testa para ver se eh uma StopWord
                {
                    if(tam == 0) //Caso seja a primeira palavra do arquivo eh inserido no começo
                    {
                        indice[k].palavras[0].palavra = ptr[j];
                        indice[k].palavras[0].qnt++;
                        indice[k].qnt++;
                        tam++;
                    }
                    else
                    {
                        for(int i = 0; i < tam; i++) //Compara com tds as palavras ja lidas desse arquivo
                        {
                            if(indice[k].palavras[i].palavra == ptr[j]) //Caso seja igual ela ja foi inserida
                            { 
                                indice[k].palavras[i].qnt++; //Aumenta a sua frequencia
                                inceriu = true; //Ela ja foi inserida
                                break;
                            }
                        }
                        if(!inceriu) //Se a palavra ja nao foi inserida ela deve ser inserida no final
                        {
                            indice[k].palavras[tam].palavra = ptr[j];
                            indice[k].palavras[tam].qnt++;
                            indice[k].qnt++;
                            tam++;
                        }
                    }
                }
            }
        }
        //Lendo esse vetor vai adicionando no hash
        for(int i = 0; i < tam; i++)
        { 
            hash.Insere(indice[k].palavras[i].palavra,k + 1,indice[k].palavras[i].qnt);
        }
    }

    //Fecha os arquivos
    for(int i = 0; i < qntArquivos; i++)
    {
        arquivos[i].close();
    }

    //Fecha o diretorio
    closedir(dp);

    hash.SetPesos(qntArquivos);

    float W[qntArquivos];

    //Calcula do W de cada arquivo somando o peso de cada pelavra nele ao quadrado e tirando sua raiz quadrada
    for(int i = 0; i < qntArquivos; i++)
    {
        float SomaDoQuadrado = 0;
        for(int j = 0; j < indice[i].qnt; j++)
        {
            float peso = hash.PesoDaPalavraNoArquivo(i+1,indice[i].palavras[j].palavra);
            SomaDoQuadrado += pow(peso, 2);
        }
        W[i] = sqrt(SomaDoQuadrado);
    }

    float sim[qntArquivos] = {};

    ifstream consulta(arquivoConsulta);
    string palavraConsulta;

    while (!consulta.eof()) //Para casa palavra da colsulta
    {
        consulta >> palavraConsulta;
        erroAssert(hash.PossuiPalavra(palavraConsulta), "Palavra a ser consultada nao esta em nenhum arquivo");

        for(int i = 0; i < qntArquivos; i++)
        {
            float pesoP = hash.PesoDaPalavraNoArquivo(i + 1, palavraConsulta);
            if(pesoP != 0) //Caso a palavra apareça nele
            {
                sim[i] += pesoP;
            }
        }
        streambuf* sb = consulta.rdbuf();
        int c = sb->sbumpc();
        if(c == '\n' || c == '\r') break;
        streamsize size = sb->in_avail();
        if(size < 3) break;
    }

    consulta.close();
    
    for(int i = 0; i < qntArquivos; i++)
    {
        sim[i] = sim[i] / W[i];
    }

    //Ordena os pesos
    for(int i = 0; i < qntArquivos - 1; i++)
    {
        for(int j = 1; j < qntArquivos - i; j++)
        {
            if(sim[j] < sim[j - 1])
            {
                float aux = sim[j - 1];
                string aux2 = nomeArquivos[j - 1];
                sim[j - 1] = sim[j];
                nomeArquivos[j - 1] = nomeArquivos[j];
                sim[j] = aux;
                nomeArquivos[j] = aux2;
                arquivos[j].swap(arquivos[j - 1]);
            }
        }
    }

    int j;

    if(qntArquivos < 10) j = 12 - qntArquivos;
    else j = 11;

    ofstream saida(arquivoRanking);

    //Imprime os 10 maiores pesos no arquivo de saida
    for(int i = qntArquivos - 1; i > qntArquivos - j; i--)
    { 
        if(sim[i] > 0) saida << nomeArquivos[i] << " " ;
    }
    saida << endl;

    hash.~Hash_LE(); //Deleta o hash
    stopword.~HashStopWords(); //Deleta o hash de stopwords
    return 0;
}

void parse_args(int argc,char ** argv)
{
     extern char * optarg;
     int c;
     arquivoConsulta[0] = 0;
     arquivoRanking[0] = 0;
     arquivoCorpus[0] = 0;
     arquivoStopWords[0] = 0;

     while ((c = getopt(argc, argv, "i:o:c:s:h")) != EOF)
       switch(c) {

         case 'i': 
          strcpy(arquivoConsulta, optarg);
          break;

         case 'o': 
          strcpy(arquivoRanking, optarg);
          break;

         case 'c': 
          strcpy(arquivoCorpus, optarg);
          break;

         case 's': 
          strcpy(arquivoStopWords, optarg);
          break;

         case 'h':
          default:
            exit(1);
       }   
}

//Entrada: nome do diretorio
//Saida: quantidade de arquivos dentro do diretorio
int TamanhoDoCorpus(const char * corpus){

    DIR *dp;
    dp = opendir(corpus);
    erroAssert(dp != NULL, "Erro ao abrir o diretorio");

    dirent* ep;
    int tamanho = 0;

    while ((ep = readdir(dp)))
    { 
        tamanho++;
    }

    closedir(dp);

    return tamanho - 2;
}

void PalavrasPorArquivo::DecidirTam(int qnt){
    palavras = new Recorencia[qnt];
}