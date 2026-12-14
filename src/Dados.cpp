/*

dados.cpp - leitura do medquad.csv e sorteio de registros

*/

#include "dados.h"
#include <fstream>
#include <iterator>
#include <numeric>
#include <random>
using namespace std;

// < Le o CSV e separa os registros >

vector<string> lerRegistros(const string& arquivoCsv) {
    vector<string> registros;
    ifstream f(arquivoCsv, ios::binary);
    if (!f) return registros;
    string conteudo((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());

    /*

    Um registro termina em um '\n' que esteja FORA de aspas, pois as
    respostas podem conter quebras de linha dentro de campos entre aspas.

    */

    string atual;
    bool emAspas = false;
    for (char c : conteudo) {
        if (c == '"') emAspas = !emAspas;
        if (c == '\n' && !emAspas) {
            if (!atual.empty() && atual.back() == '\r') atual.pop_back();
            if (!atual.empty()) registros.push_back(atual);
            atual.clear();
        } else {
            atual += c;
        }
    }
    if (!atual.empty()) registros.push_back(atual);

    // < Remove o cabecalho, que e a primeira linha do arquivo >

    if (!registros.empty()) registros.erase(registros.begin());
    return registros;
}

// < Sorteia N registros distintos e os concatena em uma unica string >

string registrosAleatorios(const vector<string>& registros, int N) {
    int total = (int)registros.size();
    if (N > total) N = total;

    // < Vetor com os indices 0, 1, 2, ... de todos os registros >

    vector<int> indices(total);
    iota(indices.begin(), indices.end(), 0);

    static mt19937 gerador(random_device{}());

    /*

    Embaralha apenas as N primeiras posicoes (Fisher-Yates parcial), o que
    sorteia N registros sem repeticao sem precisar embaralhar tudo.

    */

    for (int i = 0; i < N; i++) {
        uniform_int_distribution<int> dist(i, total - 1);
        swap(indices[i], indices[dist(gerador)]);
    }

    // < Concatena os registros sorteados, um por linha >

    string resultado;
    for (int i = 0; i < N; i++) {
        resultado += registros[indices[i]];
        resultado += '\n';
    }
    return resultado;
}
