#include "retronomicon/asset/text_layout.h"

#include <algorithm>
#include <cstddef>

namespace retronomicon::asset {

TextLayout layoutText(const FontAsset& font, const std::string& text,
                      float maxWidth, float lineSpacing) {
    TextLayout layout;
    if (text.empty()) return layout;

    const float lineHeight = font.getPointSize() + lineSpacing;
    float penX = 0.0f;
    float penY = 0.0f;
    float lineWidth = 0.0f; // Up to the last character that is not a space.

    // Where the current line can wrap: just after its latest run of spaces.
    bool canWrap = false;
    std::size_t wrapGlyph = 0;
    float wrapX = 0.0f;
    float widthBeforeWrap = 0.0f;

    const auto endLine = [&](float width) {
        layout.width = std::max(layout.width, width);
        ++layout.lineCount;
        penY += lineHeight;
        canWrap = false;
    };

    layout.glyphs.reserve(text.size());
    for (const char c : text) {
        if (c == '\n') {
            endLine(lineWidth);
            penX = lineWidth = 0.0f;
            continue;
        }

        const auto* metrics = font.getGlyph(c);
        if (!metrics) continue;
        const float advance = static_cast<float>(metrics->advanceX);

        // Moving a word down may still leave it too wide, so check again.
        while (c != ' ' && maxWidth > 0.0f && penX > 0.0f && penX + advance > maxWidth) {
            if (canWrap) {
                endLine(widthBeforeWrap);
                for (std::size_t i = wrapGlyph; i < layout.glyphs.size(); ++i) {
                    layout.glyphs[i].penX -= wrapX;
                    layout.glyphs[i].penY = penY;
                }
                penX -= wrapX;
                lineWidth = penX;
            } else {
                endLine(lineWidth);
                penX = lineWidth = 0.0f;
            }
        }

        if (metrics->width != 0 && metrics->height != 0) {
            layout.glyphs.push_back({metrics, penX, penY});
        }
        penX += advance;
        if (c == ' ') {
            canWrap = true;
            wrapGlyph = layout.glyphs.size();
            wrapX = penX;
            widthBeforeWrap = lineWidth;
        } else {
            lineWidth = penX;
        }
    }
    endLine(lineWidth);
    layout.height = layout.lineCount * lineHeight - lineSpacing;
    return layout;
}

} // namespace retronomicon::asset
