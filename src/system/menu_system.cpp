#include "retronomicon/system/menu_system.h"

#include "retronomicon/component/menu_list_component.h"

namespace retronomicon::system {

    void MenuSystem::update(float dt, std::weak_ptr<Entity> entity) {
        const auto e = entity.lock();
        if (!m_inputState || !e || !e->isVisible()) return;

        // Read the children first. A menu opened by this press must not also react to it.
        const auto children = e->getChildren();
        if (const auto menu = e->getComponent<component::MenuListComponent>()) {
            if (m_inputState->wasActionJustPressed("up")) menu->selectPrevious();
            if (m_inputState->wasActionJustPressed("down")) menu->selectNext();
            if (m_inputState->wasActionJustPressed("confirm")) menu->choose();
        }
        for (const auto& child : children) update(dt, child);
    }

} // namespace retronomicon::system
