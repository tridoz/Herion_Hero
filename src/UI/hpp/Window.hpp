#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_image.h>

#include <expected>
#include <random>
#include <string>

#include "../../Exceptions/hpp/HerionDataStructureException.hpp"
#include "../../Utils/hpp/COLORS.hpp"
#include "../../Utils/hpp/JSONParser.hpp"
#include "../../Utils/hpp/Logger.hpp"
#include "Menu.hpp"
#include "SDL3/SDL_mouse.h"

class Window {

  private:
    int flags;
    int is_open;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    std::unordered_map<std::string, Menu*> menus;
    Menu* current_menu;

    std::unordered_map<std::string, SDL_Cursor*> Cursors;
    std::string current_cursor_name;

    int width, height;

  public:
    /**
     * @brief Empty constructure for Window class
     * @details It sets this->window and this->renderer to nullptr
     */
    Window();

    /**
     * @brief Base constructor for fullscreen
     * @details Create a window with a title and set it to fullscreen mode
     *
     * @param title const std::string&
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    Window(const std::string&);

    /**
     * @brief Base contructor for fullscreen
     * @details Create a window with a title and given dimensions
     *
     * @param title const std::string&
     * @param width int
     * @param height int
     *
     * @throw HerionExcpetions::DataStructure::DataStructureNullException
     */
    Window(const std::string&, int, int);

    /**
     * @brief Destructor for Window
     * @details First destroy renderer, then window, the delete menus, then destroy cursors
     */
    ~Window();

    /**
     * @brief Return a pointer to the renderer
     *
     * @return SDL_Renderer*
     */
    [[nodiscard]] auto GetRenderer() const -> SDL_Renderer*;

    /**
     * @brief Return a pointer to the window
     *
     * @return SDL_Window*
     */
    [[nodiscard]] auto GetWindow() const -> SDL_Window*;

    /**
     * @brief Call's SDL_RenderClear()
     */
    auto Clear() const -> void;

    /**
     * @brief Set the color for Window::Clear()
     *
     * @param color C0LORS::Color
     */
    auto SetColor(COLORS::Color) const -> void;

    /**
     * @brief Call's SDL_RenderPresent()
     */
    auto Present() const -> void;

    /**
     * @brief Resize the window
     * @details It's called when the user change the resolution in the settings
     *
     * @throw HerionException::File::FileException
     */
    auto Resize() -> void;

    /**
     * @brief Return the width of the window
     *
     * @return int
     */
    [[nodiscard]] auto GetWidth() const -> int;

    /**
     * @brief Brief description
     *
     * @return Description
     */
    [[nodiscard]] auto GetHeight() const -> int;

    /**
     * @brief Sleep the game
     * @details The duration of the sleep is based on 1/FPS setted in the settings
     */
    auto Sleep() const -> void;

    /**
     * @brief Load the cursors
     * @details Load all cursors to use during the execution
     *
     * @param path const std::string&
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto LoadCursors(const std::string&) -> void;

    /**
     * @brief Set the cursor
     *
     * @param name const std::string&
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     */
    auto SetCursor(const std::string&) -> void;

    /**
     * @brief Return the current cursor
     *
     * @return SDL_Cursor*
     */
    auto GetCursor() -> SDL_Cursor*;

    /**
     * @brief return if the window is open or not
     *
     * @return bool
     */
    auto IsOpen() const -> bool;

    /**
     * @brief Set the window to be visible
     */
    auto Show() -> void;

    /**
     * @brief Set the window to not be visible
     */
    auto Hide() -> void;

    /**
     * @brief Set a new menu in the window
     *
     * @param name const std::string&
     * @param menu Menu*
     */
    auto SetMenu(const std::string&, Menu*) -> void;

    /**
     * @brief Set the menu to be displayed
     *
     * @param name const std::string&
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundExceptio
     */
    auto SetCurrentMenu(const std::string&) -> void;

    /**
     * @brief Get a pointe to the current displayed menu
     *
     * @return Menu*
     */
    auto GetCurrentMenu() const -> Menu*;
};
