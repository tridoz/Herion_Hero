#ifndef HERION_HERO_TEXTUREMANAGER_HPP
#define HERION_HERO_TEXTUREMANAGER_HPP

#include <SDL3/SDL.h>
#include <SDL3/SDL_image.h>
#include <SDL3/SDL_ttf.h>

#include <fstream>
#include <sstream>

#include <unordered_map>

#include "../../Utils/hpp/Logger.hpp"
#include "HerionDataStructureException.hpp"
#include "HerionFileException.hpp"
#include "Texture.hpp"

class TextureManager {

  private:
    SDL_Renderer* renderer;

    std::unordered_map<std::string, Texture> textures;
    std::unordered_map<std::string, std::string> codes;
    const std::string base_path = "../";

  public:
    /**
     * @brief Base constructor for TextureManager
     */
    TextureManager();

    /**
     * @brief Desctructor
     */
    ~TextureManager();

    /**
     * @brief Load textures from a given file
     *
     * @param filepath const std::string&
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto LoadTextures(const std::string&) -> void;

    /**
     * @brief Set the renderer to create the textures
     *
     * @param renderer SDL_Renderer*
     */
    auto SetRenderer(SDL_Renderer*) -> void;

    /**
     * @brief Get a texture by his name
     *
     * @param texture_name const std::string&
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     *
     * @return Texture*
     */
    auto GetTextureByName(const std::string&) -> Texture*;

    /**
     * @brief Get a texture by his code
     *
     * @param texture_name const std::string&
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     *
     * @return Texture*
     */
    auto GetTextureByCode(const std::string&) -> Texture*;

    /**
     * @brief Get the copy of a texture by his name
     *
     * @param texture_name const std::string&
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     *
     * @return Texture*
     */
    auto GetTextureCopyByName(const std::string&) -> Texture;

    /**
     * @brief Get the copy of a texture by his code
     *
     * @param texture_name const std::string&
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     *
     * @return Texture*
     */
    auto GetTextureCopyByCode(const std::string&) -> Texture;
};

#endif // HERION_HERO_TEXTUREMANAGER_HPP
