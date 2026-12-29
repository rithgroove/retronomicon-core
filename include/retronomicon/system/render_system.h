#pragma once

namespace retronomicon::entity { class Entity; }
namespace retronomicon::graphics::renderer { class RenderingServer; }

namespace retronomicon::system {

// Rendering runs after scene updates and shares one queue across the tree.
class RenderSystem {
public:
    // Submit a tree into the server's current view. Cameras are ignored.
    static void submit(const entity::Entity& entity, graphics::renderer::RenderingServer& server);

    // Submit the world through each enabled camera, then UI in screen space.
    // Without a camera, the world uses the server's current view.
    static void submitScene(const entity::Entity& root, graphics::renderer::RenderingServer& server);
};

} // namespace retronomicon::system
