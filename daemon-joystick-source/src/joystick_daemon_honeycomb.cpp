#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <android-base/logging.h>
#include <aidl/com/honeycomb/joystick_honeycomb/BnJoystick.h>
#include "JoystickHAL.h"

using aidl::com::honeycomb::joystick_honeycomb::BnJoystick;
using ndk::ScopedAStatus;

class JoystickService : public BnJoystick {
private:
    JoystickHAL* joystick;

public:
    JoystickService() {
        joystick = new JoystickHAL();
        if (joystick->inicializar()) {
            LOG(INFO) << "HAL do Joystick inicializada com sucesso.";
        } else {
            LOG(ERROR) << "Falha ao inicializar a HAL do joystick.";
        }
    }

    ~JoystickService() {
        delete joystick;
    }

    ScopedAStatus getState(std::vector<int32_t>* _aidl_return) override {
        if (joystick) {
            EstadoJoystick estado = joystick->lerJoystick();

            std::vector<int32_t> resultado = {
                estado.cima ? 1 : 0,
                estado.baixo ? 1 : 0,
                estado.esquerda ? 1 : 0,
                estado.direita ? 1 : 0,
                estado.pressionado ? 1 : 0
            };

            *_aidl_return = resultado;

            LOG(INFO) << "Joystick: "
                      << "U=" << resultado[0]
                      << " D=" << resultado[1]
                      << " L=" << resultado[2]
                      << " R=" << resultado[3]
                      << " P=" << resultado[4];
        } else {
            *_aidl_return = {0, 0, 0, 0, 0};
            LOG(ERROR) << "HAL do joystick não inicializada.";
        }

        return ScopedAStatus::ok();
    }
};

int main() {
    android::base::InitLogging(nullptr, android::base::LogdLogger(android::base::SYSTEM));
    LOG(INFO) << "Iniciando o daemon do joystick...";

    ABinderProcess_setThreadPoolMaxThreadCount(1);
    ABinderProcess_startThreadPool();

    std::shared_ptr<JoystickService> service =
        ndk::SharedRefBase::make<JoystickService>();

    binder_status_t status =
        AServiceManager_addService(service->asBinder().get(), "joystick_honeycomb");

    if (status != STATUS_OK) {
        LOG(ERROR) << "Falha ao registrar serviço!";
        return -1;
    }

    LOG(INFO) << "Serviço registrado como 'joystick_honeycomb'";

    ABinderProcess_joinThreadPool();
    return 0;
}
