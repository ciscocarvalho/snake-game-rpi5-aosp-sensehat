#include "LedMatrixHAL.h"
#include "I2CBus.h"

#include <android-base/logging.h>
#include <cstring>

MatrizLedHAL::MatrizLedHAL() {
    zerarBuffer();
}

bool MatrizLedHAL::inicializar() {
    zerarBuffer();
    return enviarMatriz();
}

void MatrizLedHAL::zerarBuffer() {
    std::memset(matrizBruta, 0, sizeof(matrizBruta));
}

uint8_t MatrizLedHAL::reduzirCanal(uint8_t valor8bits) const {
    return valor8bits >> 2;
}

int MatrizLedHAL::calcularBaseLinha(int linha) const {
    return linha * BYTES_POR_LINHA;
}

void MatrizLedHAL::definirPixel(int coluna, int linha,
                                uint8_t vermelho,
                                uint8_t verde,
                                uint8_t azul) {
    if (coluna < 0 || coluna >= LARGURA || linha < 0 || linha >= ALTURA) {
        return;
    }

    const int baseLinha = calcularBaseLinha(linha);

    matrizBruta[baseLinha + coluna] = reduzirCanal(vermelho);
    matrizBruta[baseLinha + 8 + coluna] = reduzirCanal(verde);
    matrizBruta[baseLinha + 16 + coluna] = reduzirCanal(azul);
}

void MatrizLedHAL::preencherCor(uint8_t vermelho,
                                uint8_t verde,
                                uint8_t azul) {
    for (int linha = 0; linha < ALTURA; ++linha) {
        for (int coluna = 0; coluna < LARGURA; ++coluna) {
            definirPixel(coluna, linha, vermelho, verde, azul);
        }
    }
}

void MatrizLedHAL::limparMatriz() {
    zerarBuffer();
}

bool MatrizLedHAL::enviarMatriz() {
    uint8_t pacote[1 + TAMANHO_BUFFER];
    pacote[0] = REGISTRADOR_INICIAL;
    std::memcpy(pacote + 1, matrizBruta, TAMANHO_BUFFER);

    const bool sucesso =
        I2CBus::getInstance().writeBytes(ENDERECO_I2C, pacote, sizeof(pacote));

    if (!sucesso) {
        LOG(ERROR) << "MatrizLedHAL: falha ao enviar dados para a matriz";
    }

    return sucesso;
}
