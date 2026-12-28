#include "retronomicon/component/sprite_component.h"
#include "retronomicon/entity/entity.h"
#include "retronomicon/component/transform_component.h"
#include "retronomicon/component/animation_component.h"
#include <algorithm>
#include "retronomicon/math/rect.h"
#include <iostream>

namespace retronomicon::component {
    using retronomicon::math::Rect;
    using retronomicon::math::Point;
    SpriteComponent::SpriteComponent(std::shared_ptr<asset::ImageAsset> image)
        : m_image(image) 
    {
        if (m_image) {
            // m_texture = m_image->createTexture(); // Factory method on ImageAsset
        }
    }

    void SpriteComponent::start() {
        // Cache required components
        m_transform = getOwner()->getComponent<TransformComponent>();
        if (!m_transform) {
            std::cerr << "[SpriteComponent] Missing TransformComponent on entity.\n";
        }

        m_animation = getOwner()->getComponent<AnimationComponent>();
        m_bound = getOwner()->getComponent<BoundComponent>();
    }

    void SpriteComponent::update(float /*dt*/) {
    // std::cout<<"sprite component update called" <<std::endl;
        // m_transform->setRotation(m_transform->getRotation()+1.0);
        // Animation state checks could go here (optional)
    }
    
    void SpriteComponent::submit(RenderingServer& server) const {
        if (!m_transform || !m_texture) return;

        Rect source(0, 0, m_texture->getWidth(), m_texture->getHeight());
        if (m_animation) {
            const auto clip = m_animation->getCurrentClip();
            if (!clip || clip->getCurrentFrameIndex() >= static_cast<std::size_t>(clip->getFrameCount())) {
                return;
            }
            source = clip->getCurrentFrame().getRect();
        }

        float width = source.getWidth() * m_transform->getScaleX();
        float height = source.getHeight() * m_transform->getScaleY();
        if (width == 0 || height == 0) return;
        if (m_bound && m_bound->getWidth() > 0 && m_bound->getHeight() > 0) {
            const float sx = m_bound->getWidth() / width;
            const float sy = m_bound->getHeight() / height;
            const float scale = m_bound->getScaleMode() == ScaleMode::Contain
                ? std::min(sx, sy) : std::max(sx, sy);
            width *= scale;
            height *= scale;
        }

        const auto position = m_transform->getRenderPosition();
        const Point anchor(m_transform->getAnchorX(), m_transform->getAnchorY());
        const Rect destination(Point(position), anchor, width, height);
        submitQuad(server, m_texture, source, destination, m_transform->getRotation(), m_tint, m_flipX);
    }

    void SpriteComponent::changeAsset(std::shared_ptr<asset::ImageAsset> asset) {
        // m_image = std::move(asset);
        // if (m_image) {
        //     m_texture = m_image->createTexture();
        // } else {
        //     m_texture.reset();
        // }
    }
    
    void SpriteComponent::generateTexture(std::shared_ptr<TextureManager> textureManager){
        m_texture= textureManager->createTexture(m_image);
    }
} // namespace retronomicon::graphics
