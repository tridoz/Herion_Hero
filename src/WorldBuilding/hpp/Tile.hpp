
#ifndef HERION_HERO_TILE_HPP
#define HERION_HERO_TILE_HPP

#include <SDL3/SDL.h>

#include "../../Textures/hpp/Texture.hpp"
#include "../../Utils/hpp/Logger.hpp"
class Tile {
  private:
    const Texture* texture;
    bool hasHitbox;
    SDL_FRect rect{};

  public:
    /**
     * @brief Base contructor for Tile
     */
    Tile();

    /**
     * @brief Destructor
     */
    ~Tile();

    /**
     * @brief Set the texture for the tile
     *
     * @param texture const Texture*
     */
    auto SetTexture(const Texture*) -> void;

    /**
     * @brief Set the rectangle for the texture
     *
     * @param x float
     * @param y float
     * @param w float
     * @param h float
     */
    auto SetRect(float, float, float, float) -> void;

    /**
     * @brief Draw the tile
     *
     * @param renderer SDL_Renderer*
     *
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto Draw(SDL_Renderer*) const -> void;

    /**
     * @brief Set if the tile should have hitbox or not
     *
     * @param has_hitbox bool
     */
    auto SetHitbox(bool) -> void;

    /**
     * @brief Return a pointer to the tile's rect
     *
     * @return SDL_Frect*
     */
    auto GetRect() -> SDL_FRect*;

    /**
     * @brief Return if the tile has hitbox
     *
     * @return bool
     */
    [[nodiscard]] auto HasHitbox() const -> bool;

    /**
     * @brief Get texture code
     *
     * @return std::string
     */
    [[nodiscard]] auto GetCode() const -> std::string;
};

#endif // HERION_HERO_TILE_HPP
