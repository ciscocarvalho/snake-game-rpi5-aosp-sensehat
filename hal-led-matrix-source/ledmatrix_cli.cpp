#include "LedMatrixHAL.h"

#include <cstdlib>
#include <iostream>
#include <string>

static void mostrarUso(const char* nomePrograma) {
    std::cout << "Uso: " << nomePrograma << " <comando>\n"
              << "Comandos:\n"
              << "  limpar\n"
              << "  vermelho\n"
              << "  verde\n"
              << "  azul\n"
              << "  branco\n"
              << "  diagonal\n"
              << "  xadrez\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        mostrarUso(argv[0]);
        return 1;
    }

    MatrizLedHAL matriz;
    if (!matriz.inicializar()) {
        std::cerr << "Erro: nao foi possivel inicializar a HAL da matriz.\n";
        return 1;
    }

    std::string comando = argv[1];

    if (comando == "limpar") {
        matriz.limparMatriz();
        matriz.enviarMatriz();
        return 0;
    }

    if (comando == "vermelho") {
        matriz.preencherCor(255, 0, 0);
        matriz.enviarMatriz();
        return 0;
    }

    if (comando == "verde") {
        matriz.preencherCor(0, 255, 0);
        matriz.enviarMatriz();
        return 0;
    }

    if (comando == "azul") {
        matriz.preencherCor(0, 0, 255);
        matriz.enviarMatriz();
        return 0;
    }

    if (comando == "branco") {
        matriz.preencherCor(255, 255, 255);
        matriz.enviarMatriz();
        return 0;
    }

    if (comando == "diagonal") {
        matriz.limparMatriz();
        for (int i = 0; i < 8; ++i) {
            matriz.definirPixel(i, i, 255, 255, 255);
        }
        matriz.enviarMatriz();
        return 0;
    }

    if (comando == "xadrez") {
        matriz.limparMatriz();
        for (int linha = 0; linha < 8; ++linha) {
            for (int coluna = 0; coluna < 8; ++coluna) {
                if ((linha + coluna) % 2 == 0) {
                    matriz.definirPixel(coluna, linha, 255, 255, 0);
                } else {
                    matriz.definirPixel(coluna, linha, 0, 0, 120);
                }
            }
        }
        matriz.enviarMatriz();
        return 0;
    }

    std::cerr << "Comando invalido: " << comando << "\n";
    mostrarUso(argv[0]);
    return 1;
}
