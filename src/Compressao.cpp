/*

compressao.cpp - funcoes publicas de compressao e descompressao, tanto
de strings quanto dos arquivos do trabalho

*/

#include "compressao.h"
#include "huffman.h"
#include "lzw.h"
#include <fstream>
#include <iostream>
#include <iterator>
using namespace std;

// < Diretorio dos arquivos de dados, alterado por setDiretorio >

static string DIRETORIO = "./";

// < Guarda o diretorio e garante que ele termine com barra >

void setDiretorio(const string& dir) {
    DIRETORIO = dir;
    if (!DIRETORIO.empty() && DIRETORIO.back() != '/') DIRETORIO += '/';
}

// < Junta o diretorio ao nome do arquivo >

string caminho(const string& nome) { return DIRETORIO + nome; }

// < Le o arquivo inteiro em modo binario e devolve false se nao conseguir abrir >

static bool lerArquivo(const string& nome, string& conteudo) {
    ifstream f(nome, ios::binary);
    if (!f) return false;
    conteudo.assign(istreambuf_iterator<char>(f), istreambuf_iterator<char>());
    return true;
}

// < Grava a string em um arquivo em modo binario >

static bool escreverArquivo(const string& nome, const string& conteudo) {
    ofstream f(nome, ios::binary);
    if (!f) return false;
    f.write(conteudo.data(), conteudo.size());
    return true;
}

// < Compressao e descompressao de strings >

string comprime(string str, int metodo) {
    return (metodo == 0) ? huffmanComprime(str) : lzwComprime(str);
}

string descomprime(string str, int metodo) {
    return (metodo == 0) ? huffmanDescomprime(str) : lzwDescomprime(str);
}

// < Compressao e descompressao de arquivos >

bool prepararArquivos() {
    string conteudo;

    // < Se medquad.txt ja existe, nao ha nada a fazer >

    if (lerArquivo(caminho("medquad.txt"), conteudo)) return true;

    // < Senao, tenta gera-lo a partir de medquad.csv >

    if (!lerArquivo(caminho("medquad.csv"), conteudo)) {
        cerr << "Erro: nem medquad.txt nem medquad.csv foram encontrados em "
             << DIRETORIO << endl;
        return false;
    }
    cout << "medquad.txt nao encontrado: gerando a partir de medquad.csv..." << endl;
    return escreverArquivo(caminho("medquad.txt"), conteudo);
}

void comprime(int metodo) {
    string texto;
    if (!lerArquivo(caminho("medquad.txt"), texto) &&
        !lerArquivo(caminho("medquad.csv"), texto)) {
        cerr << "Erro: medquad.txt/csv nao encontrado." << endl;
        return;
    }
    string resultado = comprime(texto, metodo);
    escreverArquivo(caminho("medquadComp.bin"), resultado);
    cout << "Comprimido: " << texto.size() << " -> " << resultado.size()
         << " bytes (medquadComp.bin)" << endl;
}

void descomprime(int metodo) {
    string dados;
    if (!lerArquivo(caminho("medquadComp.bin"), dados)) {
        cerr << "Erro: medquadComp.bin nao encontrado. Comprima primeiro." << endl;
        return;
    }
    string resultado = descomprime(dados, metodo);
    escreverArquivo(caminho("medquadDesc.txt"), resultado);
    cout << "Descomprimido: " << dados.size() << " -> " << resultado.size()
         << " bytes (medquadDesc.txt)" << endl;
}
