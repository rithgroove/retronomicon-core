#include "retronomicon/system/scene_change_system.h"// or wherever Engine is defined

namespace retronomicon::system{
    void SceneChangeSystem::update(float dt, std::weak_ptr<Entity> entity) {
        if (auto e = entity.lock()) {
            auto sceneChange = e->getComponent<SceneChangeComponent>();
            if (sceneChange && sceneChange->isTriggered()) {
                sceneChange->resetTrigger();
                // The engine changes scenes after this update finishes.
                if (auto engine = m_engine.lock()) {
                    engine->changeScene(sceneChange->getNextScene());
                }
            }

            // Recurse through children
            for (auto& child : e->getChildren()) {
                update(dt, child);
            }
        }
    }

}
