#include <catch2/catch_test_macros.hpp>

#include "retronomicon/component/animation_component.h"
#include "retronomicon/component/sprite_component.h"
#include "retronomicon/component/transform_component.h"
#include "retronomicon/entity/entity.h"
#include "retronomicon/graphics/renderer/i_renderer.h"
#include "retronomicon/graphics/renderer/rendering_server.h"
#include "retronomicon/graphics/texture/i_texture_factory.h"

#include <memory>
#include <vector>

using namespace retronomicon;
using animation::AnimationClip;
using animation::AnimationFrame;
using component::AnimationComponent;

namespace {

std::shared_ptr<AnimationClip> clipOf(const std::string& name, bool repeat) {
    return std::make_shared<AnimationClip>(
        std::vector<AnimationFrame>{{0, 0, 4, 4, 1.0f}, {4, 0, 4, 4, 1.0f}}, name, repeat);
}

class Texture : public graphics::Texture {
public:
    int getWidth() const override { return 8; }
    int getHeight() const override { return 8; }
    void bind() const override {}
    void unbind() const override {}
};

class Factory : public graphics::ITextureFactory {
public:
    graphics::TexturePtr createTexture(std::shared_ptr<asset::ImageAsset>) override {
        return std::make_shared<Texture>();
    }
    graphics::TexturePtr createTexture(std::shared_ptr<asset::FontAsset>) override { return nullptr; }
};

class Recorder : public graphics::renderer::IRenderer {
public:
    std::vector<bool> flips;
    std::vector<float> sources; ///< The left edge of each picture in its sheet.
    void init() override {}
    void clear() override { flips.clear(); sources.clear(); }
    void show() override {}
    void shutdown() override {}
    int getWidth() const override { return 100; }
    int getHeight() const override { return 100; }
    void render(graphics::TexturePtr, const math::Vec2&, const math::Vec2&, float, float) override {}
    void renderQuad(graphics::TexturePtr, const math::Rect&, const math::Rect&, float, float,
                    const graphics::Color&) override {}
    void renderBatch(const graphics::renderer::DrawCommand* commands, std::size_t count) override {
        for (std::size_t i = 0; i < count; ++i) {
            flips.push_back(commands[i].flipX);
            sources.push_back(commands[i].source.getX());
        }
    }
};

} // namespace

TEST_CASE("Finished clip can be updated and then restarted", "[animation]") {
    auto clip = clipOf("jump", false);
    clip->update(5);
    REQUIRE(clip->isFinished());
    // There is no frame left, so all of the time is returned.
    REQUIRE(clip->update(0.5f) == 0.5f);
    REQUIRE(clip->isFinished());

    clip->restart();
    REQUIRE_FALSE(clip->isFinished());
    REQUIRE(clip->getCurrentFrameIndex() == 0);
    clip->update(0.9f);
    REQUIRE(clip->getCurrentFrameIndex() == 0);
    // The time already spent in the first frame is forgotten.
    clip->restart();
    clip->update(0.9f);
    REQUIRE(clip->getCurrentFrameIndex() == 0);
    clip->update(0.2f);
    REQUIRE(clip->getCurrentFrameIndex() == 1);
}

TEST_CASE("Component restarts a clip or continues it", "[animation]") {
    AnimationComponent animation(clipOf("idle", true));
    animation.addClip(clipOf("run", true));
    animation.changeClip("run");
    animation.update(1.5f);
    REQUIRE(animation.getCurrentClip()->getCurrentFrameIndex() == 1);

    animation.changeClip("idle");
    animation.changeClip("run");
    REQUIRE(animation.getCurrentClip()->getCurrentFrameIndex() == 1);
    animation.restartClip("run");
    REQUIRE(animation.getCurrentClip()->getCurrentFrameIndex() == 0);
    animation.restartClip("missing");
    REQUIRE(animation.getCurrentStateName() == "run");
}

TEST_CASE("Component survives updates after its default clip has finished", "[animation]") {
    AnimationComponent animation(clipOf("once", false));
    for (int i = 0; i < 10; ++i) animation.update(1.0f);
    REQUIRE(animation.getCurrentClip()->isFinished());
}

TEST_CASE("Finished clip shows its last frame", "[animation]") {
    auto clip = clipOf("once", false);
    clip->update(5);
    REQUIRE(clip->isFinished());
    REQUIRE(clip->getCurrentFrame().getX() == 4);
}

TEST_CASE("Component goes back to its default clip, or holds the last frame of the finished one", "[animation]") {
    for (const bool hold : {false, true}) {
        AnimationComponent animation(clipOf("idle", true));
        auto fall = clipOf("fall", false);
        fall->setHold(hold);
        REQUIRE(fall->isHolding() == hold);
        animation.addClip(fall);
        animation.restartClip("fall");
        for (int i = 0; i < 10; ++i) animation.update(0.5f);
        REQUIRE(animation.getCurrentStateName() == (hold ? "fall" : "idle"));
        if (hold) REQUIRE(animation.getCurrentFrame().getX() == 4);
        // A held clip can begin again.
        animation.restartClip("fall");
        REQUIRE(animation.getCurrentFrame().getX() == 0);
    }
}

TEST_CASE("Queued clip follows a clip that holds its last frame", "[animation]") {
    AnimationComponent animation(clipOf("idle", true));
    animation.addClip(std::make_shared<AnimationClip>(std::vector<AnimationFrame>{{0, 0, 4, 4, 1.0f}}, "fall", false, true));
    animation.restartClip("fall");
    animation.queueAnimationClip(clipOf("rise", true));
    animation.update(1.5f);
    REQUIRE(animation.getCurrentStateName() == "rise");
}

TEST_CASE("Sprite draws the last frame of a finished clip only if it holds", "[render]") {
    for (const bool hold : {false, true}) {
        auto entity = std::make_shared<entity::Entity>("hero");
        entity->addComponent<component::TransformComponent>(10.0f, 10.0f);
        auto clip = clipOf("fall", false);
        clip->setHold(hold);
        auto animation = entity->addComponent<AnimationComponent>(clip);
        auto sprite = entity->addComponent<component::SpriteComponent>(nullptr);
        sprite->generateTexture(std::make_shared<Factory>());
        entity->start();
        Recorder renderer;
        graphics::renderer::RenderingServer server(renderer);
        const auto draw = [&] {
            server.beginFrame();
            sprite->submit(server);
            server.endFrame();
            return renderer.sources;
        };
        REQUIRE(draw() == std::vector<float>{0});
        for (int i = 0; i < 10; ++i) animation->update(0.5f);
        REQUIRE(draw() == (hold ? std::vector<float>{4} : std::vector<float>{}));
    }
}

TEST_CASE("Sprite can face the other way", "[render]") {
    auto entity = std::make_shared<entity::Entity>("hero");
    entity->addComponent<component::TransformComponent>(10.0f, 10.0f);
    auto sprite = entity->addComponent<component::SpriteComponent>(nullptr);
    sprite->generateTexture(std::make_shared<Factory>());
    entity->start();
    Recorder renderer;
    graphics::renderer::RenderingServer server(renderer);
    for (const bool flip : {false, true, false}) {
        sprite->setFlipX(flip);
        REQUIRE(sprite->isFlipX() == flip);
        server.beginFrame();
        sprite->submit(server);
        server.endFrame();
        REQUIRE(renderer.flips == std::vector<bool>{flip});
    }
}
