#ifndef HERION_HERO_PLAYER_HPP
#define HERION_HERO_PLAYER_HPP

#include <unordered_map>

#include "../../Exceptions/hpp/HerionFileException.hpp"
#include "../../Utils/hpp/Animation.hpp"
#include "../../Utils/hpp/FileOpener.hpp"
#include "../../Utils/hpp/JSONParser.hpp"
#include "Entity.hpp"

#include "../../Utils/hpp/Logger.hpp"

class TextureManager;

class Player : public Entity {

  public:
    /**
     * @brief Base constructor for Player
     */
    Player();

    /**
     * @brief Desructor
     */
    ~Player();

    /**
     * @brief Draw the player
     */
    auto Draw() -> void override;

    /**
     * @brief Set the texture manager
     *
     * @param texture_manager* TextureManager*
     */
    auto SetTextureManager(TextureManager*) -> void;

  private:
    TextureManager* texture_manager;
};

#endif // HERION_HERO_PLAYER_HPP
