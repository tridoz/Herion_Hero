//
// Created by tridoz on 20/05/26.
//

#ifndef HERION_HERO_BUTTONMENU_HPP
#define HERION_HERO_BUTTONMENU_HPP

#include "../../ParserCML/hpp/AST.hpp"
#include "../../ParserCML/hpp/Lexer.hpp"
#include "../../ParserCML/hpp/Parser.hpp"
#include "Menu.hpp"

class ButtonMenu : public Menu {

  private:
    float start_y;
    float button_y_offset;
    float center_piece_offset;

    /**
     * @brief Build the row made by components
     *
     * @param cmp CMLComponent
     * @param params std::vector<CMLParameter>
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     */
    auto BuildRow(CMLComponent, std::vector<CMLParameter>) -> void;

    /**
     * @brief Create one component for the row
     *
     * @param cmp CMLComponent
     * @param params std::vector<CMLParameter>
     *
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     */
    auto BuildComponent(CMLComponent, std::vector<CMLParameter>) -> void;

  public:
    /**
     * @brief Default constructur
     */
    ButtonMenu();

    /**
     * @brief Deconstrucutor for ButtonMenu
     */
    ~ButtonMenu();

    /**
     * @brief Load the menu configuration
     *
     * @details Load the menu configuration from a given .json file
     *
     * @param path const std::string&
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     */
    auto LoadConfiguration(const std::string&) -> void override;

    /**
     * @brief Load the menu configuration of the menu
     *
     * @details Load the menu configuration from a given .cml file (custom format)
     *
     * @param path const std::string&
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStructure::DataStructureEntryNotFoundException
     */
    auto LoadConfigurationCML(const std::string&) -> void;

    /**
     * @brief Get the button that is being clicked
     *
     * @param mouse_x float
     * @param mouse_y float
     *
     * @return Button* || nullptr
     */
    auto GetCollisionButton(float, float) -> Button* override;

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
     * @brief Get the slider selector if the mouse clicks on it
     *
     * @details Check if the mouse position it's inside the slider_button_rect
     *
     * @param mouse_x float
     * @param mouse_y float
     *
     * @return bool
     */
    auto GetSliderSelector(float, float) -> SliderSelector*;

    /**
     * @brief Draw the menu
     *
     * @details Draw the menu on the given renderer
     *
     * @param renderer SDL_Renderer*
     *
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto Draw(SDL_Renderer*) const -> void override;
};

#endif // HERION_HERO_BUTTONMENU_HPP
