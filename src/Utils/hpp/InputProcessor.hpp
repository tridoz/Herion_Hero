//
// Created by david on 16/11/2025.
//

#ifndef HERION_HERO_INPUTINTERPRETER_HPP
#define HERION_HERO_INPUTINTERPRETER_HPP

#include <SDL3/SDL.h>
#include <SDL3/SDL_image.h>

#include <chrono>
#include <string>
#include <unordered_map>

#include "../../Entities/hpp/Player.hpp"
#include "../../Sound/hpp/SoundBoard.hpp"
#include "../../UI/hpp/ButtonMenu.hpp"
#include "../../UI/hpp/Menu.hpp"
#include "../../UI/hpp/ScrollPaneMenu.hpp"
#include "../../UI/hpp/Window.hpp"
#include "../../WorldBuilding/hpp/EditorRoom.hpp"
#include "../../WorldBuilding/hpp/RoomManager.hpp"

#define MAX_SCANCODES 512

class InputProcessor {

  private:
    Player* player{};
    RoomManager* room_manager{};
    SliderSelector* active_slider{};
    std::unordered_map<std::string, TextureManager*> texture_managers;
    EditorRoom* editor_room{};
    bool key_left_pressed;
    bool key_right_pressed;
    bool space_pressed;
    std::unordered_map<std::string, Window*> window_tools;
    SDL_Event event{};
    bool keys[MAX_SCANCODES] = {false};
    std::unordered_map<std::string, Menu*> menus;
    bool running;
    bool mouse_left_pressed;
    bool mouse_right_pressed;

    /**
     * @brief process pressing of a pressed key
     *
     * @param scancode int
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     */
    auto process_key_down(int) -> void;

    /**
     * @brief pressing releasing of a key
     *
     * @param scancode int
     */
    auto process_key_up(int) -> void;

    /**
     * @brief process key down in main menu
     *
     * @param scancode int
     */
    auto process_main_menu(int) -> void;

    /**
     * @brief process key down in animation editor  menu
     *
     * @param scancode int
     */
    auto process_animation_editor(int) -> void;

    /**
     * @brief process key down in main menu
     *
     * @param scancode int
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DatastructureEntryNotFoundException
     */
    auto process_level_editor(int) -> void;

    /**
     * @brief process key down in game
     *
     * @param scancode int
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DatastructureEntryNotFoundException
     */
    auto process_in_game(int) -> void;

    /**
     * @brief Process when mouse left is pressed
     */
    auto process_mouse_left_pressed() -> void;

    /**
     * @brief Process when mouse left is lifted
     */
    auto process_mouse_left_lifted() -> void;

    /**
     * @brief Process when there is mouse motion
     *
     * @param mouse_x
     * @param mouse_y
     */
    auto process_mouse_motion(float, float) -> void;

    /**
     * @brief Process when mouse right is pressed
     */
    auto process_mouse_right_pressed() -> void;

    /**
     * @brief Process when mouse right is lifted
     */
    auto process_mouse_right_lifted() -> void;

    /**
     * @brief Check if all windows are closed
     *
     * @throw HerionException::DataStructure::DataStructureNullException
     *
     * @return bool
     */
    auto AllWindowsClosed() -> bool;
    float mouse_x;
    float mouse_y;

  public:
    /**
     * @brief Base constructor for InputProcessor
     */
    InputProcessor();

    /**
     * @brief Destructor
     */
    ~InputProcessor();

    /**
     * @brief Set event to check
     *
     * @param event SDL_Event&
     */
    auto SetEvent(SDL_Event&) -> void;

    /**
     * @brief Process the event
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     */
    auto Process() -> void;

    /**
     * @brief Return if the program should stop
     *
     * @return bool
     */
    [[nodiscard]] auto ShouldQuit() const -> bool;

    /**
     * @brief Return if the mouse left is pressed
     *
     * @return bool
     */
    [[nodiscard]] auto isMouseLeftPressed() const -> bool;

    /**
     * @brief Return if the mouse right is pressed
     *
     * @return bool
     */
    [[nodiscard]] auto isMouseRightPressed() const -> bool;

    /**
     * @brief Update player movement
     *
     * @param delta_time float
     */
    auto update_player_movement(float) -> void;

    /**
     * @brief Set the player
     *
     * @param player Player*
     */
    auto SetPlayer(Player*) -> void;

    /**
     * @brief Set the room manager
     *
     * @param room_manager RoomManager*
     */
    auto SetRoomManager(RoomManager*) -> void;

    /**
     * @brief Set the windows for the editor menu
     *
     * @param windows std::unorderer_map<std::string, Window*>
     */
    auto SetWindowTools(std::unordered_map<std::string, Window*>) -> void;

    /**
     * @brief Set a new menu
     *
     * @param menu_name std::string
     * @param menu Menu*
     */
    auto SetMenus(std::string, Menu*) -> void;

    /**
     * @brief Set texture manager for a specific window
     *
     * @param window_name std::strin
     * @param texture_manager TextureManager*
     */
    auto SetTextureManager(std::string, TextureManager*) -> void;

    /**
     * @brief Set the editor room
     *
     * @param editor_room EditorRoom*
     */
    auto SetEditorRoom(EditorRoom*) -> void;
};

#endif // HERION_HERO_INPUTINTERPRETER_HPP
