#pragma once

#include "retronomicon/entity/entity.h"
#include "retronomicon/graphics/renderer/rendering_server.h"
#include <memory>

namespace retronomicon::manager {

using graphics::renderer::IRenderer;

// Keep the engine's clear/render/show lifecycle while deferring draws until show().
class RenderManager {
public:
    explicit RenderManager(std::shared_ptr<IRenderer> renderer);
    virtual ~RenderManager() = default;

    void clear();
    virtual void render(std::weak_ptr<entity::Entity> root);
    void show();

    std::shared_ptr<IRenderer> getRenderer() const { return m_renderer; }

    // Logical size, mouse conversion, and frame statistics. Null without a renderer.
    graphics::renderer::RenderingServer* getRenderingServer() const { return m_server.get(); }

private:
    std::shared_ptr<IRenderer> m_renderer;
    std::unique_ptr<graphics::renderer::RenderingServer> m_server;
};

} // namespace retronomicon::manager
