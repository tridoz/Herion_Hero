#pragma once

#include "Texture.hpp";

class Renderable {
  private:
    Texture* texture;
    SDL_FRect* rect;

  public:
    Renderable() = default;

    /**
     * @brief Base constructor for Renderable
     *
     * @param texture Texture*
     * @param rect SDL_FRect*
     */
    Renderable(Texture*, SDL_FRect*);

    /**
     * @brief Return the texture
     *
     * @return Texture*
     */
    auto GetTexture() -> Texture*;

    /**
     * @brief Return the rectangle
     *
     * @return SDL_FRect*
     */
    auto GetRect() -> SDL_FRect*;
};