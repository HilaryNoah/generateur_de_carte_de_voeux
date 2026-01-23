#include "card.h"
#include "imgui.h"

Card::Card(float width, float height) 
    : m_width(width), m_height(height) {
    m_backgroundColor = {255, 255, 255, 255}; // Blanc par défaut
}

Card::~Card() {}

void Card::addElement(std::unique_ptr<Element> element) {
    m_elements.push_back(std::move(element));
    m_selectedIndex = m_elements.size() - 1;
}

void Card::draw(SDL_Renderer* renderer) {
    // 1. Dessiner le fond de la carte
    SDL_FRect cardRect = { 50, 50, m_width, m_height }; // Position fixe pour l'instant
    SDL_SetRenderDrawColor(renderer, m_backgroundColor.r, m_backgroundColor.g, m_backgroundColor.b, 255);
    SDL_RenderFillRect(renderer, &cardRect);

    // 2. Dessiner chaque élément par-dessus
    for (auto& el : m_elements) {
        el->draw(renderer);
    }
}

void Card::handleClicks(float x, float y) {
    m_selectedIndex = -1; // On réinitialise
    for (int i = (int)m_elements.size() - 1; i >= 0; i--) {
        if (m_elements[i]->isClicked(x, y)) {
            m_selectedIndex = i;
            break; // On a trouvé l'élément le plus haut, on arrête
        }
    }
}

void Card::showEditor() {
    ImGui::Begin("Propriétés de la Carte");
    
    ImGui::SliderFloat("Largeur", &m_width, 100, 1000);
    ImGui::SliderFloat("Hauteur", &m_height, 100, 1000);
    
    float color[3] = { m_backgroundColor.r/255.0f, m_backgroundColor.g/255.0f, m_backgroundColor.b/255.0f };
    if (ImGui::ColorEdit3("Fond", color)) {
        m_backgroundColor.r = (Uint8)(color[0] * 255);
        m_backgroundColor.g = (Uint8)(color[1] * 255);
        m_backgroundColor.b = (Uint8)(color[2] * 255);
    }

    ImGui::Separator();
    ImGui::Text("Éléments sur la carte : %zu", m_elements.size());

    // Liste des éléments pour sélection
    for (int i = 0; i < (int)m_elements.size(); i++) {
        char label[64];
        sprintf(label, "Élément %d", i);
        if (ImGui::Selectable(label, m_selectedIndex == i)) {
            m_selectedIndex = i;
        }
    }

    ImGui::End();

    // Afficher l'inspecteur spécifique de l'élément sélectionné
    if (m_selectedIndex >= 0 && m_selectedIndex < (int)m_elements.size()) {
        ImGui::Begin("Inspecteur d'Élément");
        m_elements[m_selectedIndex]->showInspector();
        
        if (ImGui::Button("Supprimer cet élément")) {
            m_elements.erase(m_elements.begin() + m_selectedIndex);
            m_selectedIndex = -1;
        }
        ImGui::End();
    }
}