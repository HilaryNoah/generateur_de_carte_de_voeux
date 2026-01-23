#ifndef CARD_H
#define CARD_H

#include <vector>
#include <memory>
#include "element.h"
#include <SDL3/SDL.h>

class Card {
public:
    Card(float width = 600.0f, float height = 400.0f);
    ~Card();

    // Gestion des éléments
    void addElement(std::unique_ptr<Element> element);
    void removeSelectedElement();
    void handleClicks(float x, float y);

    // Rendu
    void draw(SDL_Renderer* renderer);
    void showEditor(); // L'interface ImGui pour la carte

private:
    float m_width, m_height;
    SDL_Color m_backgroundColor;
    
    // Le conteneur polymorphique
    std::vector<std::unique_ptr<Element>> m_elements;
    
    // Index de l'élément actuellement sélectionné (-1 si aucun)
    int m_selectedIndex = -1;
};

#endif