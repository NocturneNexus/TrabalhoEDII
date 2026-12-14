/*

dados.h - leitura do medquad.csv e sorteio de registros (Etapa 0)

*/

#ifndef DADOS_H
#define DADOS_H

#include <string>
#include <vector>

/*

Le o CSV e devolve um registro (linha logica) por posicao do vetor.
Respeita campos entre aspas que contem quebras de linha e ignora o
cabecalho.

*/

std::vector<std::string> lerRegistros(const std::string& arquivoCsv);

/*

Sorteia N registros distintos e devolve a concatenacao deles, um por
linha.

*/

std::string registrosAleatorios(const std::vector<std::string>& registros, int N);

#endif
