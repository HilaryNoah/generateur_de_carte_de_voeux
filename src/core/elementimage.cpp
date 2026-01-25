#include "elementimage.h"
#include "imgui.h"
#include <iostream>

ImageElement::ImageElement(float x, float y, const std::string& path, SDL_Renderer* renderer)
    : Element(x, y, "Image"), m_path(path) {
    
    m_texture = IMG_LoadTexture(renderer, path.c_str());
    if (m_texture) {
        SDL_GetTextureSize(m_texture, &m_w, &m_h);
    } else {
        std::cerr << "Erreur chargement image: " << SDL_GetError() << std::endl;
    }
}

ImageElement::~ImageElement() {
    if (m_texture) SDL_DestroyTexture(m_texture);
}

void ImageElement::draw(SDL_Renderer* renderer) {
    if (!m_texture) return;
    SDL_FRect dest = { m_x, m_y, m_w * m_scale, m_h * m_scale };
    SDL_RenderTexture(renderer, m_texture, nullptr, &dest);
}

bool ImageElement::isClicked(float mouseX, float mouseY) {
    return (mouseX >= m_x && mouseX <= m_x + (m_w * m_scale) &&
            mouseY >= m_y && mouseY <= m_y + (m_h * m_scale));
}

void ImageElement::showInspector() {
    ImGui::Text("Type: Image");
    ImGui::Text("Source: %s", m_path.c_str());
    ImGui::SliderFloat("Échelle", &m_scale, 0.1f, 5.0f);
    ImGui::DragFloat2("Position", &m_x);
}