#pragma once

#include <SDL3/SDL.h>

#include <functional>
#include <thread>
#include <vector>

#include "../../Textures/hpp/Renderable.hpp"
#include "../../Utils/hpp/Logger.hpp"

class SliderSelector {
  private:
    std::vector<Renderable*> renderables;

    std::string to_set;

    bool is_updating;

    float offsetX, offsetY;

    Texture* slider_button_texture;
    SDL_FRect slider_button_rect;

    Texture* slider_bar_texture;
    SDL_FRect slider_bar_rect;

    int max_value;
    int min_value;

    float max_value_x;
    float min_value_x;

    float step;
    float length;

  public:
    /**
     * @brief Empty constructur for SliderSelector
     * @details Set every parameter to nullprr or 0
     */
    SliderSelector();

    /**
     * @brief Destructuro for SliderSelector
     * @details Calls StopUpdating()
     */
    ~SliderSelector();

    /**
     * @brief Set the renderable to draw
     *
     * @param renderables std::vector<Renderable*>
     */
    auto SetRenderable(std::vector<Renderable*>) -> void;

    /**
     * @brief Set the texture for the slider button
     *
     * @param texture Texture*
     */
    auto SetSliderButtonTexture(Texture*) -> void;

    /**
     * @brief Set the rectangle for the slider button
     *
     * @param rect SDL_FRect
     */
    auto SetSliderButtonRect(SDL_FRect) -> void;

    /**
     * @brief Set the texture for the slider bar
     *
     * @param texture Texture*
     */
    auto SetSliderBarTexture(Texture*) -> void;

    /**
     * @brief Set the rectangle for the slider bar
     *
     * @param rect SDL_FRect
     */
    auto SetSliderBarRect(SDL_FRect) -> void;

    /**
     * @brief Set the max, min and step values
     *
     * @param max float
     * @param min float
     * @param step float
     */
    auto SetMaxMinStep(float, float, float) -> void;

    /**
     * @brief Set the max and min value for the slider
     *
     * @param max_x float
     * @param min_x float
     */
    auto SetXValues(float, float) -> void;

    /**
     * @brief Return a pointer to the slider button
     * @details Return a pointer to the slider button if the mouse coordianates given are inside it
     *
     * @param mouse_x float
     * @param mouse_y float
     *
     * @return SDL_FRect* || nullptr
     */
    [[nodiscard]] auto GetSliderButtonRect(float, float) -> SDL_FRect*;

    /**
     * @brief Tells the slider that it's currently begin dragged
     */
    auto StartUpdating() -> void;

    /**
     * @brief Tells the slider that the dragging stopped;
     */
    auto StopUpdating() -> void;

    /**
     * @brief Draw the SliderSelector
     * @details Draw the SliderSelector on the given renderer
     *
     * @param renderer SDL_Renderer*
     *
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto Draw(SDL_Renderer*) const -> void;

    /**
     * @brief Tells if the SliderSelector is currently being dragged
     *
     * @return bool
     */
    [[nodiscard]] auto IsUpdating() const -> bool;

    /**
     * @brief Set the offset on the x axis for the slider button
     * @details Change the slider button coordinates based on the dragging made by the user in the x axis
     *
     * @param offset_x float
     */
    auto SetOffsetX(float) -> void;

    /**
     * @brief Set the offset on the y axis for the slider button
     * @details Change the slider button coordinates based on the dragging made by the user in the y axis
     *
     * @param offset_y float the
     */
    auto SetOffsetY(float) -> void;

    /**
     * @brief Set the length of the slider button
     *
     * @param lenght float
     */
    auto SetLength(float) -> void;

    /**
     * @brief Save the volume
     */
    auto SaveVolume() -> void;

    /**
     * @brief Set the volume to manage
     *
     * @param volume_to_manage const std::string&
     */
    auto SetToSet(const std::string&) -> void;

    /**
     * @brief Return the maximum x value
     *
     * @return float
     */
    [[nodiscard]] auto GetMaxX() const -> float;

    /**
     * @brief Return the minimum x value
     *
     * @return float
     */
    [[nodiscard]] auto GetMinX() const -> float;

    /**
     * @brief Return the current offset on the x axis
     *
     * @return float
     */
    [[nodiscard]] auto GetOffsetX() const -> float;

    /**
     * @brief Return the current offset on the y axis
     *
     * @return float
     */
    [[nodiscard]] auto GetOffsetY() const -> float;
};
