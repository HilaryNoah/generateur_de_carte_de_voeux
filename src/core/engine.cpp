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

    //pour la gestion des polices
    TextElement::s_availableFonts = {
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

    m_isRunning = true;
    return true;
}

void Engine::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL3_ProcessEvent(&event);
        
        ImGuiIO& io = ImGui::GetIO();
        if (io.WantCaptureMouse) continue; 

        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            if (event.button.button == SDL_BUTTON_LEFT) {
                // 1. On cherche si on a cliqué sur un objet
                m_draggedElement = m_currentCard.getElementAt(event.button.x, event.button.y);
                
                if (m_draggedElement) {
                    m_isDragging = true;
                    // 2. On mémorise la distance entre le clic et le coin de l'objet
                    // Cela évite que l'objet "saute" brusquement sous le curseur
                    m_offsetX = event.button.x - m_draggedElement->getX();
                    m_offsetY = event.button.y - m_draggedElement->getY();
                }
            }
        }
        else if (event.type == SDL_EVENT_MOUSE_MOTION) {
            // 3. Si on est en train de glisser, on met à jour la position
            if (m_isDragging && m_draggedElement) {
                m_draggedElement->setPosition(event.motion.x - m_offsetX, 
                                             event.motion.y - m_offsetY);
            }
        }
        else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
            // 4. On relâche l'objet
            m_isDragging = false;
            m_draggedElement = nullptr;
        }
        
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

    renderUI();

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

void Engine::renderUI() {
    
    ImGui::Begin("Configurateur de Carte");
    ImGui::Text("Bienvenue dans le générateur de cartes !");
    ImGui::ColorEdit3("Fond de carte", (float*)&m_clearColor);
    if (ImGui::Button("Ajouter un vœu")) {
        // On ajoute un nouveau texte au centre de l'écran
        m_currentCard.addText("Bonne Année !", 400, 300, m_renderer);
    }
    if (ImGui::Button("Quitter")) m_isRunning = false;

    ImGui::End();
    m_currentCard.showEditor();
    // 1. Barre latérale ou Fenêtre d'ajout (Simple)
    ImGui::Begin("Outils");
    if (ImGui::Button("Ajouter Texte")) {
        m_currentCard.addText("Nouveau Vœu", 100, 100, m_renderer);
    }
    if (ImGui::Button("Ajouter Décoration")) {
        // Assure-toi d'avoir une image à ce chemin
        m_currentCard.addImage("../assets/textures/img1.JPG", 200, 200, m_renderer);
    }

    ImGui::Separator();
    if (ImGui::Button("Exporter en Image (.png)", ImVec2(-1, 40))) {
        m_currentCard.exportToPNG("ma_carte_export.png", m_renderer);
    }
    
    ImGui::End();

    // pour le choix des fond d ecrans
    ImGui::Begin("Galerie des Fonds");

    if (ImGui::BeginTable("BackgroundTable", 2)) { // 2 colonnes
        for (const auto& bg : bgGallery) {
            ImGui::TableNextColumn();

            // On vérifie si ce fond est celui actuellement utilisé
            bool isSelected = (m_currentCard.getBackgroundPath() == bg.path);

            // Le Selectable : il renvoie 'true' si on clique dessus
            // On lui donne une taille fixe pour faire comme des "tuiles"
            if (ImGui::Selectable(bg.name.c_str(), isSelected, 0, ImVec2(0, 60))) {
                m_currentCard.setBackground(bg.path, m_renderer);
            }

            // Petit effet visuel : si c'est sélectionné, on peut ajouter un texte
            if (isSelected) {
                ImGui::SameLine();
                ImGui::TextDisabled("(Actif)");
            }
        }
        ImGui::EndTable();
    }

    ImGui::Separator();
    if (ImGui::Button("Retirer le fond", ImVec2(-1, 0))) {
        m_currentCard.removeBackground();
    }

    ImGui::End();

    // 2. L'Inspecteur Intelligent
    if (m_currentCard.hasSelection()) {
        ImGui::Begin("Inspecteur d'élément");

        // --- Section Organisation ---
        if (ImGui::TreeNode("Ordre & Calques")) {
            if (ImGui::Button("Premier Plan")) m_currentCard.moveSelectedToFront();
            ImGui::SameLine();
            if (ImGui::Button("Arrière-plan")) m_currentCard.moveSelectedToBack();
            ImGui::TreePop();
        }

        ImGui::Separator();

        // --- Section Propriétés (Contenu, Couleur, etc.) ---
        m_currentCard.getSelectedElement()->showInspector();

        ImGui::Separator();

        // --- Section Danger zone ---
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.7f, 0.1f, 0.1f, 1.0f)); // Bouton rouge
        if (ImGui::Button("Supprimer l'élément", ImVec2(-1, 0))) {
            m_currentCard.deleteSelectedElement();
        }
        ImGui::PopStyleColor();

        ImGui::End();
    }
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