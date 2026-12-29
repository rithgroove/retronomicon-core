#include <catch2/catch_test_macros.hpp>

#include <string>
#include <vector>

#include "retronomicon/asset/text_layout.h"

namespace {
using retronomicon::asset::FontAsset;
using retronomicon::asset::TextLayout;
using retronomicon::asset::layoutText;

// Every letter advances 10 pixels and a space advances 5. Lines are 20 pixels apart.
class Font : public FontAsset {
public:
    Font() : FontAsset("test", 20) {
        for (char c = 'a'; c <= 'z'; ++c) {
            auto& glyph = glyphTable()[c];
            glyph.width = 8;
            glyph.height = 12;
            glyph.advanceX = 10;
            glyph.atlasX = c;
        }
        glyphTable()[' '].advanceX = 5;
    }
    bool load() override { return true; }
    void unload() override {}
    bool isLoaded() const noexcept override { return true; }
};

// Rebuild the visible letters of each line and check that the pen never moves back.
std::vector<std::string> lines(const TextLayout& layout) {
    std::vector<std::string> result(layout.lineCount);
    float previousX = 0, previousY = 0;
    for (const auto& glyph : layout.glyphs) {
        REQUIRE((glyph.penY > previousY || glyph.penX >= previousX));
        if (glyph.penY > previousY) REQUIRE(glyph.penX == 0);
        previousX = glyph.penX;
        previousY = glyph.penY;
        result.at(static_cast<int>(glyph.penY) / 20) += static_cast<char>(glyph.metrics->atlasX);
    }
    return result;
}
using Lines = std::vector<std::string>;
} // namespace

TEST_CASE("Text layout of an empty string has no lines", "[text]") {
    for (float width : {0.0f, 50.0f}) {
        const auto layout = layoutText(Font(), "", width);
        REQUIRE(layout.glyphs.empty());
        REQUIRE(layout.lineCount == 0);
        REQUIRE(layout.width == 0);
        REQUIRE(layout.height == 0);
    }
}

TEST_CASE("Text layout does not wrap without a width", "[text]") {
    Font font;
    const auto layout = layoutText(font, "ab cd");
    REQUIRE(lines(layout) == Lines{"abcd"});
    REQUIRE(layout.glyphs[2].penX == 25);
    REQUIRE(layout.width == 45);
    REQUIRE(layout.height == 20);
}

TEST_CASE("Text layout wraps whole words at spaces", "[text]") {
    Font font;
    // "ab cd" is exactly 45 wide.
    REQUIRE(lines(layoutText(font, "ab cd", 45)) == Lines{"abcd"});
    const auto layout = layoutText(font, "ab cd ef", 44);
    REQUIRE(lines(layout) == Lines{"ab", "cd", "ef"});
    REQUIRE(layout.width == 20);
    REQUIRE(layout.height == 60);
}

TEST_CASE("Text layout drops the spaces at a wrap", "[text]") {
    Font font;
    const auto layout = layoutText(font, "ab      cd   ", 30);
    REQUIRE(lines(layout) == Lines{"ab", "cd"});
    REQUIRE(layout.width == 20);
}

TEST_CASE("Text layout splits words wider than a line", "[text]") {
    Font font;
    REQUIRE(lines(layoutText(font, "abcdefg", 30)) == Lines{"abc", "def", "g"});
    REQUIRE(lines(layoutText(font, "a bcdefg h", 30)) == Lines{"a", "bcd", "efg", "h"});
    // Not even one character fits, so each gets its own line.
    REQUIRE(lines(layoutText(font, "abc", 4)) == Lines{"a", "b", "c"});
}

TEST_CASE("Text layout keeps explicit line breaks", "[text]") {
    Font font;
    REQUIRE(lines(layoutText(font, "ab\n\ncd\n")) == Lines{"ab", "", "cd", ""});
    REQUIRE(lines(layoutText(font, "ab cd\nef gh", 30)) == Lines{"ab", "cd", "ef", "gh"});
    // A break that lands exactly at the width does not add an empty line.
    REQUIRE(lines(layoutText(font, "abc\ndef", 30)) == Lines{"abc", "def"});
}

TEST_CASE("Text layout adds spacing between lines only", "[text]") {
    Font font;
    const auto layout = layoutText(font, "a\nb", 0, 4);
    REQUIRE(layout.glyphs[1].penY == 24);
    REQUIRE(layout.height == 44);
}

TEST_CASE("Text layout skips characters the font does not have", "[text]") {
    Font font;
    const auto layout = layoutText(font, "a?b");
    REQUIRE(lines(layout) == Lines{"ab"});
    REQUIRE(layout.width == 20);
}
