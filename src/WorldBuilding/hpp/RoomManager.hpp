//
// Created by david on 18/11/2025.
//

#ifndef HERION_HERO_ROOMMANAGER_HPP
#define HERION_HERO_ROOMMANAGER_HPP

#include "../../Exceptions//hpp/HerionFileException.hpp"
#include "../../Textures/hpp/TextureManager.hpp"
#include "EditorRoom.hpp"
#include "Room.hpp"
#include "Tile.hpp"

class RoomManager {

  private:
    TextureManager* textureManager;
    int player_spawn_cell_y;
    int player_spawn_cell_x;

    struct Node {
        Room* room = nullptr;
        Node* left = nullptr;
        Node* right = nullptr;
        Node* up = nullptr;
        Node* down = nullptr;
    };

    Node* spawn_room;
    Node* current_room;

    int screen_width;
    int screen_height;
    int horizontal_tiles;
    int vertical_tiles;

  public:
    enum class ROOM_TYPE : std::uint8_t { ANCIENT_RUINS, LAVA, ICE, DARK, HOLY, POISON };

    enum class DIRECTION : std::uint8_t { DIR_NONE, DIR_UP, DIR_LEFT, DIR_DOWN, DIR_RIGHT };

    /**
     * @brief Base constructor for RoomManager
     */
    RoomManager();

    /**
     * @brief destructor
     */
    ~RoomManager();

    /**
     * @brief Set dimensions to create room
     *
     * @param screen_width int
     * @param screen_heigth int
     * @param horizontal_tiles int
     * @param vertiacal_tiles int
     */
    [[nodiscard]] auto SetDimensions(int, int, int, int) -> void;

    /**
     * @brief Set the texture manager for the room manager
     *
     * @param texture_manager TextureManager*
     */
    auto SetTextureManager(TextureManager*) -> void;

    /**
     * @brief Generate a room
     *
     * @details Generate a room in the direction from the current room with the scheme of the given map path
     *
     * @param dir DIRECTION
     * @param path const std::string&
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     */
    auto GenerateRoom(DIRECTION, const std::string&) -> void;

    /**
     * @brief Generate an editor room
     * @details Take the pointer to an EditorRoom and modify the tiles inside based on the map scheme provided
     *
     * @param editor_room EditorRoom
     * @param path const std::string&
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     */
    auto GenerateEditorRoom(EditorRoom*, const std::string&) -> void;

    /**
     * @brief Resize all the tiles in the current room
     *
     * @details Called when changing resolution
     *
     * @throw HerionException::File::FileMalformedException
     */
    auto ResizeRoom() -> void;

    /**
     * @brief Resize the given EditorRoom
     *
     * @param editor_room EditorRoom*

     * @throw HerionException::File::FileMalformedException
     */
    auto ResizeEditorRoom(EditorRoom*) -> void;

    /**
     * @brief Return a pointer to the current room
     *
     * @return Room*
     */
    [[nodiscard]] auto GetCurrentRoom() const -> Room*;

    /**
     * @brief Generate a room to the left from the current room
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFound
     * @throw HerionException::File::FileException
     */
    auto GoLeft() -> void;

    /**
     * @brief Generate a room to the right from the current room
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFound
     * @throw HerionException::File::FileException
     */
    auto GoRight() -> void;

    /**
     * @brief Generate a room to the top from the current room
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFound
     * @throw HerionException::File::FileException
     */
    auto GoUp() -> void;

    /**
     * @brief Generate a room to the bottom from the current room
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFound
     * @throw HerionException::File::FileException
     */
    auto GoDown() -> void;

    /**
     * @brief Get the x coordinate of where the player spawn
     *
     * @return int
     */
    [[nodiscard]] auto GetPlayerSpawnCellY() const -> int;

    /**
     * @brief Get the y coordinate of where the player spawn
     *
     * @return int
     */
    [[nodiscard]] auto GetPlayerSpawnCellX() const -> int;

    /**
     * @brief Draw the current room
     *
     * @param renderer SDL_Renderer*
     *
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto DrawCurrentRoom(SDL_Renderer*) const -> void;
};

#endif // HERION_HERO_ROOMMANAGER_HPP
