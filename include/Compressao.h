/*

compressao.h - funcoes obrigatorias do trabalho. O parametro metodo vale
0 para Huffman e 1 para LZW.

*/

#ifndef COMPRESSAO_H
#define COMPRESSAO_H

#include <string>

// < Define o diretorio, recebido pela linha de comando, onde ficam os arquivos >

void setDiretorio(const std::string& dir);

// < Comprime uma string usando o metodo indicado >

std::string comprime(std::string str, int metodo);

// < Descomprime uma string usando o metodo indicado >

std::string descomprime(std::string str, int metodo);

// < Comprime medquad.txt (ou medquad.csv) e salva em medquadComp.bin >

void comprime(int metodo);

// < Descomprime medquadComp.bin e salva em medquadDesc.txt >

void descomprime(int metodo);

// < Etapa 0: gera medquad.txt a partir de medquad.csv, se ele nao existir >

bool prepararArquivos();

// < Devolve o caminho completo de um arquivo dentro do diretorio >

std::string caminho(const std::string& nome);

#endif
