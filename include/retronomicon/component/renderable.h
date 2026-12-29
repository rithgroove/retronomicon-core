#pragma once

#include "retronomicon/graphics/renderer/rendering_server.h"

namespace retronomicon::component {

using graphics::renderer::RenderingServer;

class Renderable {
public:
    virtual ~Renderable() = default;

    // Submit geometry for this frame. RenderSystem handles visibility.
    virtual void submit(RenderingServer& server) const = 0;

    bool isVisible() const { return m_isVisible; }
    void hide() { m_isVisible = false; }
    void show() { m_isVisible = true; }
    void setLayer(int layer) { m_layer = layer; }
    void setZIndex(int zIndex) { m_zIndex = zIndex; }

protected:
    void submitQuad(RenderingServer& server, const graphics::TexturePtr& texture,
                    const math::Rect& source, const math::Rect& destination,
                    float rotation, const graphics::Color& tint = graphics::Color::White(),
                    bool flipX = false) const {
        server.submit({texture, source, destination, tint, rotation, m_layer, m_zIndex,
                       std::nullopt, 0, flipX});
    }

private:
    bool m_isVisible = true;
    int m_layer = 0;
    int m_zIndex = 0;
};

} // namespace retronomicon::component
