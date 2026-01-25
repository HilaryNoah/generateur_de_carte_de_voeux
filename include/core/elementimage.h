#include "element.h"
#include <SDL3_image/SDL_image.h>

class ImageElement : public Element {
public:
    ImageElement(float x, float y, const std::string& path, SDL_Renderer* renderer);
    ~ImageElement() override;

    void draw(SDL_Renderer* renderer) override;
    void showInspector() override;
    bool isClicked(float mouseX, float mouseY) override;

    // getters
    SDL_Texture* getTexture() const { return m_texture; }
    const std::string& getPath() const { return m_path; }

private:
    SDL_Texture* m_texture = nullptr;
    float m_w = 0, m_h = 0;
    float m_scale = 1.0f;
    std::string m_path;
};