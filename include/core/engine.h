#ifndef ENGINE_H
#define ENGINE_H

#include <SDL3/SDL.h>
#include "imgui.h"
#include "card.h"
#include "textelement.h"

class Engine {
public:
    Engine();
    ~Engine();

    bool init(const char* title, int width, int height);
    void run();
    void cleanup();

private:
    void handleEvents();
    void update();
    void render();

    SDL_Window* m_window = nullptr;
    SDL_Renderer* m_renderer = nullptr;
    bool m_isRunning = false;
    Card m_currentCard;

    // Variables pour la carte de vœux (exemple temporaire)
    ImVec4 m_clearColor = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
};

#endif