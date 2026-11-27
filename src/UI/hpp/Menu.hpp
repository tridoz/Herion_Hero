//
// Created by trida on 11/19/25.
//

#ifndef HERION_HERO_MENU_HPP
#define HERION_HERO_MENU_HPP

#include <SDL3/SDL.h>
#include <SDL3/SDL_image.h>

#include "../../Exceptions/hpp/HerionFileException.hpp"
#include "../../Textures/hpp/TextureManager.hpp"
#include "../../Utils/hpp/ButtonsFunctions.hpp"
#include "../../Utils/hpp/CMD.hpp"
#include "../../Utils/hpp/JSONParser.hpp"
#include "../../Utils/hpp/Logger.hpp"
#include "Button.hpp"
#include "Font.hpp"
#include "SliderSelector.hpp"
#include "Text.hpp"

class Menu {

  protected:
    TextureManager* texture_manager;
    Texture* background;

    float mouse_offset;
    const std::string base_path = "../";
    float scale;
    float char_dim;
    std::string button_style;

    SDL_FRect background_rect;

    std::unordered_map<std::string, std::function<void()>> buttons_functions;

    std::unordered_map<std::string, Button*> buttons;
    std::unordered_map<std::string, Text*> texts;
    std::unordered_map<std::string, SliderSelector*> slider_selectors;

    std::string filepath;
    std::string background_filepath;
    std::string type;
    std::string font_style;

    /**
     * @brief Rescale a given rectangle based on the current scale
     *
     * @param rect SDL_FRect*
     */
    auto Rescale(SDL_FRect*) -> void;

    /**
     * @brief Return the value of the DynamciText type in the menu configuration
     *
     * @param option const std::string&
     *
     * @return std::string
     */
    auto GetText(const std::string&) -> std::string;

    /**
     * @brief Given a character it checks if it's in the supported special characters
     *
     *
     * @param c const char
     *
     * @return bool
     */
    auto isspecial(const char) -> bool;

    /**
     * @brief Given a supported special characters, returns it's name
     *
     * @param c const char
     *
     * @return std::string
     */
    auto GetNameOfSpecialChar(const char) -> std::string;

    /**
     * @brief Given a string, it split it based on spaces
     *
     * @param to_split const std::string
     *
     * @return std::vector<std::string>
     */
    auto split(const std::string&) -> std::vector<std::string>;

    virtual auto CheckCollision(const std::vector<SDL_FRect>&, float, float) -> bool = 0;

  public:
    /**
     * @brief Base constructur for Menu
     * @details It sets all the ButtonsFunction for that menu
     */
    Menu();

    /**
     * @brief Deconstructuor for Menu
     * @details it deletes every button
     */
    ~Menu();

    /**
     * @brief Set dimensions for the menu, so it know how large it is
     * @details Menu needs to know dimensions for LoadConfiguration()
     *
     * @param width float
     * @param height float
     */
    auto SetDimension(float, float) -> void;

    /**
     * @brief Set the texture manager for that menu
     * @details Each menu get it's own instance of the texture manager.
     *
     * @param texture_manager TextureManager*
     */
    auto SetTextureManager(TextureManager*) -> void;

    /**
     * @brief Get all the buttons of the menuu
     *
     * @return std::vector<Button>
     */
    auto GetButtons() const -> std::vector<Button*>;

    virtual auto GetCollisionButton(float, float) -> Button* = 0;
    virtual auto LoadConfiguration(const std::string&) -> void = 0;
    virtual auto Draw(SDL_Renderer*) const -> void = 0;

    /**
     * @brief Set how much the mouse has scrolled
     *
     * @param offset float
     */
    auto SetMouseOffset(float) -> void;

    /**
     * @brief Reload the menu configurations
     * @details needed for resolution changes
     */
    auto ReloadConfiguration() -> void;
};

#endif // HERION_HERO_MENU_HPP
