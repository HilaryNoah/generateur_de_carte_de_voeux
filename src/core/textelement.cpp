#include "textelement.h"
#include "imgui.h"

// Définition de la variable statique (réserve l'espace mémoire)
std::vector<std::string> TextElement::s_availableFonts;

TextElement::TextElement(float x, float y, const std::string& text, SDL_Renderer* renderer)
    : Element(x, y, "Texte"), m_text(text), m_renderer(renderer) {
    // On charge une police par défaut (assure-toi d'avoir le fichier dans ton dossier)
    m_font = TTF_OpenFont("../assets/polices/LobsterTwo-BoldItalic.ttf", m_fontSize);
    if (m_font == nullptr) {
        // Affiche l'erreur exacte dans la console
        std::cout << "ERREUR FONT : " << SDL_GetError() << std::endl;
    } else {
        std::cout << "Police chargee avec succes !" << std::endl;
    }
    if (m_font && renderer) {
        updateTexture(renderer); // C'est ici que la texture naît
    }
    updateTexture(renderer);
}

TextElement::~TextElement() {
    if (m_texture) SDL_DestroyTexture(m_texture);
    if (m_font) TTF_CloseFont(m_font);
}

void TextElement::updateTexture(SDL_Renderer* renderer) {
    if (m_texture) SDL_DestroyTexture(m_texture);

    // Rendu du texte vers une surface
    SDL_Surface* surf = TTF_RenderText_Blended(m_font, m_text.c_str(), 0, m_color);
    if (surf) {
        m_w = (float)surf->w;
        m_h = (float)surf->h;
        m_texture = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_DestroySurface(surf);
    }
    m_needsUpdate = false;
}

void TextElement::draw(SDL_Renderer* renderer) {
    if (m_needsUpdate) updateTexture(renderer);
    if (!m_texture) return;

    SDL_FRect dest = { m_x, m_y, m_w, m_h };
    SDL_RenderTexture(renderer, m_texture, nullptr, &dest);
}



void TextElement::showInspector() {
    ImGui::Text("Configuration du Texte");
    
    // 1. Changement du contenu
    char buf[256];
    strncpy(buf, m_text.c_str(), 256);
    if (ImGui::InputText("Contenu", buf, 256)) {
        m_text = buf;
        m_needsUpdate = true;
    }

    // 2. SÉLECTEUR DE POLICE
    if (ImGui::BeginCombo("Police", m_currentFontName.c_str())) {
        for (const auto& fontName : s_availableFonts) {
            bool isSelected = (m_currentFontName == fontName);
            if (ImGui::Selectable(fontName.c_str(), isSelected)) {
                m_currentFontName = fontName;
                
                // Recharger la police et la texture
                if (m_font) TTF_CloseFont(m_font);
                std::string fullPath = "../assets/polices/" + m_currentFontName;
                m_font = TTF_OpenFont(fullPath.c_str(), m_fontSize);
                m_needsUpdate = true;
            }
            if (isSelected) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }

    // 3. Taille de la police
    if (ImGui::SliderInt("Taille", &m_fontSize, 10, 120)) {
        if (m_font) TTF_CloseFont(m_font);
        std::string fullPath = "../assets/polices/" + m_currentFontName;
        m_font = TTF_OpenFont(fullPath.c_str(), m_fontSize);
        m_needsUpdate = true;
    }

    float col[4] = { m_color.r/255.0f, m_color.g/255.0f, m_color.b/255.0f, 1.0f };
    if (ImGui::ColorEdit4("Couleur", col)) {
        m_color = {(Uint8)(col[0]*255), (Uint8)(col[1]*255), (Uint8)(col[2]*255), 255};
        m_needsUpdate = true;
    }

    ImGui::DragFloat("Position X", &m_x);
    ImGui::DragFloat("Position Y", &m_y);

    // Si une modif a été faite, on met à jour la texture
    if (m_needsUpdate) {
        updateTexture(m_renderer);
    }
}

bool TextElement::isClicked(float mouseX, float mouseY) {
    return (mouseX >= m_x && mouseX <= m_x + m_w &&
            mouseY >= m_y && mouseY <= m_y + m_h);
}