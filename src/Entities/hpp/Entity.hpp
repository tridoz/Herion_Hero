#include "../../Utils/hpp/FileOpener.hpp"
#include "ECS.hpp"

#include <algorithm>
#include <typeindex>

class Entity {
  protected:
    std::unordered_map<std::type_index, ECS::Components::Component*> componentes;
    float delta_time;

  public:
    Entity();

    /**
     * @brief Add a component to the Entity
     *
     * @tparam T component type
     *
     * @param cmp ecs::Components::Component*
     */
    template <typename T> auto AddComponent(ECS::Components::Component* cmp) -> void {
        std::type_index index(typeid(T));
        if (this->componentes.contains(index))
            return;

        this->componentes.emplace(index, cmp);
    }

    /**
     * @brief Update a component of the Entity
     *
     * @tparam T component type
     *
     * @param cmp ecs::Components::Component*
     */
    template <typename T> auto UpdateComponent(ECS::Components::Component* cmp) -> void {
        std::type_index index(typeid(T));
        if (!this->componentes.contains(index))
            return;

        this->componentes[index] = cmp;
    }

    /**
     * @brief Get a component of the Entity
     *
     * @tparam T component type
     *
     * @return T*
     */
    template <typename T> auto GetComponent() -> T* {
        std::type_index index = typeid(T);
        if (this->componentes.contains(index))
            return static_cast<T*>(this->componentes.at(index));

        return nullptr;
    }

    /**
     * @brief Check if the entity has a component
     *
     * @tparam T component type
     *
     * @return bool
     */
    template <typename T> auto HasComponent() -> bool {
        std::type_index index(typeid(T));
        return this->componentes.contains(index);
    }

    virtual auto Draw() -> void;

    /**
     * @brief Update animation frame
     */
    auto UpdateFrame() -> void;

    /**
     * @brief Move the entity
     */
    auto Move() -> void;

    /**
     * @brief Resiste the entity
     *
     * @param size const ecs::Components::Vector2D&
     */
    auto Resize(const ECS::Components::Vector2D&) -> void;

    /**
     * @brief Resise the entity
     *
     * @param size float
     */
    auto Resize(const float) -> void;

    /**
     * @brief Set delta time for the entity updating
     *
     * @param delta_time float
     */
    auto SetDeltaTime(float) -> void;

    /**
     * @brief Get the delta time of the entity
     *
     * @return flaot
     */
    auto GetDeltaTime() const -> float;

    /**
     * @brief Load entity animation sprites from a given path
     *
     * @param filepath const std::string&
     *
     * @throw HerionException::File::FileException
     * @throw HerionExcetpion::DataStructure::DataStructureEntryNotFound
     */
    auto LoadSprites(const std::string&) -> void;
};
