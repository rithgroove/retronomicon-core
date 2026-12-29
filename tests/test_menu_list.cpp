#include <catch2/catch_test_macros.hpp>

#include "retronomicon/component/menu_list_component.h"
#include "retronomicon/engine/game_engine.h"
#include "retronomicon/graphics/texture/texture_manager.h"
#include "retronomicon/input/input_map.h"
#include "retronomicon/scene/menu/menu_scene.h"
#include "retronomicon/scene/scene.h"
#include "retronomicon/scene/scene_manager.h"
#include "retronomicon/system/menu_system.h"

#include <filesystem>
#include <fstream>
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

namespace {
using retronomicon::component::MenuListComponent;
using retronomicon::component::TextLabelComponent;
using retronomicon::entity::Entity;
using retronomicon::graphics::Color;
using retronomicon::input::Key;

class FakeInput : public retronomicon::input::RawInput {
public:
    void poll() override {}
    void clear() override {}
    const std::vector<std::string>& getEvents() const override { return m_events; }
    bool isKeyPressed(Key key) const override { return pressed.count(key) > 0; }
    int getMouseX() const override { return 0; }
    int getMouseY() const override { return 0; }
    unsigned int getMouseButtons() const override { return 0; }

    std::unordered_set<Key> pressed;

private:
    std::vector<std::string> m_events;
};

// A running engine with a menu, driven only through the fake input provider.
struct Fixture {
    Fixture() {
        engine = std::make_shared<retronomicon::engine::GameEngine>(
            std::make_shared<retronomicon::manager::RenderManager>(nullptr),
            std::make_shared<retronomicon::scene::SceneManager>());
        auto map = std::make_shared<retronomicon::input::InputMap>();
        map->bindMenuActions();
        engine->setInputModule(map, input);

        scene = std::make_shared<retronomicon::scene::Scene>("scene");
        scene->addSystem(std::make_unique<retronomicon::system::MenuSystem>(engine->getInputState()));
        entity = std::make_shared<Entity>("menu");
        scene->addChildEntity(entity);
        menu = entity->addComponent<MenuListComponent>();
        menu->setOnChosen([this](std::size_t index) { chosen.push_back(index); });
        scene->start();
        engine->setScene(scene);
    }

    void frame(std::unordered_set<Key> pressed = {}) {
        input->pressed = std::move(pressed);
        engine->tick(0.016f);
    }
    void press(Key key) {
        frame({key});
        frame();
    }

    std::shared_ptr<FakeInput> input = std::make_shared<FakeInput>();
    std::shared_ptr<retronomicon::engine::GameEngine> engine;
    std::shared_ptr<retronomicon::scene::Scene> scene;
    std::shared_ptr<Entity> entity;
    std::shared_ptr<MenuListComponent> menu;
    std::vector<std::size_t> chosen;
};
using Chosen = std::vector<std::size_t>;

class Renderer : public retronomicon::graphics::renderer::IRenderer {
public:
    void init() override {}
    void clear() override {}
    void show() override {}
    void shutdown() override {}
    void render(retronomicon::graphics::TexturePtr, const retronomicon::math::Vec2&,
                const retronomicon::math::Vec2&, float, float) override {}
    void renderQuad(retronomicon::graphics::TexturePtr, const retronomicon::math::Rect&,
                    const retronomicon::math::Rect&, float, float, const Color&) override {}
    int getWidth() const override { return 640; }
    int getHeight() const override { return 480; }
};

class NoTextures : public retronomicon::graphics::ITextureFactory {
public:
    retronomicon::graphics::TexturePtr createTexture(std::shared_ptr<retronomicon::asset::ImageAsset>) override {
        return nullptr;
    }
    retronomicon::graphics::TexturePtr createTexture(std::shared_ptr<retronomicon::asset::FontAsset>) override {
        return nullptr;
    }
};
} // namespace

TEST_CASE_METHOD(Fixture, "Every menu item can be chosen by keyboard and D-pad", "[menu]") {
    struct Keys { Key up, down, confirm; };
    for (const auto& keys : {Keys{Key::Up, Key::Down, Key::Enter}, Keys{Key::Up, Key::Down, Key::Space},
                             Keys{Key::PadUp, Key::PadDown, Key::PadA}}) {
        menu->clear();
        chosen.clear();
        for (int i = 0; i < 3; ++i) menu->addItem();

        for (int i = 0; i < 4; ++i) { // The fourth wraps to the first item.
            press(keys.confirm);
            press(keys.down);
        }
        REQUIRE(chosen == Chosen{0, 1, 2, 0});

        chosen.clear();
        menu->select(0);
        for (int i = 0; i < 3; ++i) { // The first wraps to the last item.
            press(keys.up);
            press(keys.confirm);
        }
        REQUIRE(chosen == Chosen{2, 1, 0});
    }
}

TEST_CASE_METHOD(Fixture, "Holding a menu key acts once per press", "[menu]") {
    for (int i = 0; i < 3; ++i) menu->addItem();
    for (int i = 0; i < 5; ++i) frame({Key::PadDown});
    REQUIRE(menu->getSelected() == 1);
    for (int i = 0; i < 5; ++i) frame({Key::PadA});
    REQUIRE(chosen == Chosen{1});
    frame();
    frame({Key::PadA});
    REQUIRE(chosen == Chosen{1, 1});
}

TEST_CASE_METHOD(Fixture, "A menu skips disabled items", "[menu]") {
    menu->addItem(nullptr, false);
    REQUIRE_FALSE(menu->hasSelection());
    press(Key::Down);
    press(Key::Enter);
    REQUIRE(chosen.empty());

    menu->addItem();
    menu->addItem(nullptr, false);
    menu->addItem();
    REQUIRE(menu->getSelected() == 1);
    press(Key::Down);
    REQUIRE(menu->getSelected() == 3);
    press(Key::Down);
    REQUIRE(menu->getSelected() == 1);
    press(Key::Up);
    REQUIRE(menu->getSelected() == 3);
    REQUIRE_FALSE(menu->select(2));
    REQUIRE_FALSE(menu->select(4));

    menu->setEnabled(3, false);
    REQUIRE(menu->getSelected() == 1);
    menu->setEnabled(1, false);
    REQUIRE_FALSE(menu->hasSelection());
    menu->setEnabled(2, true);
    press(Key::Enter);
    REQUIRE(chosen == Chosen{2});
}

TEST_CASE_METHOD(Fixture, "An empty or hidden menu ignores input", "[menu]") {
    press(Key::Up);
    press(Key::Down);
    press(Key::Enter);
    menu->addItem();
    entity->setInvisible();
    press(Key::Enter);
    REQUIRE(chosen.empty());
    entity->setVisible();
    press(Key::Enter);
    REQUIRE(chosen == Chosen{0});
}

TEST_CASE_METHOD(Fixture, "A menu colors its labels", "[menu]") {
    const auto idle = std::make_shared<Color>(Color::White());
    const auto selected = std::make_shared<Color>(Color::White());
    const auto disabled = std::make_shared<Color>(Color::White());
    std::vector<std::shared_ptr<TextLabelComponent>> labels;
    for (int i = 0; i < 3; ++i) {
        labels.push_back(std::make_shared<TextLabelComponent>(nullptr, nullptr));
        menu->addItem(labels.back(), i != 1);
    }
    menu->setColors(idle, selected, disabled);
    REQUIRE(labels[0]->getColor() == selected);
    REQUIRE(labels[1]->getColor() == disabled);
    REQUIRE(labels[2]->getColor() == idle);
    press(Key::Down);
    REQUIRE(labels[0]->getColor() == idle);
    REQUIRE(labels[2]->getColor() == selected);
}

TEST_CASE_METHOD(Fixture, "Choosing can replace the menu", "[menu]") {
    menu->addItem();
    std::vector<std::string> log;
    menu->setOnChosen([&](std::size_t) {
        log.push_back("first");
        scene->removeChildEntity(entity);
        entity.reset();
        menu.reset();

        auto next = std::make_shared<Entity>("next");
        scene->addChildEntity(next);
        auto nextMenu = next->addComponent<MenuListComponent>();
        nextMenu->addItem();
        nextMenu->setOnChosen([&](std::size_t) { log.push_back("second"); });
    });
    frame({Key::Enter});
    frame({Key::Enter});
    REQUIRE(log == std::vector<std::string>{"first"});
    frame();
    frame({Key::Enter});
    REQUIRE(log == std::vector<std::string>{"first", "second"});
}

TEST_CASE("MenuScene runs the chosen item and works again after returning", "[menu][scene]") {
    // A one-pixel background, because the scene loads its image from a file.
    const auto image = std::filesystem::temp_directory_path() / "retronomicon-menu-test.ppm";
    std::ofstream(image, std::ios::binary) << "P6 1 1 255\nabc";

    auto input = std::make_shared<FakeInput>();
    auto map = std::make_shared<retronomicon::input::InputMap>();
    map->bindMenuActions();
    auto engine = std::make_shared<retronomicon::engine::GameEngine>(
        std::make_shared<retronomicon::manager::RenderManager>(std::make_shared<Renderer>()),
        std::make_shared<retronomicon::scene::SceneManager>());
    engine->setInputModule(map, input);

    NoTextures factory;
    auto menu = std::make_shared<retronomicon::scene::menu::MenuScene>(
        engine, std::make_shared<retronomicon::graphics::TextureManager>(factory), image.string());
    std::vector<std::string> log;
    menu->addItem("New Game", [&, weak = std::weak_ptr(engine)] {
        log.push_back("new game");
        weak.lock()->changeScene("game");
    });
    menu->addItem("Exit Game", [&] { log.push_back("exit"); });
    auto game = std::make_shared<retronomicon::scene::Scene>("game");
    engine->registerScene("menu", menu);
    engine->registerScene("game", game);

    const auto press = [&](Key key) {
        for (bool down : {true, false}) {
            input->pressed.clear();
            if (down) input->pressed.insert(key);
            engine->tick(0.016f);
        }
    };
    for (int visit = 0; visit < 2; ++visit) {
        log.clear();
        engine->changeScene("menu");
        engine->tick(0.016f);
        REQUIRE(engine->getCurrentScene() == menu);
        press(Key::PadDown);
        press(Key::PadA);
        REQUIRE(log == std::vector<std::string>{"exit"});
        press(Key::PadDown);
        press(Key::PadA);
        REQUIRE(log == std::vector<std::string>{"exit", "new game"});
        REQUIRE(engine->getCurrentScene() == game);
    }
    std::filesystem::remove(image);
}
