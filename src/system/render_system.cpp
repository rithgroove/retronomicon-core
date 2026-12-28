#include "retronomicon/system/render_system.h"
#include "retronomicon/component/renderable.h"
#include "retronomicon/entity/entity.h"

namespace retronomicon::system {

void RenderSystem::submit(const entity::Entity& entity, graphics::renderer::RenderingServer& server) {
    if (!entity.isVisible()) return;

    for (const auto& component : entity.getRenderables()) {
        if (component->isVisible()) component->submit(server);
    }
    for (const auto& child : entity.getChildren()) {
        submit(*child, server);
    }
}

} // namespace retronomicon::system
