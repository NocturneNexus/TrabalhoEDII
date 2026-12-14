/*

main.cpp - menu e analise de desempenho.

Uso: ./programa /diretorio/com/medquad/ N

*/

#include "compressao.h"
#include "dados.h"
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;
using Relogio = chrono::steady_clock;

// < Nomes dos metodos, indexados por metodo (0 = Huffman, 1 = LZW) >

const char* NOMES[2] = {"Huffman", "LZW"};

// < Numero de execucoes da analise comparativa >

const int M = 3;

// < Taxa de compressao, dada pela reducao percentual do tamanho >

double taxa(size_t original, size_t comprimido) {
    if (original == 0) return 0;
    return 100.0 * (1.0 - (double)comprimido / original);
}

// < Segundos decorridos desde o instante ini >

double segundos(Relogio::time_point ini) {
    return chrono::duration<double>(Relogio::now() - ini).count();
}

// < Pergunta ao usuario qual metodo usar ate receber 0 ou 1 >

int pedirMetodo() {
    int m = -1;
    while (m != 0 && m != 1) {
        cout << "Metodo (0 = Huffman, 1 = LZW): ";
        cin >> m;
    }
    return m;
}

// < Opcao 1: comprime e descomprime uma string aleatoria e confere o resultado >

void testarString(const vector<string>& regs, int N) {
    int metodo = pedirMetodo();
    string original = registrosAleatorios(regs, N);

    // < Mede o tempo de compressao >

    auto t0 = Relogio::now();
    string comp = comprime(original, metodo);
    double tComp = segundos(t0);

    // < Mede o tempo de descompressao >

    t0 = Relogio::now();
    string desc = descomprime(comp, metodo);
    double tDesc = segundos(t0);

    // < Mostra os resultados e se a descompressao reproduziu o original >

    cout << fixed << setprecision(2);
    cout << NOMES[metodo] << " | original: " << original.size()
         << " B | comprimido: " << comp.size() << " B | taxa: "
         << taxa(original.size(), comp.size()) << "%\n"
         << "Tempo compressao: " << tComp << " s | descompressao: " << tDesc << " s\n"
         << "Descompressao " << (desc == original ? "CORRETA" : "INCORRETA!") << endl;
}

/*

Opcao 4: executa M vezes, cada uma com N registros novos, e grava os
resultados individuais e as medias em saida.txt.

*/

void analise(const vector<string>& regs, int N) {
    ofstream saida(caminho("saida.txt"));
    saida << fixed << setprecision(2);
    saida << "Analise com N = " << N << " registros, M = " << M << " execucoes\n"
          << "Taxa de compressao = 100 * (1 - comprimido/original)\n\n";

    // < Acumuladores para calcular as medias de cada metodo >

    double somaTaxa[2] = {0, 0}, somaTempo[2] = {0, 0};

    for (int exec = 1; exec <= M; exec++) {

        // < O mesmo texto e usado nos dois metodos para a comparacao ser justa >

        string texto = registrosAleatorios(regs, N);
        saida << "Execucao " << exec << " (original: " << texto.size() << " bytes)\n";

        for (int metodo = 0; metodo < 2; metodo++) {
            auto t0 = Relogio::now();
            string comp = comprime(texto, metodo);
            double tempo = segundos(t0);

            // < Confere se a descompressao devolve o texto original >

            bool ok = (descomprime(comp, metodo) == texto);
            double t = taxa(texto.size(), comp.size());

            somaTaxa[metodo] += t;
            somaTempo[metodo] += tempo;
            saida << "  " << NOMES[metodo] << ": comprimido = " << comp.size()
                  << " bytes, taxa = " << t << "%, tempo = " << tempo << " s"
                  << (ok ? "" : "  [ERRO NA DESCOMPRESSAO]") << "\n";
        }
        saida << "\n";
    }

    // < Escreve as medias das M execucoes >

    saida << "MEDIAS (" << M << " execucoes)\n";
    for (int metodo = 0; metodo < 2; metodo++)
        saida << "  " << NOMES[metodo] << ": taxa media = " << somaTaxa[metodo] / M
              << "%, tempo medio de compressao = " << somaTempo[metodo] / M << " s\n";

    cout << "Analise concluida. Resultados em " << caminho("saida.txt") << endl;
}

int main(int argc, char* argv[]) {

    // < Verifica os argumentos: diretorio dos dados e valor de N >

    if (argc < 3) {
        cerr << "Uso: " << argv[0] << " <diretorio> <N>\n";
        return 1;
    }
    setDiretorio(argv[1]);
    int N = atoi(argv[2]);
    if (N <= 0) {
        cerr << "N deve ser um inteiro positivo.\n";
        return 1;
    }

    // < Etapa 0: garante que os arquivos existem e carrega os registros >

    if (!prepararArquivos()) return 1;
    vector<string> regs = lerRegistros(caminho("medquad.csv"));
    if (regs.empty()) {
        cerr << "Nao foi possivel ler registros de medquad.csv\n";
        return 1;
    }
    cout << regs.size() << " registros carregados.\n";

    // < Menu principal, repetido ate o usuario escolher sair >

    int opcao = -1;
    while (opcao != 0) {
        cout << "\n                                  MENU                                  \n"
             << "1 - Testar compressao/descompressao de " << N << " registros aleatorios (string)\n"
             << "2 - Comprimir arquivo (medquad -> medquadComp.bin)\n"
             << "3 - Descomprimir arquivo (medquadComp.bin -> medquadDesc.txt)\n"
             << "4 - Analise comparativa (gera saida.txt)\n"
             << "0 - Sair\n> ";
        if (!(cin >> opcao)) break;

        if (opcao == 1) testarString(regs, N);
        else if (opcao == 2) comprime(pedirMetodo());
        else if (opcao == 3) descomprime(pedirMetodo());
        else if (opcao == 4) analise(regs, N);
    }
    return 0;
}
