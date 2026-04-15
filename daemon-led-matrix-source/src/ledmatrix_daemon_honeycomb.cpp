ledmatrix_daemon_honeycomb.cpp:

(início)
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <android-base/logging.h>
#include <aidl/com/honeycomb/ledmatrix_honeycomb/BnLedMatrix.h>
#include "LedMatrixHAL.h"

using aidl::com::honeycomb::ledmatrix_honeycomb::BnLedMatrix;
using ndk::ScopedAStatus;

class LedMatrixService : public BnLedMatrix {
private:
    MatrizLedHAL* matrix;

public:
    LedMatrixService() {
        matrix = new MatrizLedHAL();
        if (matrix->inicializar()) {
            LOG(INFO) << "HAL da matriz de LEDs inicializada com sucesso.";
        } else {
            LOG(ERROR) << "Falha ao inicializar HAL da matriz.";
        }
    }

    ~LedMatrixService() {
        delete matrix;
    }

    ScopedAStatus setPixel(int32_t x, int32_t y,
                           int32_t r, int32_t g, int32_t b) override {
        if (matrix) {
            matrix->definirPixel(x, y, r, g, b);
            matrix->enviarMatriz();
        }
        return ScopedAStatus::ok();
    }

    ScopedAStatus clear() override {
        if (matrix) {
            matrix->limparMatriz();
            matrix->enviarMatriz();
        }
        return ScopedAStatus::ok();
    }
};

int main() {
    android::base::InitLogging(nullptr,
        android::base::LogdLogger(android::base::SYSTEM));

    LOG(INFO) << "Iniciando daemon da matriz de LEDs...";

    ABinderProcess_setThreadPoolMaxThreadCount(1);
    ABinderProcess_startThreadPool();

    std::shared_ptr<LedMatrixService> service =
        ndk::SharedRefBase::make<LedMatrixService>();

    binder_status_t status =
        AServiceManager_addService(service->asBinder().get(),
                                   "ledmatrix_honeycomb");

    if (status != STATUS_OK) {
        LOG(ERROR) << "Falha ao registrar serviço da matriz!";
        return -1;
    }

    LOG(INFO) << "Serviço registrado como 'ledmatrix_honeycomb'";

    ABinderProcess_joinThreadPool();
    return 0;
}
(fim)
