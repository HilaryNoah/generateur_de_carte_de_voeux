#include "element.h"
#include "imgui.h"

class TextElement : public Element {
public:
    TextElement(float x, float y, std::string content) 
        : Element(x, y, "Texte"), m_content(content) {}

    // On implémente le dessin spécifique au texte
    void draw(SDL_Renderer* renderer) override {
        // Ici, on utiliserait SDL_ttf pour rendre le texte
        // Pour l'instant, on peut dessiner un rectangle temporaire
        SDL_FRect rect = { m_x, m_y, 100, 30 };
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &rect);
    }

    // On crée l'interface de modification pour ce texte
    void showInspector() override {
        ImGui::Text("Type: Objet Texte");
        ImGui::InputFloat("Position X", &m_x);
        ImGui::InputFloat("Position Y", &m_y);
        
        char buf[128];
        strncpy(buf, m_content.c_str(), 128);
        if (ImGui::InputText("Contenu", buf, 128)) {
            m_content = buf;
        }
    }

private:
    std::string m_content;
    SDL_Color m_color = {255, 255, 255, 255};
};