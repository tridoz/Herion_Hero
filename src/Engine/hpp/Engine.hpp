#include "../../Concurrency/hpp/ThreadSpawner.hpp"
#include "../../Editor/hpp/ImageEditor.hpp"
#include "../../Entities/hpp/Player.hpp"
#include "../../Exceptions/hpp/HerionFileException.hpp"
#include "../../Sound/hpp/SoundBoard.hpp"
#include "../../Textures/hpp/TextureManager.hpp"
#include "../../UI/hpp/ButtonMenu.hpp"
#include "../../UI/hpp/Menu.hpp"
#include "../../UI/hpp/ScrollPaneMenu.hpp"
#include "../../UI/hpp/Window.hpp"
#include "../../Utils/hpp/ButtonsFunctions.hpp"
#include "../../Utils/hpp/InputProcessor.hpp"
#include "../../Utils/hpp/Logger.hpp"
#include "../../Utils/hpp/STRINGS.hpp"
#include "../../Utils/hpp/TimeMesure.hpp"
#include "../../WorldBuilding/hpp/EditorRoom.hpp"
#include "../../WorldBuilding/hpp/RoomManager.hpp"

class Engine {

  private:
    float deltaTime;

    Window* main_window;
    std::unordered_map<std::string, Window*> editors_windows;

    InputProcessor* processor;
    TextureManager* main_texture_manager;
    TextureManager* texture_selection_texture_manager;
    TextureManager* action_selection_texture_manager;
    TextureManager* entity_selection_texture_manager;
    RoomManager* game_room_manager;
    EditorRoom* editor_room;
    ImageEditor* img_editor;
    Player* player;

    ButtonMenu* main_menu;
    ButtonMenu* general_settings_menu;
    ButtonMenu* graphics_settings_menu;
    ButtonMenu* audio_settings_menu;
    ButtonMenu* pause_menu;
    ButtonMenu* editor_menu;
    ButtonMenu* action_selection_menu;

    ScrollPaneMenu* texture_selection_menu;
    ScrollPaneMenu* entity_selection_menu;

    /**
     * @brief Load all the menus configurations
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStrucutre::DataStructureEntryNotFoundException
     */
    auto LoadMenusConfigurations() -> void;

    /**
     * @brief Set menus dimensions
     */
    auto SetMenusDimensions() -> void;

    /**
     * @brief Load all textures for all texture managers
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStrucutre::DataStructureEntryNotFoundException
     */
    auto LoadTextureManagers() -> void;

    /**
     * @brief Initialize all the windows
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStrucutre::DataStructureEntryNotFoundException
     */
    auto InitWindows() -> void;

    /**
     * @brief Initialize all the texture managers
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStrucutre::DataStructureEntryNotFoundException
     */
    auto InitTextureManagers() -> void;

    /**
     * @brief Initialize the room manager
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStrucutre::DataStructureEntryNotFoundException
     */
    auto InitRoomManager() -> void;

    /**
     * @brief Initialize all the menus
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStrucutre::DataStructureEntryNotFoundException
     */
    auto InitMenus() -> void;

    /**
     * @brief Initialize the input processor
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStrucutre::DataStructureEntryNotFoundException
     */
    auto InitInputProcessor() -> void;

    /**
     * @brief Initialize the player
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStrucutre::DataStructureEntryNotFoundException
     */
    auto InitPlayer() -> void;

    /**
     * @brief Choose what to do based on game state
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStrucutre::DataStructureEntryNotFoundEx
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto CheckGameMode() -> void;

  public:
    Engine();
    ~Engine();

    enum class GameState : std::uint8_t {
        MAIN_MENU,
        GENERAL_SETTINGS_MENU,
        GRAPHICS_SETTINGS_MENU,
        AUDIO_SETTINGS_MENU,
        PAUSE_MENU,
        EDITOR_MENU,
        LEVEL_EDITOR,
        ANIMATION_EDITOR,
        MENU_EDITOR,
        IN_GAME,
        EXIT
    };
    static GameState state;
    static GameState previous_state;

    /**
     * @brief Set game state
     *
     * @param new_state GameState
     */
    static auto SetGameState(GameState) -> void;

    /**
     * @brief Get current game state
     *
     * @return GameState
     */
    static auto GetGameState() -> GameState;

    /**
     * @brief Get previous game state
     *
     * @return Game State
     */
    static auto GetPreviousState() -> GameState;

    /**
     * @brief Initialize all the engine
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStrucutre::DataStructureEntryNotFoundEx
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    auto Init() -> void;

    /**
     * @brief Start the engine
     *
     * @throw HerionException::File::FileException
     * @throw HerionException::DataStrucutre::DataStructureEntryNotFoundEx
     * @throw HerionException::DataStructure::DataStructureNullException
     */
    void Run();
};
