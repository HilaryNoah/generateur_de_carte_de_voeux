#include "core/engine.h"

int main(int argc, char* argv[]) {
    Engine app;

    if (!app.init("Générateur de Cartes de Vœux v1.0", 1280, 720)) {
        return -1;
    }

    app.run();

    return 0;
}