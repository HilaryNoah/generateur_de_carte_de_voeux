#include "../../include/core/elementimage.h"
#include "imgui.h"
#include <iostream>

ImageElement::ImageElement(float x, float y, const std::string& path, SDL_Renderer* renderer) 
    : Element(x, y, "Image"), m_path(path) {
    
    // Chargement de la texture
    m_texture = IMG_LoadTexture(renderer, path.c_str());
    if (!m_texture) {
        std::cerr << "Erreur chargement image : " << SDL_GetError() << std::endl;
    } else {
        // Récupérer les dimensions originales de l'image (syntaxe SDL3)
        SDL_GetTextureSize(m_texture, &m_width, &m_height);
    }
}

bool ImageElement::isClicked(float mouseX, float mouseY) {
    // On prend en compte l'échelle (scale) pour la hitbox !
    float finalWidth = m_width * m_scale;
    float finalHeight = m_height * m_scale;

    return (mouseX >= m_x && mouseX <= m_x + finalWidth &&
            mouseY >= m_y && mouseY <= m_y + finalHeight);
}

ImageElement::~ImageElement() {
    if (m_texture) {
        SDL_DestroyTexture(m_texture);
    }
}

void ImageElement::draw(SDL_Renderer* renderer) {
    if (!m_texture) return;

    // Définir la zone de rendu (FRect pour SDL3 utilise des float)
    SDL_FRect destRect = { m_x, m_y, m_width * m_scale, m_height * m_scale };
    
    // Rendu de la texture
    SDL_RenderTexture(renderer, m_texture, nullptr, &destRect);
}

void ImageElement::showInspector() {
    ImGui::Text("Type: Image");
    ImGui::Text("Fichier: %s", m_path.c_str());
    ImGui::DragFloat("Position X", &m_x);
    ImGui::DragFloat("Position Y", &m_y);
    ImGui::SliderFloat("Échelle", &m_scale, 0.1f, 5.0f);
}