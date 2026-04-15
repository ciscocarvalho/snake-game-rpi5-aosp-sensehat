#include "JoystickHAL.h"
#include "I2CBus.h"

#include <iostream>
#include <unistd.h>

JoystickHAL::JoystickHAL() : i2c_fd(-1) {}

JoystickHAL::~JoystickHAL() {
    if (i2c_fd >= 0)
        close(i2c_fd);
}

bool JoystickHAL::abrirI2C() {
    if (i2c_fd >= 0)
        return true;

    i2c_fd = 0;
    return true;
}

bool JoystickHAL::inicializar() {
    return abrirI2C();
}

bool JoystickHAL::lerByte(uint8_t endereco, uint8_t registrador, uint8_t* valor) {
    uint8_t out;

    if (!I2CBus::getInstance().readByte(endereco, registrador, out))
        return false;

    *valor = out;
    return true;
}

EstadoJoystick JoystickHAL::lerJoystick() {
    uint8_t valor = 0;

    if (!lerByte(ENDERECO_I2C, REGISTRADOR_JOYSTICK, &valor)) {
        std::cerr << "Falha ao ler joystick\n";
        return {false, false, false, false, false};
    }

    EstadoJoystick estado;

    // Ajuste de orientação (UP/DOWN invertidos)
    estado.cima       = valor & 0x01;
    estado.baixo      = valor & 0x04;
    estado.direita    = valor & 0x10;
    estado.esquerda   = valor & 0x02;
    estado.pressionado = valor & 0x08;

    return estado;
}
