
#include "../../Exceptions/hpp/HerionFileException.hpp"
#include "../../Textures/hpp/TextureManager.hpp"
#include "Renderable.hpp"

class Font {
  private:
    static TextureManager* texture_manager;

    /**
     * @brief GIven a character check if it is a supported special character
     *
     * @param c char character 
     *
     * @return bool
     */
    static auto isspecial(char) -> bool;

    /**
     * @brief Given a supported special characters it returns the name of it
     *
     * @param c char 
     *
     * @return std::string
     */
    static auto GetNameOfSpecialChar(char) -> std::string;

  public:
    struct FontOptions {
        float texture_size_file;
        float texture_size_directory;
        float diff;
        float scale;
        int depth;
        int previous_element_already_drawn;
    };

    /**
     * @brief Create the text ready to be renderer
     *
     * @param text const std::string& 
     * @param opts struct FontOptions 
     *
     * @return std::vector<Renderable*>
     */
    static auto CreateText(const std::string&, struct FontOptions) -> std::vector<Renderable*>;

    /**
     * @brief Create a FRect for the directory icon
     *
     * @param opts struct FontOptions 
     *
     * @return SDL_FRect
     */
    static auto CreateFRect(struct FontOptions) -> SDL_FRect;

    /**
     * @brief Create a FRect for the directory icon but shifted
     *
     * @param opts struct FontOptions 
     * @param shift int 
     *
     * @return SDL_FRect
     */
    static auto CreateFRectShift(struct FontOptions, int) -> SDL_FRect;

    /**
     * @brief Set the texture manager for the font creations
     */
    static auto SetTextureManager(TextureManager*) -> void;
};