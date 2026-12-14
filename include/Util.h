/*

util.h - funcoes auxiliares para gravar e ler inteiros em bytes, usando
a ordem little-endian para nao depender da representacao da maquina

*/

#ifndef UTIL_H
#define UTIL_H

#include <string>
#include <cstdint>

// < Escreve o inteiro v no final de out usando nBytes bytes >

inline void escreveInt(std::string& out, uint64_t v, int nBytes) {
    for (int i = 0; i < nBytes; i++)
        out.push_back((char)((v >> (8 * i)) & 0xFF));
}

// < Le um inteiro de nBytes bytes a partir de pos e avanca pos >

inline uint64_t leInt(const std::string& in, size_t& pos, int nBytes) {
    uint64_t v = 0;
    for (int i = 0; i < nBytes; i++)
        v |= (uint64_t)(unsigned char)in[pos++] << (8 * i);
    return v;
}

#endif
