//
// Created by david on 16/11/2025.
//

#include "../hpp/TextureManager.hpp"
#include "../../Utils/hpp/FileOpener.hpp"
#include "HerionDataStructureException.hpp"
#include "HerionFileException.hpp"
#include <expected>

TextureManager::TextureManager() {
    this->renderer = nullptr;
    textures.clear();
}

TextureManager::~TextureManager() {
    for (auto& [name, texture] : textures) {
        SDL_DestroyTexture(texture.GetTexture());
    }
}

auto TextureManager::SetRenderer(SDL_Renderer* new_renderer) -> void {
    this->renderer = new_renderer;
}

auto TextureManager::LoadTextures(const std::string& filepath) -> void {

    std::ifstream texture_file;

    try {
        FileOpener::OpenFileInput(texture_file, filepath);
    } catch (HerionException::File::FileException& ex) {
        ex.UpdateStackTrace(GET_CONTEXT());
        throw;
    }

    std::string texture_name;
    std::string texture_code;
    std::string line;

    while ((std::getline(texture_file, line))) {
        if (line.empty())
            continue;

        size_t pos = line.find(';');

        texture_name = line.substr(0, pos);
        texture_code = line.substr(pos + 1);

        codes.emplace(texture_code, texture_name);

        Texture texture;

        try {
            texture.CreateTexture(renderer, texture_name);
        } catch (HerionException::DataStructure::DataStructureNullException& d_ex) {
            d_ex.UpdateStackTrace(GET_CONTEXT());
            throw;
        } catch (HerionException::File::FileNotFoundException& f_ex) {
            f_ex.UpdateStackTrace(GET_CONTEXT());
            throw;
        }

        texture.SetCode(texture_code);

        if (texture.TextureCreated()) {
            textures.insert({texture_name, texture});
        }
    }

    return;
}

auto TextureManager::GetTextureByName(const std::string& texture_name) -> Texture* {

    if (!textures.contains(texture_name)) {
        THROW_DATASTRUCTURE_ENTRY_NOT_FOUND(texture_name);
    }

    return &textures.at(texture_name);
}

auto TextureManager::GetTextureByCode(const std::string& texture_code) -> Texture* {

    if (!codes.contains(texture_code)) {
        THROW_DATASTRUCTURE_ENTRY_NOT_FOUND(texture_code);
    }

    return &textures.at(codes.at(texture_code));
}

auto TextureManager::GetTextureCopyByName(const std::string& texture_name) -> Texture {
    if (!textures.contains(texture_name)) {
        THROW_DATASTRUCTURE_ENTRY_NOT_FOUND(texture_name);
    }

    return textures.at(texture_name);
}

auto TextureManager::GetTextureCopyByCode(const std::string& texture_code) -> Texture {
    if (!codes.contains(texture_code)) {
        THROW_DATASTRUCTURE_ENTRY_NOT_FOUND(texture_code);
    }

    return textures.at(codes.at(texture_code));
}