#ifndef ENGINE_H
#define ENGINE_H

#include <SDL3/SDL.h>
#include "imgui.h"
#include "card.h"
#include "textelement.h"

class Engine {
private:
    // --- Variables pour le Drag & Drop ---
    bool m_isDragging = false;        // Est-ce qu'un bouton est maintenu ?
    Element* m_draggedElement = nullptr; // Sur quel élément on a cliqué ?
    float m_offsetX = 0.0f;           // Décalage horizontal entre souris et coin de l'objet
    float m_offsetY = 0.0f;           // Décalage vertical
public:
    Engine();
    ~Engine();

    bool init(const char* title, int width, int height);
    void run();
    void cleanup();

private:
    void handleEvents();
    void update();
    void renderUI();
    void render();

    // pour les fond d ecran
    struct BackgroundOption {
        std::string name;
        std::string path;
    };

    std::vector<BackgroundOption> bgGallery = {
        {"love", "../assets/textures/love1.JPG"},
        {"paque", "../assets/textures/paque1.JPG"},
        {"Noël1", "../assets/textures/noel1.JPG"},
        {"Noël2", "../assets/textures/noel2.JPG"},
        {"Noël3", "../assets/textures/noel3.JPG"},
        {"fetes1", "../assets/textures/fetes1.JPG"},
        {"fetes2", "../assets/textures/fetes2.JPG"},
        {"fetes3", "../assets/textures/fetes3.JPG"},
        {"Neutre1", "../assets/textures/neutre1.JPG"},
        {"Neutre2", "../assets/textures/neutre2.JPG"},
        {"Neutre3", "../assets/textures/neutre3.JPG"},
        {"Neutre4", "../assets/textures/neutre4.JPG"}
    };

    //pour la gestion des polices
    // Dans engine.cpp (ou un endroit accessible)
    std::vector<std::string> availableFonts = {
        "BILLD___.TTF",
        "Cheva Display Demo.otf",
        "Fredoka-VariableFont_wdth,wght.ttf",
        "Italiana-Regular.ttf",
        "Italianno-Regular.ttf",
        "LaBelleAurore-Regular.ttf",
        "LobsterTwo-BoldItalic.ttf",
        "Midnight Angel.ttf",
        "MonsieurLaDoulaise-Regular.ttf",
        "NotoSerif-Italic-VariableFont_wdth,wght.ttf",
        "Orbitron-Bold.ttf",
        "PlaywriteITTrad-VariableFont_wght.ttf"
    };

    SDL_Window* m_window = nullptr;
    SDL_Renderer* m_renderer = nullptr;
    bool m_isRunning = false;
    Card m_currentCard;

    // Variables pour la carte de vœux (exemple temporaire)
    ImVec4 m_clearColor = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
};

#endif