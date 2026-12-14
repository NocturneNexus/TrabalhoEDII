/*

lzw.h - compressao e descompressao pelo metodo LZW

*/

#ifndef LZW_H
#define LZW_H

#include <string>

// < Comprime a string recebida e devolve o resultado em bytes >

std::string lzwComprime(const std::string& str);

// < Descomprime uma string gerada por lzwComprime >

std::string lzwDescomprime(const std::string& str);

#endif
