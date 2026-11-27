//
// Created by david on 17/11/2025.
//

#ifndef HERION_HERO_ROOM_HPP
#define HERION_HERO_ROOM_HPP

#include <vector>

#include "../../Entities/hpp/Player.hpp"
#include "Tile.hpp"

class Room {

  protected:
    std::vector<std::vector<Tile*>> tiles;

    std::string filepath;

    int horizontal_tiles, vertical_tiles;
    int width, height;
    float tile_width, tile_height;
    int spawn_x, spawn_y;

  public:
    /**
     * @brief Base constructor for Room
     */
    Room();

    /**
     * @brief Destructor
     */
    ~Room();

    /**
     * @brief Return all the tiles of a room
     *
     * @return std::vector<std::vector<Tile*>>
     */
    auto GetTiles() -> std::vector<std::vector<Tile*>>;

    /**
     * @brief Set all the tiles of a room
     *
     * @param tiles std::vector<std::vector<Tile*>>&
     */
    auto SetTiles(const std::vector<std::vector<Tile*>>&) -> void;

    /**
     * @brief Draw the room
     *
     * @param renderer SDL_Renderer*
     *
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto Draw(SDL_Renderer*) -> void;

    /**
     * @brief Set the spawning coordinates for the player in that room
     *
     * @param coordinate_x int
     * @param coordinate_y int
     */
    auto SetSpawnCoord(int, int) -> void;

    /**
     * @brief Get the spawn coordinate x
     *
     * @return int
     */
    [[nodiscard]] auto GetSpawnX() const -> int;

    /**
     * @brief Get the spawn coordinate y
     *
     * @return int
     */
    [[nodiscard]] auto GetSpawnY() const -> int;

    /**
     * @brief Get how many horizontal tiles there are in the room
     *
     * @return int
     */
    [[nodiscard]] auto GetHorizontalTiles() const -> int;

    /**
     * @brief Get how many vertical tiles there are in the room
     *
     * @return int
     */
    [[nodiscard]] auto GetVerticalTiles() const -> int;

    /**
     * @brief Set the path to the map scheme file
     *
     * @param path const std::string&
     */
    auto SetFilepath(const std::string&) -> void;

    /**
     * @brief Check if the player has collision with any tile
     *
     * @param player Player*
     */
    auto CheckPlayerCollision(Player*) -> void;
};

#endif // HERION_HERO_ROOM_HPP
