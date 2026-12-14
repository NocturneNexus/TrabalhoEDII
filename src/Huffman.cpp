/*

huffman.cpp - compressao de Huffman.

Formato do resultado:

  [8 bytes] tamanho original
  [2 bytes] quantidade de simbolos distintos
  [para cada simbolo: 1 byte do simbolo e 4 bytes da frequencia]
  [bits dos codigos de Huffman, completados com zeros no ultimo byte]

Na descompressao a arvore e reconstruida a partir das frequencias. Como
a mesma funcao e o mesmo desempate sao usados, a arvore obtida e igual.

*/

#include "huffman.h"
#include "util.h"
#include <queue>
#include <vector>
using namespace std;

/*

Cada no da arvore guarda o simbolo (somente nas folhas), a frequencia e
a ordem de criacao, que serve de desempate para a arvore ser sempre a mesma.

*/

struct No {

    // < Valor de 0 a 255 nas folhas e -1 nos nos internos >

    int simbolo;

    // < Quantidade de vezes que o simbolo (ou seus filhos) aparece >

    uint64_t freq;

    // < Ordem de criacao do no, usada como desempate >

    int ordem;

    // < Filhos da esquerda e da direita >

    No *esq, *dir;
};

// < Comparador da fila de prioridade, que devolve sempre o MENOR no >

struct MaiorFreq {
    bool operator()(const No* a, const No* b) const {
        if (a->freq != b->freq) return a->freq > b->freq;
        return a->ordem > b->ordem;
    }
};

// < Constroi a arvore de Huffman a partir do vetor de frequencias >

static No* construirArvore(const uint64_t freq[256]) {
    priority_queue<No*, vector<No*>, MaiorFreq> fila;
    int ordem = 0;

    // < Cria uma folha para cada simbolo que aparece no texto >

    for (int i = 0; i < 256; i++)
        if (freq[i] > 0) fila.push(new No{i, freq[i], ordem++, nullptr, nullptr});
    if (fila.empty()) return nullptr;

    // < Junta os dois menores nos ate sobrar apenas a raiz >

    while (fila.size() > 1) {
        No* a = fila.top(); fila.pop();
        No* b = fila.top(); fila.pop();
        fila.push(new No{-1, a->freq + b->freq, ordem++, a, b});
    }
    return fila.top();
}

// < Libera toda a memoria ocupada pela arvore >

static void liberar(No* n) {
    if (!n) return;
    liberar(n->esq);
    liberar(n->dir);
    delete n;
}

/*

Gera o codigo de cada simbolo percorrendo a arvore, sendo esquerda igual
a 0 e direita igual a 1.

*/

static void gerarCodigos(No* n, const string& atual, string codigos[256]) {

    // < Ao chegar em uma folha, guarda o codigo do simbolo >

    if (!n->esq && !n->dir) {

        // < Texto com um unico simbolo distinto recebe o codigo "0" >

        codigos[n->simbolo] = atual.empty() ? "0" : atual;
        return;
    }
    gerarCodigos(n->esq, atual + '0', codigos);
    gerarCodigos(n->dir, atual + '1', codigos);
}

// < Comprime a string usando o metodo de Huffman >

string huffmanComprime(const string& str) {

    // < Conta a frequencia de cada byte do texto >

    uint64_t freq[256] = {0};
    for (unsigned char c : str) freq[c]++;

    // < Escreve o cabecalho: tamanho original e tabela de frequencias >

    string out;
    escreveInt(out, str.size(), 8);
    int distintos = 0;
    for (int i = 0; i < 256; i++) if (freq[i]) distintos++;
    escreveInt(out, distintos, 2);
    for (int i = 0; i < 256; i++)
        if (freq[i]) {
            out.push_back((char)i);
            escreveInt(out, freq[i], 4);
        }
    if (str.empty()) return out;

    // < Monta a arvore e gera o codigo de cada simbolo >

    No* raiz = construirArvore(freq);
    string codigos[256];
    gerarCodigos(raiz, "", codigos);

    // < Escreve os bits dos codigos, agrupando de 8 em 8 em cada byte >

    unsigned char buffer = 0;
    int nBits = 0;
    for (unsigned char c : str) {
        for (char bit : codigos[c]) {
            buffer = (buffer << 1) | (bit == '1');
            if (++nBits == 8) {
                out.push_back((char)buffer);
                buffer = 0;
                nBits = 0;
            }
        }
    }

    // < Completa o ultimo byte com zeros, se for necessario >

    if (nBits > 0) out.push_back((char)(buffer << (8 - nBits)));

    liberar(raiz);
    return out;
}

// < Descomprime uma string gerada por huffmanComprime >

string huffmanDescomprime(const string& str) {
    if (str.size() < 10) return "";

    // < Le o cabecalho: tamanho original e tabela de frequencias >

    size_t pos = 0;
    uint64_t tamanho = leInt(str, pos, 8);
    int distintos = (int)leInt(str, pos, 2);

    uint64_t freq[256] = {0};
    for (int i = 0; i < distintos; i++) {
        unsigned char simbolo = str[pos++];
        freq[simbolo] = leInt(str, pos, 4);
    }
    if (tamanho == 0) return "";

    // < Reconstroi a mesma arvore usada na compressao >

    No* raiz = construirArvore(freq);
    string out;
    out.reserve(tamanho);

    // < Caso especial: o texto tem um unico simbolo distinto >

    if (!raiz->esq) {
        out.assign(tamanho, (char)raiz->simbolo);
        liberar(raiz);
        return out;
    }

    /*

    Percorre a arvore bit a bit e, ao chegar em uma folha, emite o
    simbolo e volta para a raiz. Para quando todos os simbolos do texto
    original forem recuperados, ignorando os zeros de preenchimento.

    */

    No* atual = raiz;
    for (; pos < str.size() && out.size() < tamanho; pos++) {
        unsigned char byte = str[pos];
        for (int i = 7; i >= 0 && out.size() < tamanho; i--) {
            atual = ((byte >> i) & 1) ? atual->dir : atual->esq;
            if (!atual->esq) {
                out.push_back((char)atual->simbolo);
                atual = raiz;
            }
        }
    }
    liberar(raiz);
    return out;
}
