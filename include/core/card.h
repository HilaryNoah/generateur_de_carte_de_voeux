#ifndef CARD_H
#define CARD_H

#include <vector>
#include <memory>
#include "element.h"
#include "textelement.h"
#include "elementimage.h"
#include <SDL3/SDL.h>

class Card {
public:
    Card(float width = 600.0f, float height = 800.0f);
    ~Card();

    //pour la gestion des fond d ecrans
    std::string getBackgroundPath() const;
    bool hasBackground() const { return m_background != nullptr; }

    // Gestion des éléments
    void addElement(std::unique_ptr<Element> element);
    void removeSelectedElement();
    void handleClicks(float x, float y);
    Element* getElementAt(float x, float y);
    void addText(const std::string& content, float x, float y, SDL_Renderer* renderer);
    void addImage(const std::string& path, float x, float y, SDL_Renderer* renderer);
    void setBackground(const std::string& path, SDL_Renderer* renderer);
    void removeBackground();
    void moveSelectedToBack();
    void moveSelectedToFront();
    bool hasSelection() const { return m_selectedIndex != -1; }
    void deleteSelectedElement();
    void drawForExport(SDL_Renderer* renderer, float offX, float offY);
    void exportToPNG(const std::string& filename, SDL_Renderer* renderer);
    
    Element* getSelectedElement() {
        if (hasSelection()) return m_elements[m_selectedIndex].get();
        return nullptr;
    }

    // Rendu
    void draw(SDL_Renderer* renderer);
    void showEditor(); // L'interface ImGui pour la carte

private:
    float m_width, m_height;
    SDL_Color m_backgroundColor;
    
    // Le conteneur polymorphique
    std::unique_ptr<ImageElement> m_background = nullptr; // Le fond est unique
    std::vector<std::unique_ptr<Element>> m_elements;
    
    // Index de l'élément actuellement sélectionné (-1 si aucun)
    int m_selectedIndex = -1;
};

#endif