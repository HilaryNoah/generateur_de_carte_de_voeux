#include "card.h"
#include "imgui.h"
#include <algorithm>
#include <SDL3_image/SDL_image.h>

Card::Card(float width, float height) 
    : m_width(width), m_height(height) {
    m_backgroundColor = {255, 255, 255, 255}; // Blanc par défaut
}

Card::~Card() {}

void Card::addElement(std::unique_ptr<Element> element) {
    m_elements.push_back(std::move(element));
    m_selectedIndex = m_elements.size() - 1;
}

std::string Card::getBackgroundPath() const {
    if (m_background) {
        return m_background->getPath();
    }
    return ""; // Retourne une chaîne vide s'il n'y a pas de fond
}

void Card::setBackground(const std::string& path, SDL_Renderer* renderer) {
    // On crée un ImageElement normal, mais on le stocke à part
    m_background = std::make_unique<ImageElement>(0, 0, path, renderer);
}

void Card::removeBackground() {
    m_background.reset(); // Supprime l'image de fond
}

void Card::draw(SDL_Renderer* renderer) {
    SDL_Rect clipRect = { 50, 50, (int)m_width, (int)m_height };
    SDL_SetRenderClipRect(renderer, &clipRect); // On active la zone de dessin limitée

    // 1. Dessiner le fond de la carte
    SDL_FRect cardRect = { 50, 50, m_width, m_height }; // Position fixe pour l'instant
    SDL_SetRenderDrawColor(renderer, m_backgroundColor.r, m_backgroundColor.g, m_backgroundColor.b, 255);
    SDL_RenderFillRect(renderer, &cardRect);

    // 2. On dessine le fond en premier (s'il existe)
    if (m_background) {
        // On force l'image à prendre exactement la taille de la carte
        SDL_FRect bgRect = { 50, 50, m_width, m_height };
        
        // On récupère la texture interne de l'ImageElement (via un getter)
        SDL_RenderTexture(renderer, m_background->getTexture(), nullptr, &bgRect);
    }

    // 3. Dessiner chaque élément par-dessus
    for (auto& el : m_elements) {
        el->draw(renderer);
    }

    // On désactive la zone de dessin limitée pour que ImGui puisse dessiner partout
    SDL_SetRenderClipRect(renderer, nullptr);
}

void Card::exportToPNG(const std::string& filename, SDL_Renderer* renderer) {
    // 1. Créer une texture "cible" (Target Texture)
    // Elle a la taille exacte de notre carte (m_width, m_height)
    SDL_Texture* target = SDL_CreateTexture(renderer, 
        SDL_PIXELFORMAT_RGBA8888, 
        SDL_TEXTUREACCESS_TARGET, 
        (int)m_width, (int)m_height);

    if (!target) return;

    // 2. Rediriger le rendu vers cette texture au lieu de la fenêtre
    SDL_SetRenderTarget(renderer, target);

    // 3. Effacer la texture (fond transparent ou blanc)
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    // 3. Appliquer une translation inverse
    // vu que la carte commence à (50, 50), on décale tout de (-50, -50)
    // pour que le coin de la carte s'aligne sur le (0,0) de la texture.
    float offsetX = -0.0f; 
    float offsetY = -0.0f;

    // 4. Appeler la fonction draw modifié!
    // Elle va dessiner le fond, les images et les textes sur notre 'target'
    this->drawForExport(renderer, offsetX, offsetY);

    // 5. Récupérer les pixels de la texture pour les mettre dans une surface
    SDL_Surface* exportSurface = SDL_RenderReadPixels(renderer, nullptr);

    if (exportSurface) {
        // 6. Enregistrer la surface en PNG
        IMG_SavePNG(exportSurface, filename.c_str());
        SDL_DestroySurface(exportSurface);
        std::cout<<"Carte exportee avec succes : %s\n"<< filename.c_str()<<std::endl;
    }

    // 7. REMISE À ZÉRO : On remet le rendu vers la fenêtre
    SDL_SetRenderTarget(renderer, nullptr);
    SDL_DestroyTexture(target);
}

void Card::drawForExport(SDL_Renderer* renderer, float offX, float offY) {
    // On dessine le fond décalé
    if (m_background) {
        SDL_FRect bgRect = { offX, offY, m_width, m_height }; // On applique le décalage
        SDL_RenderTexture(renderer, m_background->getTexture(), nullptr, &bgRect);
    }

    // On dessine chaque élément avec le même décalage
    for (auto& el : m_elements) {
        // Sauvegarde de la position originale
        float oldX = el->getX();
        float oldY = el->getY();

        // Déplacement temporaire pour le rendu
        el->setPosition(oldX + offX, oldY + offY);
        el->draw(renderer);

        // Restauration de la position originale pour ne pas perturber l'interface
        el->setPosition(oldX, oldY);
    }
}

void Card::moveSelectedToFront() {
    if (m_selectedIndex >= 0 && m_selectedIndex < m_elements.size() - 1) {
        // On déplace l'élément à la fin du vecteur (dernier dessiné = premier plan)
        std::rotate(m_elements.begin() + m_selectedIndex, 
                    m_elements.begin() + m_selectedIndex + 1, 
                    m_elements.end());
        m_selectedIndex = m_elements.size() - 1;
    }
}

void Card::moveSelectedToBack() {
    if (m_selectedIndex > 0) {
        // On déplace l'élément au début du vecteur (premier dessiné = arrière-plan)
        std::rotate(m_elements.begin(), 
                    m_elements.begin() + m_selectedIndex, 
                    m_elements.begin() + m_selectedIndex + 1);
        m_selectedIndex = 0;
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

Element* Card::getElementAt(float x, float y) {
    // On parcourt à l'envers pour respecter l'ordre d'affichage (Z-order)
    for (int i = (int)m_elements.size() - 1; i >= 0; i--) {
        if (m_elements[i]->isClicked(x, y)) {
            m_selectedIndex = i; // On met à jour l'index pour l'inspecteur ImGui
            return m_elements[i].get(); 
        }
    }
    return nullptr;
}

void Card::addText(const std::string& content, float x, float y, SDL_Renderer* renderer) {
    m_elements.push_back(std::make_unique<TextElement>(x, y, content, renderer));
}

void Card::addImage(const std::string& path, float x, float y, SDL_Renderer* renderer) {
    m_elements.push_back(std::make_unique<ImageElement>(x, y, path, renderer));
    m_selectedIndex = m_elements.size() - 1; // Sélectionner l'image automatiquement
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

}

void Card::deleteSelectedElement() {
    if (hasSelection()) {
        // Supprime l'élément pointé par m_selectedIndex
        m_elements.erase(m_elements.begin() + m_selectedIndex);
        
        // On remet la sélection à "rien"
        m_selectedIndex = -1;
    }
}
