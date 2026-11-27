//
// Created by tridoz on 20/05/26.
//

#include "../hpp/ScrollPaneMenu.hpp"
#include "HerionDataStructureException.hpp"
#include "HerionFileException.hpp"
#include "Renderable.hpp"

auto ScrollPaneMenu::LoadConfiguration(const std::string& cfg_json_filepath) -> void {

    this->filepath = cfg_json_filepath;

    try {
        JSONParser::menu_configuration::SetConfigFile(cfg_json_filepath);
    } catch (HerionException::File::FileException& ex) {
        ex.UpdateStackTrace(GET_CONTEXT());
        throw;
    }

    std::string cmd;

    this->background_filepath = JSONParser::menu_configuration::GetBackgroundImagePath();

    try {
        this->background = this->texture_manager->GetTextureByName(this->background_filepath);
    } catch (HerionException::DataStructure::DataStructureEntryNotFoundExpection& d_ex) {
        d_ex.UpdateStackTrace(GET_CONTEXT());
        throw;
    }

    auto w = static_cast<float>(JSONParser::graphics::GetWidth());
    auto h = static_cast<float>(JSONParser::graphics::GetHeight());

    this->background_rect = {.x = 0, .y = 0, .w = w, .h = h};

    try {
        this->scale = JSONParser::graphics::GetScale();
        cmd = JSONParser::menu_configuration::GetCmd();
    } catch (HerionException::File::FileMalformedException& ex) {
        ex.UpdateStackTrace(GET_CONTEXT());
        throw;
    }

    if (cmd == "select_all_directory") {
        try {
            std::string base_directory = "Assets/WorldBuilding/";
            CreateSubDirectories(this->directory, base_directory, 0);
            this->buttons.clear();
            this->texts.clear();
            CreateButtonsAndTexts(this->directory);
        } catch (HerionException::DataStructure::DataStructureEntryNotFoundExpection& d_ex) {
            d_ex.UpdateStackTrace(GET_CONTEXT());
            throw;
        }
    } else if (cmd == "select_all_entities") {
        try {
            std::string base_directory = "src_game/Entities/cpp/";
            CreateSubDirectories(this->directory, base_directory, 0);
            this->button_style.clear();
            this->texts.clear();
            CreateButtonsAndTexts(this->directory);
        } catch (HerionException::DataStructure::DataStructureEntryNotFoundExpection& d_ex) {
            d_ex.UpdateStackTrace(GET_CONTEXT());
            throw;
        }
    }
}

auto ScrollPaneMenu::CheckCollision(const std::vector<SDL_FRect>& buttons, float x, float y) -> bool {
    for (const SDL_FRect& button : buttons) {
        if (x >= button.x && x <= button.x + button.w && y >= button.y + mouse_offset &&
            y <= button.y + mouse_offset + button.h) {
            return true;
        }
    }
    return false;
}

auto ScrollPaneMenu::GetCollisionButton(float x, float y) -> Button* {
    for (const auto& [id, btn] : this->buttons) {
        if (CheckCollision(btn->GetRects(), x, y)) {
            return btn;
        }
    }

    return nullptr;
}

auto ScrollPaneMenu::Draw(SDL_Renderer* renderer) const -> void {

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_RenderTexture(renderer, background->GetTexture(), nullptr, &background_rect);

    try {
        for (const auto& [id, button] : buttons) {
            button->DrawWithOffset(renderer, mouse_offset, 0);
        }
    } catch (HerionException::DataStructure::DataStructureNullException& d_ex) {
        d_ex.UpdateStackTrace(GET_CONTEXT());
        throw;
    }

    try {
        for (const auto& [id, text] : texts) {
            text->DrawWithOffset(renderer, mouse_offset, 0);
        }
    } catch (HerionException::DataStructure::DataStructureNullException& d_ex) {
        d_ex.UpdateStackTrace(GET_CONTEXT());
        throw;
    }
}

auto ScrollPaneMenu::CreateButtonsAndTexts(Directory*& dir) -> void {

    struct Font::FontOptions opt = {};
    Font::SetTextureManager(this->texture_manager);

    opt.texture_size_file = static_cast<float>(JSONParser::menu_configuration::GetFileTextureSize());
    opt.texture_size_directory = static_cast<float>(JSONParser::menu_configuration::GetDirectoryTextureSize());
    opt.diff = opt.texture_size_directory - opt.texture_size_file;
    opt.scale = scale;

    if (dir->SubDirectory.size() == 0) {

        for (auto& [name, path, texture] : dir->Files) {

            opt.depth = dir->depth;
            opt.previous_element_already_drawn = static_cast<int>(texts.size() + buttons.size());

            std::vector<Renderable*> renderables;

            renderables.emplace_back(new Renderable(texture, new SDL_FRect{Font::CreateFRect(opt)}));

            std::vector<Renderable*> text = {};
            try {
                text = Font::CreateText(name, opt);
            } catch (HerionException::DataStructure::DataStructureEntryNotFoundExpection& d_ex) {
                d_ex.UpdateStackTrace(GET_CONTEXT());
                throw;
            }

            renderables.insert(renderables.end(), text.begin(), text.end());

            Button* btn = new Button();
            btn->SetText(path);

            btn->SetOnClickReturn([btn]() { return btn->GetText(); });

            btn->SetRenderables(renderables);
            buttons.emplace(path, btn);
        }
        return;
    }

    for (auto& [name, dir] : dir->SubDirectory) {

        opt.depth = dir->depth;
        const std::string path = dir->path;
        opt.previous_element_already_drawn = static_cast<int>(texts.size() + buttons.size());

        std::vector<Renderable*> renderables;

        Texture* folder_txt;

        try {
            folder_txt = texture_manager->GetTextureByName("Assets/Ui/Editor/Folder.png");
        } catch (HerionException::DataStructure::DataStructureEntryNotFoundExpection& d_ex) {
            d_ex.UpdateStackTrace(GET_CONTEXT());
            throw;
        }

        renderables.emplace_back(new Renderable(folder_txt, new SDL_FRect{Font::CreateFRect(opt)}));

        // DRAWING

        std::vector<Renderable*> text = {};

        try {
            text = Font::CreateText(name, opt);
        } catch (HerionException::DataStructure::DataStructureEntryNotFoundExpection& d_ex) {
            d_ex.UpdateStackTrace(GET_CONTEXT());
            throw;
        }

        renderables.insert(renderables.end(), text.begin(), text.end());
        Text* txt = new Text();
        txt->SetRenderables(renderables);
        texts.emplace(path, txt);

        try {
            CreateButtonsAndTexts(dir);
        } catch (HerionException::DataStructure::DataStructureEntryNotFoundExpection& d_ex) {
            d_ex.UpdateStackTrace(GET_CONTEXT());
            throw;
        }
    }
}

auto ScrollPaneMenu::CreateSubDirectories(Directory*& directory, const std::string& base_directory, int depth) -> void {

    std::vector<std::string> cmd_output = CMD::get_files_and_directories_names(base_directory);

    if (directory == nullptr) {
        directory = new Directory(depth, {}, {});
    }

    if (cmd_output.size() == 0) {
        return;
    }

    for (const auto& output_line : cmd_output) {

        if (!output_line.contains(".png") && !output_line.contains(".txt") && !output_line.contains(".cpp")) {

            Directory* dir = new Directory(depth + 1, {}, {}, {});

            directory->SubDirectory.emplace(output_line, dir);

            dir->path = base_directory + output_line + "/";

            try {
                CreateSubDirectories(dir, base_directory + output_line + "/", depth + 1);
            } catch (HerionException::DataStructure::DataStructureEntryNotFoundExpection& d_ex) {
                d_ex.UpdateStackTrace(GET_CONTEXT());
                throw;
            }

        } else if (output_line.contains(".png")) {

            const std::string file_name = base_directory + output_line;

            try {
                directory->Files.emplace_back(
                    output_line, file_name, this->texture_manager->GetTextureByName(file_name)
                );
            } catch (HerionException::DataStructure::DataStructureEntryNotFoundExpection& d_ex) {
                d_ex.UpdateStackTrace(GET_CONTEXT());
                throw;
            }

        } else if (output_line.contains(".cpp")) {

            auto* txt = new Texture();

            directory->Files.emplace_back(output_line, base_directory + output_line, txt);
        }
    }
}
