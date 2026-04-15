#pragma once
#include <stdint.h>

#define ENDERECO_I2C 0x46
#define REGISTRADOR_JOYSTICK 0xF2

struct EstadoJoystick {
    bool cima;
    bool baixo;
    bool esquerda;
    bool direita;
    bool pressionado;
};

class JoystickHAL {
public:
    JoystickHAL();
    ~JoystickHAL();

    bool inicializar();
    EstadoJoystick lerJoystick();

private:
    int i2c_fd;

    bool abrirI2C();
    bool lerByte(uint8_t endereco, uint8_t registrador, uint8_t* valor);
};
