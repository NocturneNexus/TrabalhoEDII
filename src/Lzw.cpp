/*

lzw.cpp - compressao LZW.

Cada codigo de saida ocupa 16 bits (2 bytes). O dicionario comeca com os
256 bytes possiveis e cresce ate 65536 entradas. Quando enche, ele e
reiniciado, e compressor e descompressor reiniciam no mesmo momento.

*/

#include "lzw.h"
#include "util.h"
#include <unordered_map>
#include <vector>
using namespace std;

// < Maximo de entradas do dicionario, dado por codigos de 16 bits >

static const int TAM_MAX = 65536;

// < Comprime a string usando o metodo LZW >

string lzwComprime(const string& str) {
    string out;
    if (str.empty()) return out;

    /*

    A chave do dicionario junta o codigo do prefixo e o proximo caractere
    em um unico inteiro, o que evita criar strings novas a cada passo e
    deixa a compressao bem mais rapida.

    */

    unordered_map<uint32_t, int> dic;

    // < Proximo codigo livre do dicionario >

    int proximo = 256;

    // < Codigo da sequencia atual, que comeca com o primeiro byte >

    int w = (unsigned char)str[0];
    for (size_t i = 1; i < str.size(); i++) {
        int c = (unsigned char)str[i];
        uint32_t chave = ((uint32_t)w << 8) | c;

        auto it = dic.find(chave);
        if (it != dic.end()) {

            // < A sequencia w+c ja existe, entao continua crescendo >

            w = it->second;
        } else {

            // < Emite o codigo de w e cadastra a nova sequencia w+c >

            escreveInt(out, w, 2);
            dic[chave] = proximo++;

            // < Se o dicionario encheu, reinicia >

            if (proximo == TAM_MAX) {
                dic.clear();
                proximo = 256;
            }
            w = c;
        }
    }

    // < Emite o codigo da ultima sequencia >

    escreveInt(out, w, 2);
    return out;
}

// < Volta o dicionario ao estado inicial, com os 256 bytes possiveis >

static void reiniciar(vector<string>& dic) {
    dic.clear();
    for (int i = 0; i < 256; i++) dic.push_back(string(1, (char)i));
}

// < Descomprime uma string gerada por lzwComprime >

string lzwDescomprime(const string& str) {
    string out;

    // < Cada codigo ocupa 2 bytes, entao a quantidade e o tamanho dividido por 2 >

    size_t qtd = str.size() / 2;
    if (qtd == 0) return out;

    vector<string> dic;
    reiniciar(dic);

    // < O primeiro codigo sempre corresponde a um unico byte >

    size_t pos = 0;
    int cod = (int)leInt(str, pos, 2);
    string anterior = dic[cod];
    out += anterior;

    for (size_t k = 1; k < qtd; k++) {
        cod = (int)leInt(str, pos, 2);
        string atual;

        /*

        Se o codigo ja esta no dicionario, basta consulta-lo. Caso contrario,
        trata-se do caso especial em que a sequencia e a anterior mais o
        primeiro caractere dela mesma.

        */

        if (cod < (int)dic.size()) atual = dic[cod];
        else atual = anterior + anterior[0];

        out += atual;

        // < Cadastra a sequencia anterior mais o primeiro caractere da atual >

        dic.push_back(anterior + atual[0]);

        // < Reinicia o dicionario no mesmo ponto em que o compressor reiniciou >

        if ((int)dic.size() == TAM_MAX) reiniciar(dic);
        anterior = atual;
    }
    return out;
}
