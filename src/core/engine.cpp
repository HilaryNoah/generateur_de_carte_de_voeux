#include "core/engine.h"
#include "../../lib/imgui/backends/imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"
#include <iostream>

Engine::Engine() {}

Engine::~Engine() {
    cleanup();
}

bool Engine::init(const char* title, int width, int height) {
    // 1. Initialisation SDL3
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Erreur SDL_Init: " << SDL_GetError() << std::endl;
        return false;
    }

    // intialisation de SDL3_TTF
    if (!TTF_Init()) {
        std::cerr << "Erreur TTF_Init: " << SDL_GetError() << std::endl;
        return false;
    }

    // 2. Création de la fenêtre
    m_window = SDL_CreateWindow(title, width, height, SDL_WINDOW_RESIZABLE);
    if (!m_window) {
        return false;
    }

    // 3. Création du Renderer (SDL3)
    m_renderer = SDL_CreateRenderer(m_window, nullptr);
    if (!m_renderer) {
        return false;
    }

    // 4. Configuration ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Setup Style
    ImGui::StyleColorsDark();

    // Setup Backends (SDL3 + SDL_Renderer)
    ImGui_ImplSDL3_InitForSDLRenderer(m_window, m_renderer);
    ImGui_ImplSDLRenderer3_Init(m_renderer);

    m_isRunning = true;
    return true;
}

void Engine::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        // 1. Transmettre l'événement à ImGui
        ImGui_ImplSDL3_ProcessEvent(&event);

        // 2. Récupérer l'état de capture d'ImGui
        ImGuiIO& io = ImGui::GetIO();

        // 3. Ne traiter pour la carte QUE si ImGui ne veut pas de la souris
        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            if (io.WantCaptureMouse) {
                // La souris est sur une fenêtre ImGui, on ignore l'événement pour la carte
                continue; 
            }
            
            // Ici, ton code pour sélectionner un élément sur la carte
            // m_currentCard.handleClicks(event.button.x, event.button.y);
        }

        // Gestion des autres événements (clavier, quitter...)
        if (event.type == SDL_EVENT_QUIT) m_isRunning = false;
    }
}

void Engine::update() {
    // Logique de mise à jour (animations, calculs) ici
}

void Engine::render() {
    // Démarrage de la frame ImGui
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    // --- Interface Utilisateur ---
    {
        ImGui::Begin("Configurateur de Carte");
        ImGui::Text("Bienvenue dans le générateur de cartes !");
        ImGui::ColorEdit3("Fond de carte", (float*)&m_clearColor);
        if (ImGui::Button("Quitter")) m_isRunning = false;
        ImGui::End();
        m_currentCard.showEditor();
    }
    // --- Rendu ---
    ImGui::Render();
    
    // Couleur de fond
    SDL_SetRenderDrawColor(m_renderer, 
        (Uint8)(m_clearColor.x * 255), 
        (Uint8)(m_clearColor.y * 255), 
        (Uint8)(m_clearColor.z * 255), 255);
    SDL_RenderClear(m_renderer);

    m_currentCard.draw(m_renderer);
    // Dessin de ImGui
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), m_renderer);

    SDL_RenderPresent(m_renderer);
}

void Engine::run() {
    while (m_isRunning) {
        handleEvents();
        update();
        render();
    }
}

void Engine::cleanup() {
    if (m_renderer) {
        ImGui_ImplSDLRenderer3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
        
        SDL_DestroyRenderer(m_renderer);
        SDL_DestroyWindow(m_window);
        SDL_Quit();
    }
}