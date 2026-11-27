//
// Created by david on 23/11/2025.
//

#ifndef HERION_HERO_JSONPARSERER_HPP
#define HERION_HERO_JSONPARSERER_HPP

#include "../../../headers_only_dependencies/json.hpp"
#include "../../Exceptions/hpp/HerionFileException.hpp"
#include "FileOpener.hpp"

#include <fstream>
#include <string>

#include "Logger.hpp"
#include "STRINGS.hpp"

namespace JSONParser {

    namespace audio {
        inline const std::string json_audio_file_path = Strings::Settings::Paths::json_audio_settings_file_path;
        inline bool changed = false;

        /**
         * @brief Set master volume
         *
         * @param volume int
         *
         * @throw HerionException::File::FileException
         */
        auto SetMasterVolume(int) -> void;

        /**
         * @brief Increase master volume
         *
         * @throw HerionException::File::FileException
         */
        auto IncreaseMasterVolume() -> void;

        /**
         * @brief Decrease master volume
         *
         * @throw HerionException::File::FileException
         */
        auto DecreaseMasterVolume() -> void;

        /**
         * @brief Set music volume
         *
         * @param volume int
         *
         * @throw HerionException::File::FileException
         */
        auto SetMusicVolume(int) -> void;

        /**
         * @brief Increase music volume
         *
         * @throw HerionException::File::FileException
         */
        auto IncreaseMusicVolume() -> void;

        /**
         * @brief Decrease music volume
         *
         * @throw HerionException::File::FileException
         */
        auto DecreaseMusicVolume() -> void;

        /**
         * @brief Set sound effects volume
         *
         * @param volume int
         *
         * @throw HerionException::File::FileException
         */
        auto SetSFXVolume(int) -> void;

        /**
         * @brief Increase sound effects volume
         *
         * @throw HerionException::File::FileException
         */
        auto IncreaseSFXVolume() -> void;

        /**
         * @brief Decrease sound effects volume
         *
         * @throw HerionException::File::FileException
         */
        auto DecreaseSFXVolume() -> void;

        /**
         * @brief Toggle mute state
         *
         * @throw HerionException::File::FileException
         */
        auto ToggleMute() -> void;

        /**
         * @brief Get master volume
         *
         * @throw HerionException::File::FileException
         *
         * @return float
         */
        auto GetMasterVolume() -> float;

        /**
         * @brief Get music volume
         *
         * @throw HerionException::File::FileException
         *
         * @return float
         */
        auto GetMusicVolume() -> float;

        /**
         * @brief Get sound effects volume
         *
         * @throw HerionException::File::FileException
         *
         * @return float
         */
        auto GetSFXVolume() -> float;

        /**
         * @brief Get if something changed in the audio options
         *
         * @throw HerionException::File::FileException
         *
         * @return bool
         */
        auto Changed() -> bool;

        /**
         * @brief Tell that the changes were successfully appllied
         *
         * @throw HerionException::File::FileException
         */
        auto ChangesApplied() -> void;
    } // namespace audio

    namespace controls {}

    namespace gameplay {}

    namespace graphics {

        static inline const std::vector<int> allowedFPS = {10, 15, 20, 30, 45, 60, 120, 180, 240, 360, 500};
        inline const std::string json_graphics_file_path = Strings::Settings::Paths::json_graphics_settings_file_path;
        inline bool changed = false;

        inline const std::vector<std::pair<int, int>> resolutions{
            {640, 360}, {854, 480}, {960, 540}, {1280, 720}, {1600, 900}, {1920, 1080}, {2560, 1440}, {3840, 2160}
        };
        inline const std::vector<float> texture_scales{0.333, 0.375, 0.5, 0.625, 0.75, 1.0, 1.5, 2.0};

        /**
         * @brief Increase the resolutions
         *
         * @throw HerionException::File::FileException
         */
        auto IncreaseResolution() -> void;

        /**
         * @brief Descrease the resolution
         *
         * @throw HerionException::File::FileException
         */
        auto DecreaseResolution() -> void;

        /**
         * @brief Get the width of the current resolution
         *
         * @throw HerionException::File::FileException
         *
         * @return int
         */
        auto GetWidth() -> int;

        /**
         * @brief Get the height of the current resolution
         *
         * @throw HerionException::File::FileException
         *
         * @return int
         */
        auto GetHeight() -> int;

        /**
         * @brief Increase FPS limit
         *
         * @throw HerionException::File::FileException
         */
        auto IncreaseFPSLimit() -> void;

        /**
         * @brief Decrease FPS limit
         *
         * @throw HerionException::File::FileException
         */
        auto DecreaseFPSLimit() -> void;

        /**
         * @brief Get if something changed in the graphics options
         *
         * @throw HerionException::File::FileException
         *
         * @return bool
         */
        auto Changed() -> bool;

        /**
         * @brief Tell that the changes were successfully appllied
         *
         * @throw HerionException::File::FileException
         */
        auto ChangesApplied() -> void;

        /**
         * @brief Get scale
         *
         * @throw HerionException::File::FileException
         *
         * @return float
         */
        auto GetScale() -> float;

        /**
         * @brief Get frame rate
         *
         * @throw HerionException::File::FileException
         *
         * @return int
         */
        auto GetFrameRate() -> int;

    } // namespace graphics

    namespace ui {}

    namespace menu_configuration {
        inline nlohmann::json config_file;
        inline std::string config_file_path;

        struct RowElementFields {
            std::string type;
            std::string id;

            std::optional<std::string> text;
            std::optional<std::string> action;
            std::optional<std::string> value_to_set;
            std::optional<std::string> return_value;
            std::optional<float> max_value;
            std::optional<float> min_value;
            std::optional<float> step;
            std::optional<float> length;
            std::optional<float> slider_bar_offset;
        };

        /**
         * @brief Set the path to the .json config file
         *
         * @param path const std::string&
         *
         * @throw HerionException::File::FileException
         */
        auto SetConfigFile(const std::string&) -> void;

        /**
         * @brief Get background image path
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return std::string
         */
        auto GetBackgroundImagePath() -> std::string;

        /**
         * @brief Get the menu type
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return std::string
         */
        auto GetMenuType() -> std::string;

        /**
         * @brief Return the button style
         *
         * @throw HerionException::File::FileMalforme
         *
         * @return std::string
         */
        auto GetButtonStyle() -> std::string;

        /**
         * @brief Get font style
         *
         * @throw HerionException::File::FileMalforme
         *
         * @return Description
         */
        auto GetFontStyle() -> std::string;

        /**
         * @brief Get the char width
         *
         * @throw HerionException::File::FileMalforme
         *
         * @return float
         */
        auto GetCharWidth() -> float;

        /**
         * @brief Get the command to execute
         *
         * @throw HerionException::File::FileMalforme
         *
         * @return std::string
         */
        auto GetCmd() -> std::string;
        /**
         * @brief Get the directory texture size
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return int
         */
        auto GetDirectoryTextureSize() -> int;

        /**
         * @brief Get the file texture size
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return int
         */
        auto GetFileTextureSize() -> int;

        /**
         * @brief Get the starting Y coordinate
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return float
         */
        auto GetStartY() -> float;

        /**
         * @brief Get the vertical offset between buttons
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return float
         */
        auto GetButtonYOffset() -> float;

        /**
         * @brief Get the center piece offset
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return float
         */
        auto GetCenterPieceOffset() -> float;

        /**
         * @brief Get the number of rows
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return int
         */
        auto GetNumRows() -> int;

        /**
         * @brief Get the starting X coordinate of a row
         *
         * @param row_index Index of the row
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return int
         */
        auto GetRowStartingX(int) -> int;

        /**
         * @brief Get the horizontal offset between buttons in a row
         *
         * @param row_index Index of the row
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return int
         */
        auto GetRowButtonXOffset(int) -> int;

        /**
         * @brief Get the number of elements in a row
         *
         * @param row_index Index of the row
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return int
         */
        auto GetRowNumElements(int) -> int;

        /**
         * @brief Get the fields of a row element
         *
         * @param row_index Index of the row
         * @param element_index Index of the element within the row
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return RowElementFields
         */
        auto GetRowElementFields(int, int) -> RowElementFields;

    } // namespace menu_configuration

    namespace animations {
        inline nlohmann::json animation_file;
        inline std::string animation_file_path;
        struct AnimationElementsFields {
            std::string path;
            std::string name;
            int frame_number;
            int frame_to_load;
        };

        /**
         * @brief Set the path to the .json config file
         *
         * @param path const std::string&
         *
         * @throw HerionException::File::FileException
         */
        auto SetConfigFile(const std::string&) -> void;

        /**
         * @brief Get the number of animations
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return int
         */
        auto GetAnimationNumbers() -> int;

        /**
         * @brief Get animation elements
         *
         * @throw HerionException::File::FileMalformed
         *
         * @return AnimationElementsFields
         */
        auto GetAnimationElementsFields(int) -> AnimationElementsFields;
    } // namespace animations

    namespace entities {

        struct EntityStats {
            int hp;
            int mana;
            int stamina;

            [[nodiscard]] auto ToString() const -> std::string {
                return "{\n"
                       "  hp: " +
                       std::to_string(hp) + "\n" + "  mana: " + std::to_string(mana) + "\n" +
                       "  stamina: " + std::to_string(stamina) +
                       "\n"
                       "}";
            }
        };

        struct EntityCoordinates {
            float x;
            float y;

            [[nodiscard]] auto ToString() const -> std::string {
                return "{\n"
                       "  x: " +
                       std::to_string(x) + "\n" + "  y: " + std::to_string(y) +
                       "\n"
                       "}";
            }
        };

        struct EntityPosition {
            std::string plane;
            EntityCoordinates coordinates;

            [[nodiscard]] auto ToString() const -> std::string {
                return "{\n"
                       "  plane: " +
                       plane +
                       "\n"
                       "  coordinates: " +
                       coordinates.ToString() +
                       "\n"
                       "}";
            }
        };

        struct EntityProperties {
            std::string type;
            std::string animations_file_path;
            std::optional<EntityStats> stats;
            std::optional<EntityPosition> position;

            [[nodiscard]] auto ToString() const -> std::string {
                std::string result = "EntityProperties {\n"
                                     "  type: " +
                                     type +
                                     "\n"
                                     "  animations_file_path: " +
                                     animations_file_path + "\n";

                if (stats.has_value()) {
                    result += "  stats: " + stats->ToString() + "\n";
                } else {
                    result += "  stats: null\n";
                }

                if (position.has_value()) {
                    result += "  position: " + position->ToString() + "\n";
                } else {
                    result += "  position: null\n";
                }

                result += "}";

                return result;
            }
        };

        /**
         * @brief Get entity properties
         *
         * @param path const std::string&
         *
         * @throw HerionException::File::FileException
         *
         * @return std::vector<struct JSONParser::entities::Entityproperties>
         */
        [[nodiscard]] auto GetEntityProperties(const std::string&) -> std::vector<struct EntityProperties>;

        /**
         * @brief Get the entity texture filepath
         *
         * @param filename const std::string&
         * @param entity_name const std::string&
         *
         * @throw HerionException::File::FileException
         *
         * @return string
         */
        [[nodiscard]] auto GetEntitiTextureFilePath(const std::string&, const std::string&) -> std::string;

        /**
         * @brief Get entity limit
         *
         * @param filename const std::string&
         * @param entity_name const std::string&
         *
         * @return int
         */
        [[nodiscard]] auto GetEntityLimit(const std::string&, const std::string&) -> int;
    } // namespace entities

} // namespace JSONParser

#endif // HERION_HERO_JSONPARSERER_HPP
