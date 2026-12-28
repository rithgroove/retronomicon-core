#pragma once

namespace retronomicon::entity { class Entity; }
namespace retronomicon::graphics::renderer { class RenderingServer; }

namespace retronomicon::system {

// Rendering runs after scene updates and shares one queue across the tree.
class RenderSystem {
public:
    static void submit(const entity::Entity& entity, graphics::renderer::RenderingServer& server);
};

} // namespace retronomicon::system
