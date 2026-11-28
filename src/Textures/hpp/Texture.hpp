#ifndef HERION_HERO_TEXTURE_HPP
#define HERION_HERO_TEXTURE_HPP

#include <SDL3/SDL.h>
#include <SDL3/SDL_image.h>

#include <cmath>
#include <expected>
#include <iostream>

#include "../../Utils/hpp/Logger.hpp"
#include "HerionDataStructureException.hpp"
#include "HerionFileException.hpp"

class Texture {
  private:
    SDL_Texture* texture;
    SDL_Renderer* renderer;
    std::string texture_name;
    const std::string base_path = "../";
    bool texture_created;
    std::string code;

  public:
    /**
     * @brief Base constructor for Texture
     */
    Texture();

    /**
     * @brief Destructor
     */
    ~Texture();

    /**
     * @brief Create the texture
     *
     * @param renderer SDL_Renderer*
     * @param filepath const std::string&
     *
     * @throw HerionException::File::FileNotFound
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto CreateTexture(SDL_Renderer*, const std::string&) -> void;

    /**
     * @brief Return if a texture was created successfully
     *
     * @return bool
     */
    [[nodiscard]] auto TextureCreated() const -> bool;

    /**
     * @brief Get the texture name
     *
     * @return std::string
     */
    [[nodiscard]] auto GetTextureName() const -> std::string;

    /**
     * @brief Get the texture
     *
     * @return Texture*
     */
    [[nodiscard]] auto GetTexture() const -> SDL_Texture*;

    /**
     * @brief Set the texture code
     *
     * @param code const std::string&
     */
    auto SetCode(const std::string&) -> void;

    /**
     * @brief Get the texture code
     *
     * @return std::string
     */
    [[nodiscard]] auto GetCode() const -> std::string;

    auto operator=(const Texture& other) -> Texture&;
};

#endif // HERION_HERO_TEXTURE_HPP
