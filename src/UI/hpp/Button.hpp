//
// Created by david on 21/11/2025.
//

#ifndef HERION_HERO_BUTTON_HPP
#define HERION_HERO_BUTTON_HPP

#include <SDL3/SDL.h>
#include <functional>

#include "../../Textures/hpp/Renderable.hpp"
#include "../../Utils/hpp/Logger.hpp"

class Button {

  public:
    enum class State : std::uint8_t { UNACTIVE, CLICKED, FOCUSED };

  private:
    std::function<void()> OnClick;
    std::function<std::string()> OnClickReturn;

    std::unordered_map<State, std::vector<Renderable*>> renderables;
    std::vector<Renderable*> renderable;
    SDL_FRect interaction_rect;
    std::string text;

  public:
    State state;

    /**
     * @brief Constructor for Button
     *
     * @details it sets the state to State::UNACTIVE
     */
    Button();

    /**
     * @brief Return the interaction rect
     *
     * @return SDL_FRect*
     */
    auto GetInteractionRect() -> SDL_FRect*;

    /**
     * @brief Set the interction rect
     *
     * @param rect const SDL_Frect*
     */
    auto SetInteractionRect(const SDL_FRect&) -> void;

    /**
     * @brief Set the action to perform when clicked
     *
     * @param func std::function<void()>
     */
    auto SetOnClick(std::function<void()>) -> void;

    /**
     * @brief Set the function to return a string value when clicked
     *
     * @param func std::function<std::string()>
     */
    auto SetOnClickReturn(std::function<std::string()>) -> void;

    /**
     * @brief Execute the function set with SetOnClick()
     */
    auto Click() const -> void;

    /**
     * @brief Execute the function set with SetOnClickReturn();
     *
     * @return std::string
     */
    auto ClickReturn() const -> std::string;

    /**
     * @brief Set the renderable to draw the button
     *
     * @param renderables std::vector<Renderable*>
     */
    auto SetRenderables(std::vector<Renderable*>) -> void;

    /**
     * @brief Add renderable to draw in a specific state
     *
     * @param state State
     * @param renderables std::vector<Renderable*>
     */
    auto addRenderables(State, std::vector<Renderable*>) -> void;

    /**
     * @brief Draw the button
     *
     * @param renderer SDL_Renderer*
     *
     * @throw HerionException::DataStructure::DataStructureNullExeption
     */
    auto Draw(SDL_Renderer*) const -> void;

    /**
     * @brief Draw the button with an offset
     *
     * @param renderer SDL_Renderer*
     * @param offset_y const float
     * @param offset_x const float
     *
     * @throw HerionException::DataStructure::DataStructureNullExeption
     */
    auto DrawWithOffset(SDL_Renderer*, const float, const float) const -> void;

    /**
     * @brief Get all the rectangles of the button
     *
     * @return std::vector<SDL_FRect>
     */
    auto GetRects() -> std::vector<SDL_FRect>;

    /**
     * @brief Set the text that the button need to display
     *
     * @param text const std::string&
     */
    auto SetText(const std::string&) -> void;

    /**
     * @brief Return the button's text
     *
     * @return std::strin
     */
    auto GetText() const -> std::string;
};

#endif // HERION_HERO_BUTTON_HPP
