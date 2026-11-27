//
// Created by trida on 12/10/25.
//

#ifndef HERION_HERO_TEXT_HPP
#define HERION_HERO_TEXT_HPP

#include <SDL3/SDL.h>

#include "../../Textures/hpp/Renderable.hpp"
#include "../../Utils/hpp/Logger.hpp"

class Text {
  private:
    std::vector<Renderable*> renderable;

  public:
    /**
     * @brief Empty constuctor for Text
     */
    Text();

    /**
     * @brief Add the renderable to the text
     *
     * @param renderables std::vector<Renderable*>
     */
    auto SetRenderables(std::vector<Renderable*>) -> void;

    /**
     * @brief Draw the text
     * @details Draw the text on the given renderer
     *
     * @param renderer SDL_Renderer*
     *
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto Draw(SDL_Renderer*) const -> void;

    /**
     * @brief Draw the text
     * @details Draw the text on the given renderer, but with a given offset on the x and y axis
     *
     * @param renderer SDL_Renderer*
     * @param offset_y const
     * @param offset_x const
     *
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto DrawWithOffset(SDL_Renderer*, const float, const float) const -> void;
};

#endif // HERION_HERO_TEXT_HPP