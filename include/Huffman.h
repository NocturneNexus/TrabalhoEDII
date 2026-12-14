/*

huffman.h - compressao e descompressao pelo metodo de Huffman

*/

#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <string>

// < Comprime a string recebida e devolve o resultado em bytes >

std::string huffmanComprime(const std::string& str);

// < Descomprime uma string gerada por huffmanComprime >

std::string huffmanDescomprime(const std::string& str);

#endif
