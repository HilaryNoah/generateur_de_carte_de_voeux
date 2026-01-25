#ifndef TEXT_ELEMENT_H
#define TEXT_ELEMENT_H

#include "element.h"
#include <SDL3_ttf/SDL_ttf.h>

class TextElement : public Element {
protected:
    SDL_Renderer* m_renderer;
public:
    //pour les polices
    static std::vector<std::string> s_availableFonts;

    TextElement(float x, float y, const std::string& text, SDL_Renderer* renderer);
    ~TextElement();

    static void initFontList();

    void draw(SDL_Renderer* renderer) override;
    void showInspector() override;
    bool isClicked(float mouseX, float mouseY);

private:
    void updateTexture(SDL_Renderer* renderer); // Pour mettre à jour l'image du texte

    std::string m_text;
    TTF_Font* m_font = nullptr;
    SDL_Texture* m_texture = nullptr;
    std::string m_currentFontName = "Cheva Display Demo.otf";
    SDL_Color m_color = {0, 0, 0, 255}; // Noir par défaut
    float m_w = 0, m_h = 0;
    int m_fontSize = 48;
    bool m_needsUpdate = true;
};

#endif