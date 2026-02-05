#include <string.h>
#include <iostream>
#include <string>
#include <math.h>

using namespace std;

//Entrada: vetor vazio que será devolvido como ponteiro e a string com as palavras a serem divididas
//Saida: vetor com todas as palavras com uma palavra em cada posição
string* QuebraDePalavras(string array[], string a)
{
    char aux[50];
    int qnt = 0;
    bool jaInceriu = false;
    int tamanho = 0;
    for(long unsigned int i = 0; i < a.length(); i++)
    {
        if(((int)a.at(i) >= 65 && (int)a.at(i) <= 90) || ((int)a.at(i) >= 97 && (int)a.at(i) <= 122))
        {
            jaInceriu = false;
            aux[tamanho] = tolower(a.at(i));
            tamanho++;
        }
        else
        {
            if(!jaInceriu)
            {
                array[qnt].assign(aux,tamanho);
                qnt++; 
                jaInceriu = true;
                tamanho = 0;
            }
        }
    }
    string aux2;
    aux2.assign(aux,tamanho);
    if(array[qnt] != aux2) array[qnt++] = aux2;
    return array;
}