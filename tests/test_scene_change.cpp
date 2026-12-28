#include <catch2/catch_test_macros.hpp>

#include "retronomicon/component/exit_game_component.h"
#include "retronomicon/component/scene_change_component.h"
#include "retronomicon/engine/game_engine.h"
#include "retronomicon/scene/scene.h"
#include "retronomicon/scene/scene_manager.h"
#include "retronomicon/system/exit_game_system.h"
#include "retronomicon/system/scene_change_system.h"

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace {

using retronomicon::component::SceneChangeComponent;
using retronomicon::engine::GameEngine;
using retronomicon::entity::Entity;
using retronomicon::manager::RenderManager;
using retronomicon::scene::Scene;
using retronomicon::scene::SceneManager;
using retronomicon::system::SceneChangeSystem;

using Log = std::vector<std::string>;

class CallbackSystem : public retronomicon::system::System {
public:
    explicit CallbackSystem(std::function<void()> callback) : m_callback(std::move(callback)) {}
    void update(float, std::weak_ptr<Entity>) override { m_callback(); }

private:
    std::function<void()> m_callback;
};

// Records its lifecycle and builds its contents on every start, as the built-in scenes do.
class LoggedScene : public Scene {
public:
    LoggedScene(std::string name, Log& log, std::function<void(LoggedScene&)> build = {})
        : Scene(name), m_name(std::move(name)), m_log(log), m_build(std::move(build)) {}

    void start() override {
        m_log.push_back("start " + m_name);
        Scene::start();
        if (m_build) m_build(*this);
    }

    void shutdown() override {
        m_log.push_back("shutdown " + m_name);
        Scene::shutdown();
    }

    std::shared_ptr<SceneChangeComponent> addTrigger(const std::string& next) {
        auto entity = std::make_shared<Entity>("trigger");
        addChildEntity(entity);
        return entity->addComponent<SceneChangeComponent>(next);
    }

private:
    std::string m_name;
    Log& m_log;
    std::function<void(LoggedScene&)> m_build;
};

std::shared_ptr<GameEngine> makeEngine() {
    return std::make_shared<GameEngine>(std::make_shared<RenderManager>(nullptr),
                                        std::make_shared<SceneManager>());
}

} // namespace

TEST_CASE("Scene change waits for the remaining systems and entities", "[engine][scene]") {
    Log log;
    auto engine = makeEngine();
    auto first = std::make_shared<LoggedScene>("first", log, [&](LoggedScene& scene) {
        scene.addSystem(std::make_unique<SceneChangeSystem>(engine));
        scene.addSystem(std::make_unique<CallbackSystem>([&] { log.push_back("later system"); }));
        scene.addTrigger("second")->trigger();
        scene.addChildEntity(std::make_shared<Entity>("later entity"));
    });
    auto second = std::make_shared<LoggedScene>("second", log);
    engine->registerScene("first", first);
    engine->registerScene("second", second);
    engine->changeScene("first");
    log.clear();

    engine->tick(0.016f);

    REQUIRE(log == Log{"later system", "shutdown first", "start second"});
    REQUIRE(engine->getCurrentScene() == second);

    // The transition happens once.
    engine->tick(0.016f);
    REQUIRE(log.size() == 3);
}

TEST_CASE("Scene change works for a scene activated with setScene", "[engine][scene]") {
    Log log;
    auto engine = makeEngine();
    auto first = std::make_shared<LoggedScene>("first", log, [&](LoggedScene& scene) {
        scene.addSystem(std::make_unique<SceneChangeSystem>(engine));
        scene.addTrigger("second")->trigger();
    });
    auto second = std::make_shared<LoggedScene>("second", log);
    engine->registerScene("second", second);
    first->start();
    engine->setScene(first);
    REQUIRE(engine->getCurrentScene() == first);
    log.clear();

    engine->tick(0.016f);

    REQUIRE(log == Log{"shutdown first", "start second"});
    REQUIRE(engine->getCurrentScene() == second);
}

TEST_CASE("Scene change to the active scene restarts it", "[engine][scene]") {
    Log log;
    auto engine = makeEngine();
    bool restart = true;
    auto scene = std::make_shared<LoggedScene>("level", log, [&](LoggedScene& self) {
        self.addSystem(std::make_unique<SceneChangeSystem>(engine));
        auto trigger = self.addTrigger("level");
        if (restart) trigger->trigger();
        restart = false;
    });
    engine->registerScene("level", scene);
    engine->changeScene("level");
    log.clear();

    engine->tick(0.016f);

    REQUIRE(log == Log{"shutdown level", "start level"});
    REQUIRE(scene->isInitialized());
    REQUIRE(scene->getChildren().size() == 1);
}

TEST_CASE("Direct scene change during an update is deferred", "[engine][scene]") {
    Log log;
    auto engine = makeEngine();
    auto first = std::make_shared<LoggedScene>("first", log, [&](LoggedScene& scene) {
        scene.addSystem(std::make_unique<CallbackSystem>([&] {
            engine->changeScene("second");
            log.push_back("requested");
        }));
    });
    engine->registerScene("first", first);
    engine->registerScene("second", std::make_shared<LoggedScene>("second", log));
    engine->changeScene("first");
    log.clear();

    engine->tick(0.016f);

    REQUIRE(log == Log{"requested", "shutdown first", "start second"});
}

TEST_CASE("Unknown scene stops the engine", "[engine][scene]") {
    Log log;
    auto engine = makeEngine();
    int updates = 0;
    auto scene = std::make_shared<LoggedScene>("first", log, [&](LoggedScene& self) {
        self.addSystem(std::make_unique<CallbackSystem>([&] {
            // Fail instead of hanging if the engine keeps running.
            if (++updates > 3) engine->stop();
        }));
        self.addSystem(std::make_unique<SceneChangeSystem>(engine));
        self.addTrigger("missing")->trigger();
    });
    engine->registerScene("first", scene);
    engine->changeScene("first");

    engine->run();

    REQUIRE(updates == 1);
}

TEST_CASE("Loaded scenes do not keep the engine alive", "[engine][scene]") {
    std::weak_ptr<GameEngine> weakEngine;
    std::weak_ptr<Scene> weakScene;
    {
        auto engine = makeEngine();
        auto scene = std::make_shared<Scene>("scene");
        scene->addSystem(std::make_unique<SceneChangeSystem>(engine));
        scene->addSystem(std::make_unique<retronomicon::system::ExitGameSystem>(engine));
        engine->registerScene("scene", scene);
        engine->changeScene("scene");
        weakEngine = engine;
        weakScene = scene;
    }
    REQUIRE(weakEngine.expired());
    REQUIRE(weakScene.expired());
}
