#ifndef IMAGE_ELEMENT_H
#define IMAGE_ELEMENT_H

#include "element.h"
#include <SDL3_image/SDL_image.h>

class ImageElement : public Element {
public:
    ImageElement(float x, float y, const std::string& path, SDL_Renderer* renderer);
    ~ImageElement();

    void draw(SDL_Renderer* renderer) override;
    void showInspector() override;
    bool isClicked(float mouseX, float mouseY);

private:
    SDL_Texture* m_texture = nullptr;
    float m_width = 0, m_height = 0;
    float m_scale = 1.0f;
    std::string m_path;
};

#endif