#ifndef ELEMENT_H
#define ELEMENT_H

#include <SDL3/SDL.h>
#include <iostream>
#include <vector>
#include <string>

class Element {
public:
    // Constructeur : chaque élément a une position (x, y) et un nom
    Element(float x, float y, std::string name) 
        : m_x(x), m_y(y), m_name(name), m_selected(false) {}

    // Destructeur VIRTUEL : Indispensable pour éviter les fuites de mémoire
    virtual ~Element() {}

    // Méthode abstraite (= 0) : force les enfants à implémenter leur propre dessin
    virtual void draw(SDL_Renderer* renderer) = 0;

    // Méthode pour afficher les réglages dans l'interface ImGui
    virtual void showInspector() = 0;

    //deplacement
    void setPosition(float x, float y) { m_x = x; m_y = y; }

    //selection par le clic
    virtual bool isClicked(float mouseX, float mouseY) = 0;

    // Accesseurs communs
    float getX() const { return m_x; }
    float getY() const { return m_y; }
    void setSelected(bool s) { m_selected = s; }

protected:
    float m_x, m_y;
    std::string m_name;
    bool m_selected;
};

#endif