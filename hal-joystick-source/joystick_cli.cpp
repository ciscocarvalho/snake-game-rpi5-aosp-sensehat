#include "JoystickHAL.h"
#include <iostream>
#include <string>

void printUsage(const char* progName) {
    std::cout << "Uso: " << progName << " <comando>\n"
              << "Comandos:\n"
              << "  ler      Ler estado do joystick\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string cmd = argv[1];

    JoystickHAL joystick;

    if (!joystick.inicializar()) {
        std::cerr << "Erro: falha ao inicializar HAL do joystick.\n";
        return 1;
    }

    if (cmd == "ler") {
        EstadoJoystick estado = joystick.lerJoystick();

        std::cout << "CIMA: " << estado.cima << "\n";
        std::cout << "BAIXO: " << estado.baixo << "\n";
        std::cout << "ESQUERDA: " << estado.esquerda << "\n";
        std::cout << "DIREITA: " << estado.direita << "\n";
        std::cout << "PRESSIONADO: " << estado.pressionado << "\n";
    } else {
        std::cerr << "Comando desconhecido: " << cmd << "\n\n";
        printUsage(argv[0]);
        return 1;
    }

    return 0;
}
