#include <catch2/catch_test_macros.hpp>

#include "retronomicon/component/nine_slice_panel_component.h"
#include "retronomicon/component/sprite_component.h"
#include "retronomicon/component/text_label_component.h"
#include "retronomicon/engine/game_engine.h"

#include <filesystem>
#include <fstream>
#include <random>

namespace {
using namespace retronomicon;
using namespace retronomicon::component;

struct Quad {
    math::Rect source;
    math::Rect destination;
    float rotation;
    float alpha;
    graphics::Color color;
};

class Recorder : public graphics::renderer::IRenderer {
public:
    std::vector<Quad> draws;
    int frames = 0;
    void init() override {}
    void shutdown() override {}
    int getWidth() const override { return 800; }
    int getHeight() const override { return 450; }
    void clear() override { draws.clear(); }
    void show() override { ++frames; }
    void render(graphics::TexturePtr, const math::Vec2&, const math::Vec2&, float, float) override {
        FAIL("Expected the queue to submit a quad");
    }
    void renderQuad(graphics::TexturePtr, const math::Rect& dst, const math::Rect& src,
                    float rotation, float alpha, const graphics::Color& color) override {
        draws.push_back({src, dst, rotation, alpha, color});
    }
};

class TextureStub : public graphics::Texture {
public:
    int getWidth() const override { return 8; }
    int getHeight() const override { return 8; }
    void bind() const override {}
    void unbind() const override {}
};

class Factory : public graphics::ITextureFactory {
public:
    graphics::TexturePtr createTexture(std::shared_ptr<asset::ImageAsset>) override {
        return std::make_shared<TextureStub>();
    }
    graphics::TexturePtr createTexture(std::shared_ptr<asset::FontAsset>) override {
        return std::make_shared<TextureStub>();
    }
};

class Font : public asset::FontAsset {
public:
    Font() : FontAsset("test", 10) {
        auto& glyph = glyphTable()['A'];
        glyph.width = 3;
        glyph.height = 6;
        glyph.advanceX = 4;
        glyph.atlasX = 2;
    }
    bool load() override { return true; }
    bool isLoaded() const noexcept override { return true; }
    void unload() override {}
};

// Keep the fixture independent of the workspace assets on deployment targets.
std::shared_ptr<asset::ImageAsset> testImage() {
    const auto path = std::filesystem::temp_directory_path() /
        ("retronomicon-" + std::to_string(std::random_device{}()) + ".ppm");
    {
        std::ofstream output(path, std::ios::binary);
        output << "P6\n8 8\n255\n" << std::string(8 * 8 * 3, 'x');
        REQUIRE(output.good());
    }
    auto image = std::make_shared<asset::ImageAsset>(path.string());
    std::filesystem::remove(path);
    return image;
}

struct Fixture {
    std::shared_ptr<Recorder> recorder = std::make_shared<Recorder>();
    std::shared_ptr<manager::RenderManager> renderManager = std::make_shared<manager::RenderManager>(recorder);
    std::shared_ptr<Factory> factory = std::make_shared<Factory>();
    std::shared_ptr<scene::Scene> root = std::make_shared<scene::Scene>("test");
    engine::GameEngine engine{renderManager, std::make_shared<scene::SceneManager>()};

    Fixture() {
        root->addComponent<TransformComponent>()->setPosition(10, 20);
        engine.setScene(root);
    }
};

TEST_CASE_METHOD(Fixture, "Hidden entities suppress subtrees and labels apply opacity once", "[render]") {
    auto child = std::make_shared<entity::Entity>();
    root->addChildEntity(child);
    child->addComponent<TransformComponent>()->setPosition(5, 6);
    auto label = child->addComponent<TextLabelComponent>(
        std::make_shared<Font>(), std::make_shared<graphics::Color>(1, 0, 0, 0.5f), "AA");
    label->generateTexture(factory);
    root->start();

    label->hide();
    engine.tick(0);
    REQUIRE(recorder->draws.empty());
    label->show();
    root->setInvisible();
    engine.tick(0);
    REQUIRE(recorder->draws.empty());
    root->setVisible();
    engine.tick(0);
    REQUIRE(recorder->frames == 3);
    REQUIRE(recorder->draws.size() == 2);
    REQUIRE(recorder->draws[0].destination.getX() == 13.5f);
    REQUIRE(recorder->draws[1].destination.getX() == 17.5f);
    REQUIRE(recorder->draws[0].alpha == 0.5f);
    REQUIRE(recorder->draws[0].color.a() == 1);
    REQUIRE(recorder->draws[0].color.g() == 0);
}

TEST_CASE_METHOD(Fixture, "Animated sprites snapshot the selected crop before presentation", "[render]") {
    auto clip = std::make_shared<AnimationClip>(
        std::vector<AnimationFrame>{{0, 0, 4, 3, 100}, {4, 2, 4, 3, 100}}, "walk", true);
    root->addComponent<AnimationComponent>(clip);
    auto transform = root->getComponent<TransformComponent>();
    transform->setScale(2, 3);
    transform->setRotation(45);
    auto sprite = root->addComponent<SpriteComponent>(testImage());
    sprite->generateTexture(factory);
    root->start();
    renderManager->clear();
    renderManager->render(root);
    REQUIRE(recorder->draws.empty());
    clip->setCurrentFrame(1);
    renderManager->show();
    REQUIRE(recorder->draws.size() == 1);
    REQUIRE(recorder->draws[0].source.getX() == 0);
    engine.tick(0);
    REQUIRE(recorder->draws.size() == 1);
    const auto& draw = recorder->draws.front();
    REQUIRE(draw.source.getX() == 4);
    REQUIRE(draw.source.getY() == 2);
    REQUIRE(draw.destination.getWidth() == 8);
    REQUIRE(draw.destination.getHeight() == 9);
    REQUIRE(draw.rotation == 45);
    sprite->hide();
    engine.tick(0);
    REQUIRE(recorder->draws.empty());
}

TEST_CASE_METHOD(Fixture, "Panels preserve slice order and sort with other components", "[render]") {
    auto image = testImage();
    auto sprite = root->addComponent<SpriteComponent>(image);
    sprite->generateTexture(factory);
    auto panel = root->addComponent<NineSlicePanelComponent>(image);
    panel->setSize(20, 10);
    panel->setSlices(1, 1, 1, 1);
    panel->generateTexture(factory);
    root->start();

    engine.tick(0);
    REQUIRE(recorder->draws.size() == 10);
    REQUIRE(recorder->draws.front().source.getWidth() == 8);
    sprite->setZIndex(-10);
    panel->setLayer(-1);
    engine.tick(0);
    REQUIRE(recorder->draws.size() == 10);
    REQUIRE(recorder->draws.back().source.getWidth() == 8);
    const int offsets[] = {0, 1, 7};
    for (int i = 0; i < 9; ++i) {
        REQUIRE(recorder->draws[i].source.getX() == offsets[i % 3]);
        REQUIRE(recorder->draws[i].source.getY() == offsets[i / 3]);
    }
    REQUIRE(recorder->draws[4].destination.getWidth() == 18);
    REQUIRE(recorder->draws[4].destination.getHeight() == 8);
    panel->hide();
    engine.tick(0);
    REQUIRE(recorder->draws.size() == 1);
}
} // namespace
