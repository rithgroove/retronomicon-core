#include "retronomicon/component/transform_component.h"
#include <iostream>
#include <memory>
namespace retronomicon::component{

    TransformComponent::TransformComponent()
        : m_x(0), m_y(0), m_rotation(0), m_scaleX(1.0f), m_scaleY(1.0f) {
        m_anchorX = 0.5;
        m_anchorY = 0.5;
    }
    void TransformComponent::start() {
        m_bound = getOwner()->getComponent<BoundComponent>();
    }

    TransformComponent::TransformComponent(float x, float y, float rotation, float scaleX, float scaleY)
        : m_x(x), m_y(y), m_rotation(rotation), m_scaleX(scaleX), m_scaleY(scaleY) {
        m_anchorX = 0.5;
        m_anchorY = 0.5;
    }

    void TransformComponent::setPosition(float newX, float newY) {
        m_x = newX;
        m_y = newY;
        m_anchorX = 0.5;
        m_anchorY = 0.5;
    }

    void TransformComponent::setAnchor(float anchorX,float anchorY){
        m_anchorX = anchorX;
        m_anchorY = anchorY;
    }

    void TransformComponent::setRotation(float angle) {
        m_rotation = angle;
    }

    void TransformComponent::setScale(float sX, float sY) {
        m_scaleX = sX;
        m_scaleY = sY;
    }

    float TransformComponent::getX() const { return m_x; }
    float TransformComponent::getY() const { return m_y; }

    Vec2 TransformComponent::getPosition() const{
        return Vec2{m_x,m_y};
    }

    Vec2 TransformComponent::getRenderPosition(bool first) const {
        // Start with our local position
        Vec2 worldPos = this->getPosition();

        if (!first && m_bound) {
            worldPos.x -= m_bound->getWidth() * m_anchorX;
            worldPos.y -= m_bound->getHeight() * m_anchorY;
        }

        auto entity = getOwner();
        while (entity && (entity = entity->getParent())) {
            if (auto transform = entity->getComponent<TransformComponent>()) {
                worldPos += transform->getRenderPosition(false);
                break;
            }
        }
        return worldPos;
    }
    float TransformComponent::getRotation() const { return m_rotation; }
    float TransformComponent::getScaleX() const { return m_scaleX; }
    float TransformComponent::getScaleY() const { return m_scaleY; }
    float TransformComponent::getAnchorX() const { return m_anchorX; }
    float TransformComponent::getAnchorY() const { return m_anchorY; }

} // namespace retronomicon
