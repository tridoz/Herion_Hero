//
// Created by tridoz on 20/05/26.
//

#ifndef HERION_HERO_SCROLLPANEMENU_HPP
#define HERION_HERO_SCROLLPANEMENU_HPP

#include "Menu.hpp"

class ScrollPaneMenu : public Menu {

  private:
    struct TextureFile {
        std::string name;
        std::string path;
        Texture* texture;
    };

    struct Directory {
        int depth;
        std::string path;
        std::unordered_map<std::string, Directory*> SubDirectory;
        std::vector<TextureFile> Files;
    };

    Directory* directory;

    /**
     * @brief Create the buttons and texts
     * @details Given an already-built directory it travels it recursevly to create buttons and texts represeting the
     * file system
     *
     * @param dir Directory*&
     */
    auto CreateButtonsAndTexts(Directory*&) -> void;

    /**
     * @brief Create the rapresentation of the filesystem
     * @details given an empty directory, a starting path and a current depth indicator, it travels all subdirectories
     * to create a filesystem structure
     *
     * @param dir Directory*&
     * @param base_path const std::string&
     * @param depth int
     */
    auto CreateSubDirectories(Directory*&, const std::string&, int) -> void;

  public:
    /**
     * @brief Checks collisions between a vector of rectangles and a point
     *
     * @details Given a reference to a vector of SDL_FRect and 2 coordinates represeting a point, in returns if they
     * collide. It's used to check if a button is clicked
     *
     * @param rects const std::vector<SDL_FRect>&
     * @param mouse_x float
     * @param mouse_y float
     *
     * @return bool
     */
    auto CheckCollision(const std::vector<SDL_FRect>&, float, float) -> bool override;

    /**
     * @brief Load the menu configuration
     * @details Load the menu configuration from a given .json file
     *
     * @param path const std::string&
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     */
    auto LoadConfiguration(const std::string&) -> void override;

    /**
     * @brief Draw the menu
     * @details Draw the menu on the given renderer
     *
     * @param 1 SDL_Renderer* the renderer on which the menu should be drawn
     */
    auto Draw(SDL_Renderer*) const -> void override;

    /**
     * @brief Get the button that is being clicked
     *
     * @param mouse_x float
     * @param mouse_y float
     *
     * @return Button* || nullptr
     */
    auto GetCollisionButton(float, float) -> Button* override;
};

#endif