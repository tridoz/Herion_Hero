//
// Created by tridoz on 20/05/26.
//

#ifndef HERION_HERO_EDITORROOM_HPP
#define HERION_HERO_EDITORROOM_HPP

#include "../../UI/hpp/Button.hpp"
#include "../../Utils/hpp/JSONParser.hpp"
#include "BackgroundElement.hpp"
#include "ForegroundElement.hpp"
#include "Room.hpp"
#include <unordered_map>

class EditorRoom : public Room {
  private:
    Texture* current_editor_texture;

    bool draw_axis;
    bool draw_hitboxes;

    std::vector<std::vector<bool>> hitboxes;
    std::unordered_map<std::string, std::vector<Button*>> buttons;

    std::string action;
    std::string current_entity_to_set;

    std::vector<std::string> base_plan_output_file;
    std::vector<std::string> foreground_output_file;
    std::vector<std::string> background_output_file;
    std::vector<std::string> hitboxes_output_file;

    std::vector<ForegroundElement*> foreground_elements;
    std::vector<BackgroundElement*> background_elements;

  public:
    /**
     * @brief Base constructor for EditorRoom
     */
    EditorRoom();

    /**
     * @brief Destructor
     */
    ~EditorRoom();

    /**
     * @brief Draw the axis (grid)
     *
     * @param renderer SDL_Renderer*
     */
    auto DrawAxis(SDL_Renderer*) const -> void;

    /**
     * @brief Draw the hitboxes
     *
     * @param renderer SDL_Renderer*
     */
    auto DrawHitboxes(SDL_Renderer*) const -> void;

    /**
     * @brief Set the current texture to draw
     *
     * @param texture Texture*
     */
    auto SetCurrentEditorTexture(Texture*) -> void;

    /**
     * @brief Return the current texture to draw
     *
     * @return Texture*
     */
    auto GetCurrentEditorTexture() -> Texture*;

    /**
     * @brief Appen to file the current row for the edited map scheme
     *
     * @param row const std::string&
     * @param all_rows std::vector<std::string>&
     */
    auto AppendToFile(const std::string&, std::vector<std::string>&) -> void;

    /**
     * @brief Write the new map configuration
     *
     * @throw HerionException::File::FileException
     */
    auto SaveNewEditConfiguration() -> void;

    /**
     * @brief Toggle the drawing of axis
     */
    auto ToggleAxis() -> void;

    /**
     * @brief Return if the axis should be drawn
     *
     * @return bool
     */
    auto ShouldDrawAxis() const -> bool;

    /**
     * @brief Toggle the drawing of hitboxes
     */
    auto ToggleHitboxes() -> void;

    /**
     * @brief Return if the hitboxes should be drawn
     *
     * @return bool
     */
    auto ShouldDrawHitboxes() const -> bool;

    /**
     * @brief Set the current editing action to perform
     *
     * @param action const std::string& action
     */
    auto SetAction(const std::string&) -> void;

    /**
     * @brief Return the current action to perform
     *
     * @return std::string
     */
    auto GetAction() const -> std::string;

    /**
     * @brief Set the current entity to place
     *
     * @param entity_name const std::string&
     */
    auto SetCurrentEntityToSet(const std::string&) -> void;

    /**
     * @brief Get the current entity selected for placing
     *
     * @return std::string
     */
    auto GetCurrentEntity() const -> std::string;

    /**
     * @brief Add a clickable button for editing porpuses (entity dragging)
     *
     * @param btn Button*
     * @param entity_name std::string
     */
    auto AddButton(Button*, std::string) -> void;

    /**
     * @brief Get how many entity of a certain types are placed in a room
     *
     * @return int
     */
    auto GetEntitiCount(const std::string&) const -> int;

    /**
     * @brief Generate the hitboxes vector to edit it later
     */
    auto SetHitboxes() -> void;

    /**
     * @brief Update the clicked tile's hitbox
     *
     * @param mouse_x int
     * @param mouse_y int
     */
    auto UpdateHitbox(int, int) -> void;

    /**
     * @brief Draw the editor room
     *
     * @param renderer SDL_Renderer*
     *
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto Draw(SDL_Renderer*) -> void;

    /**
     * @brief unimplmeneted
     */
    auto GetBasePlaneVector() -> std::vector<std::string>&;

    /**
     * @brief unimplmeneted
     */
    auto GetForegroundVector() -> std::vector<std::string>&;

    /**
     * @brief unimplmeneted
     */
    auto GetBackgroundVector() -> std::vector<std::string>&;
};

#define SDL_FRECT_TOSTRING(rect)                                                                                       \
    (std::to_string((rect).x) + ";" + std::to_string((rect).y) + ";" + std::to_string((rect).w) + ";" +                \
     std::to_string((rect).h))

#endif // HERION_HERO_EDITORROOM_HPP
