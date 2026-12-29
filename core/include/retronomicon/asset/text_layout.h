#pragma once

#include <string>
#include <vector>
#include "retronomicon/asset/font_asset.h"

namespace retronomicon::asset {

    /**
     * @brief Positions for the glyphs of a text, in font pixels.
     *
     * The pen starts at (0, 0) and y grows downward by one line height per line.
     * Apply bearings, scale and the text's own position when drawing.
     */
    struct TextLayout {
        struct Glyph {
            const FontAsset::GlyphMetrics* metrics; ///< Owned by the font.
            float penX;
            float penY;
        };

        std::vector<Glyph> glyphs; ///< Glyphs with something to draw.
        float width = 0.0f;        ///< Widest line, without trailing spaces.
        float height = 0.0f;
        int lineCount = 0;         ///< Zero for an empty text.
    };

    /**
     * @brief Break a text into lines and place its glyphs.
     *
     * Lines end at '\n'. With a positive @p maxWidth they also wrap at spaces, and the
     * spaces at the break are not carried over. A word wider than a whole line is split
     * between characters. Every line holds at least one character, even if it is too wide.
     *
     * @param maxWidth    Line width in font pixels. Zero or less disables wrapping.
     * @param lineSpacing Extra pixels between lines.
     */
    TextLayout layoutText(const FontAsset& font, const std::string& text,
                          float maxWidth = 0.0f, float lineSpacing = 0.0f);

} // namespace retronomicon::asset
