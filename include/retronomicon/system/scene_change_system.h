#pragma once

#include <memory>
#include "system.h"
#include "retronomicon/entity/entity.h"
#include "retronomicon/component/scene_change_component.h"
#include "retronomicon/engine/game_engine.h"

namespace retronomicon::system {
    using retronomicon::entity::Entity;
    using retronomicon::component::SceneChangeComponent;
    using retronomicon::engine::GameEngine;
    class SceneChangeSystem : public System {
    public:
        explicit SceneChangeSystem(std::shared_ptr<GameEngine> engine)
            : m_engine(engine) {}

        void update(float dt, std::weak_ptr<Entity> entity) override;

    private:
        std::weak_ptr<GameEngine> m_engine; // The engine owns the scenes, which own this system.
    };

} // namespace retronomicon::scene
