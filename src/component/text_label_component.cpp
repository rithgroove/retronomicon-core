#include "retronomicon/component/text_label_component.h"
#include "retronomicon/asset/text_layout.h"
#include "retronomicon/entity/entity.h"
#include <iostream>

namespace retronomicon::component {

using retronomicon::math::Rect;
using retronomicon::math::Point;

TextLabelComponent::TextLabelComponent(
    std::shared_ptr<FontAsset> font,
    std::shared_ptr<Color> color,
    const std::string& text)
    : m_font(std::move(font))
    , m_text(text)
    , m_color(color)
{
}

void TextLabelComponent::start() {
    m_transform = getOwner()->getComponent<TransformComponent>();
    if (!m_transform) {
        std::cerr << "[TextLabelComponent] Missing TransformComponent.\n";
    }
    m_bound = getOwner()->getComponent<BoundComponent>();
}

void TextLabelComponent::setText(const std::string& t) {
    m_text = t;
}

void TextLabelComponent::setColor(std::shared_ptr<Color> c) {
    m_color = c;
}

void TextLabelComponent::setMaxWidth(float width) {
    m_maxWidth = width;
}

void TextLabelComponent::setFont(std::shared_ptr<FontAsset> f) {
    m_font = std::move(f);
}

void TextLabelComponent::generateTexture(std::shared_ptr<TextureManager> texMgr) {
    if (!m_font) {
        std::cerr << "[TextLabelComponent] Cannot generate texture: no font\n";
        return;
    }
    m_texture = texMgr->createTexture(m_font);
}

void TextLabelComponent::submit(RenderingServer& server) const {
    if (!m_transform || !m_font || !m_texture) return;
    if (m_text.empty()) return;

    Vec2 pos = m_transform->getRenderPosition();
    const Color tint = m_color ? *m_color : Color::White();
    float scaleX = m_transform->getScaleX();
    float scaleY = m_transform->getScaleY();
    float rotation = m_transform->getRotation();
    float anchorX = m_transform->getAnchorX();
    float anchorY = m_transform->getAnchorY();

    const auto layout = asset::layoutText(*m_font, m_text, m_maxWidth, m_lineSpacing);
    for (const auto& glyph : layout.glyphs) {
        const auto& metrics = *glyph.metrics;
        const float width = metrics.width * scaleX;
        const float height = metrics.height * scaleY;
        const float x = pos.x + (glyph.penX + metrics.bearingX) * scaleX - width * anchorX;
        const float y = pos.y + (glyph.penY - metrics.bearingY) * scaleY +
                        m_font->getMaxGlyphHeight() - height * anchorY;

        const Rect source(metrics.atlasX, metrics.atlasY, metrics.width, metrics.height);
        submitQuad(server, m_texture, source, Rect(x, y, width, height), rotation, tint);
    }
}

} // namespace retronomicon::component
