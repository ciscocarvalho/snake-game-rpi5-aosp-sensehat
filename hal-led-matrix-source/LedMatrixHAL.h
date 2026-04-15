#pragma once

#include <cstdint>

class MatrizLedHAL {
public:
    MatrizLedHAL();
    ~MatrizLedHAL() = default;

    bool inicializar();

    void definirPixel(int coluna, int linha,
                      uint8_t vermelho,
                      uint8_t verde,
                      uint8_t azul);

    void preencherCor(uint8_t vermelho,
                      uint8_t verde,
                      uint8_t azul);

    void limparMatriz();

    bool enviarMatriz();

private:
    static constexpr uint8_t ENDERECO_I2C = 0x46;
    static constexpr uint8_t REGISTRADOR_INICIAL = 0x00;
    static constexpr int LARGURA = 8;
    static constexpr int ALTURA = 8;
    static constexpr int BYTES_POR_LINHA = 24;
    static constexpr int TAMANHO_BUFFER = 192;

    uint8_t matrizBruta[TAMANHO_BUFFER];

    void zerarBuffer();
    uint8_t reduzirCanal(uint8_t valor8bits) const;
    int calcularBaseLinha(int linha) const;
};
