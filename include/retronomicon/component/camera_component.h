#pragma once

#include "retronomicon/component/component.h"
#include "retronomicon/component/transform_component.h"
#include "retronomicon/graphics/renderer/camera.h"
#include "retronomicon/math/rect.h"

#include <stdexcept>

namespace retronomicon::component {

// Shows the world around its entity's position. A scene can hold several
// cameras. Every enabled camera on a visible entity draws the world once.
class CameraComponent : public Component {
public:
    void setEnabled(bool enabled) { m_enabled = enabled; }
    bool isEnabled() const { return m_enabled; }

    void setZoom(float zoom) {
        if (!(zoom > 0)) throw std::invalid_argument("Camera zoom must be positive");
        m_zoom = zoom;
    }
    float getZoom() const { return m_zoom; }

    // Cameras with a higher order draw over lower ones.
    void setOrder(int order) { m_order = order; }
    int getOrder() const { return m_order; }

    // The part of the drawing area to use, as fractions from the top left.
    void setViewport(float x, float y, float width, float height) {
        m_viewport = math::Rect(x, y, width, height);
    }

    math::Rect getArea(const math::Vec2& drawingSize) const {
        return {m_viewport.getX() * drawingSize.x, m_viewport.getY() * drawingSize.y,
                m_viewport.getWidth() * drawingSize.x, m_viewport.getHeight() * drawingSize.y};
    }

    graphics::renderer::Camera getCamera() const {
        const auto transform = getOwner()->getComponent<TransformComponent>();
        return {transform ? transform->getRenderPosition() : math::Vec2(), m_zoom, {0.5f, 0.5f}};
    }

    // Convert drawing units, such as a converted mouse position, to world units.
    math::Vec2 toWorld(const math::Vec2& point, const math::Vec2& drawingSize) const {
        const auto area = getArea(drawingSize);
        return getCamera().toWorld({point.x - area.getX(), point.y - area.getY()},
                                   {area.getWidth(), area.getHeight()});
    }

private:
    math::Rect m_viewport{0, 0, 1, 1};
    float m_zoom = 1.0f;
    int m_order = 0;
    bool m_enabled = true;
};

} // namespace retronomicon::component
