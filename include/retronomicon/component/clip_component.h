#pragma once

#include "retronomicon/component/component.h"
#include "retronomicon/component/transform_component.h"
#include "retronomicon/math/rect.h"

namespace retronomicon::component {

// Limits drawing of an entity and its children to an unrotated area. The
// entity's TransformComponent supplies the position, anchor, and scale.
class ClipComponent : public Component {
public:
    ClipComponent(float width, float height) : m_width(width), m_height(height) {}

    void setSize(float width, float height) { m_width = width; m_height = height; }

    math::Rect getArea() const {
        const auto transform = getOwner()->getComponent<TransformComponent>();
        if (!transform) return {0, 0, m_width, m_height};
        const auto position = transform->getRenderPosition();
        return {math::Point(position.x, position.y),
                math::Point(transform->getAnchorX(), transform->getAnchorY()),
                m_width * transform->getScaleX(), m_height * transform->getScaleY()};
    }

private:
    float m_width;
    float m_height;
};

} // namespace retronomicon::component
