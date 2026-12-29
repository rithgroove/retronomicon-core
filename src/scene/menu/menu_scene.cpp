#include "retronomicon/scene/menu/menu_scene.h"

#include "retronomicon/component/transform_component.h"
#include "retronomicon/component/renderable.h"
#include "retronomicon/component/animation_component.h"
#include "retronomicon/component/scene_change_component.h"
#include "retronomicon/component/sound_effect_component.h"
#include "retronomicon/animation/splash/splash_animation_listener.h"
#include "retronomicon/system/animation_system.h"
#include "retronomicon/system/input_system.h"
#include "retronomicon/system/menu_system.h"
#include "retronomicon/component/menu_list_component.h"
#include "retronomicon/system/scene_change_system.h"
#include "retronomicon/system/exit_game_system.h"
#include "retronomicon/system/generic_system.h"
#include "retronomicon/system/audio_system.h"
#include "retronomicon/component/sprite_component.h"
#include "retronomicon/component/bound_component.h"
#include "retronomicon/component/exit_game_component.h"
#include "retronomicon/input/splash/splash_input_action.h"
#include "retronomicon/component/nine_slice_panel_component.h"
#include "retronomicon/component/text_label_component.h"

#include <iostream>
namespace retronomicon::scene::menu{
    using namespace retronomicon::component;
    using namespace retronomicon::system;
    // using retronomicon::input::splash::SplashInputAction;
    // using retronomicon::animation::splash::SplashAnimationListener;

    MenuScene::MenuScene(std::shared_ptr<GameEngine> gameEngine,
                             std::shared_ptr<TextureManager> textureManager,
                             const std::string& imagePath)
        : Scene("MenuScene")
        , m_gameEngine(gameEngine)
        , m_renderer(gameEngine->getRenderer())
        , m_textureManager(textureManager)
        , m_inputMap(gameEngine->getInputMap())
        , m_rawInput(gameEngine->getRawInput())
        , m_imagePath(imagePath)
    {}

    void MenuScene::start() {
        // Always call base version
        Scene::start();

        // Construct ImageAsset directly — it loads during construction
        // Keep it between visits, because the texture cache holds every image it has seen.
        if (!m_backgroundImage) try {
            m_backgroundImage = std::make_shared<ImageAsset>(m_imagePath);
        } catch (const std::exception& e) {
            std::cerr << "[Menu Scene] Failed to create ImageAsset: "
                      << e.what() << " (" << m_imagePath << ")\n";
        }

        initiateEntities();
        initiateSystems();
        m_isActive = true;
    }

    void MenuScene::initiateSystems(){
        auto engine = m_gameEngine.lock();
        if (!engine) return;

        // Register systems in correct order
        addSystem(std::make_unique<AnimationSystem>());
        addSystem(std::make_unique<InputSystem>(engine->getInputState()));
        addSystem(std::make_unique<MenuSystem>(engine->getInputState()));
        addSystem(std::make_unique<GenericSystem<SpriteComponent>>());
        addSystem(std::make_unique<AudioSystem>(engine->getAudioPlayer()));
        addSystem(std::make_unique<ExitGameSystem>(engine));
        addSystem(std::make_unique<SceneChangeSystem>(engine));
    }

    void MenuScene::initiateEntities() {
        m_backgroundEntity = std::make_shared<Entity>("MenuBackground");

        const auto engine = m_gameEngine.lock();
        if (!engine) return;
        const int windowWidth = engine->getRenderingServer()->getWidth();
        const int windowHeight = engine->getRenderingServer()->getHeight();

        // Place logo at center (temporary)
        auto transformComponent = m_backgroundEntity->addComponent<TransformComponent>(windowWidth/2.0f, windowHeight/ 2.0f);
        auto boundComponent = m_backgroundEntity->addComponent<BoundComponent>(windowWidth, windowHeight);
        boundComponent->setScaleMode(ScaleMode::Cover);
        transformComponent->setScale(1.0f,1.0f);

        // Attach renderable using the image asset
        if (m_backgroundImage) {
            auto backgroundComponent = m_backgroundEntity->addComponent<SpriteComponent>(m_backgroundImage);
            backgroundComponent->generateTexture(m_textureManager);
        }

        // // Simple animation + scene change
        // // ---------------- setup animation component using m_duration as wait time ------------------------
        // std::vector<AnimationFrame> frames; // array of frame
        // frames.emplace_back(0, 0, m_backgroundImage->getWidth(), m_backgroundImage->getHeight(), this->m_duration); // create a single frame 
        // auto clip = std::make_shared<AnimationClip>(frames, std::string("logo_wait"), false);  // create animation clip 
        // auto logoAnimationComponent = m_backgroundEntity->addComponent<AnimationComponent>(clip); // create animation component
        // logoAnimationComponent->setListener(new SplashAnimationListener()); // setup listener so it set scene changecomponent to true

        m_backgroundEntity->addComponent<SceneChangeComponent>(m_nextScene);
        m_backgroundEntity->addComponent<ExitGameComponent>();
        
        auto inputComp = m_backgroundEntity->addComponent<InputComponent>();

        // // Bind the action named "Confirm"
        // inputComp->bindAction(
        //     "confirm",
        //     std::make_unique<SplashInputAction>() // pass next scene
        // );

        // inputComp->bindAction(
        //     "exit",
        //     std::make_unique<SplashInputAction>() // pass next scene
        // );

        // if (m_sfx){
        //     std::cout<<"setup sfx"<<std::endl;
        //     auto sfx = m_logoEntity->addComponent<SoundEffectComponent>(m_sfx.get(),0);
        //     sfx->play();
        // }

        addChildEntity(m_backgroundEntity);

        this->buildNineSliceMenu();

        m_backgroundEntity->start();
        // continueComponent
    }

    void MenuScene::update(float dt) {
        Scene::update(dt);
    }

    void MenuScene::buildNineSliceMenu(){
        if (!m_nineSliceImage && m_items.empty()) return;

        const auto engine = m_gameEngine.lock();
        if (!engine) return;
        const int windowWidth = engine->getRenderingServer()->getWidth();
        const int windowHeight = engine->getRenderingServer()->getHeight();
        const int panelWidth = windowWidth / 2;
        const int panelHeight = windowHeight / 2;

        // Anchor the panel's bottom middle 50 pixels above the bottom of the window.
        auto panel = std::make_shared<Entity>("menu panel");
        auto transform = panel->addComponent<TransformComponent>(
            windowWidth / 2.0f, windowHeight - 50, 0.0f, 1.0f, 1.0f);
        transform->setAnchor(0.5f, 1.0f);
        panel->addComponent<BoundComponent>(panelWidth, panelHeight);

        if (m_nineSliceImage) {
            auto nineSlice = panel->addComponent<NineSlicePanelComponent>(m_nineSliceImage);
            nineSlice->setSlices(16, 16, 16, 16);
            nineSlice->setSize(panelWidth, panelHeight);
            nineSlice->generateTexture(m_textureManager);
        }

        auto menu = panel->addComponent<MenuListComponent>();
        menu->setColors(m_idleColor, m_selectedColor);
        menu->setOnChosen([items = m_items](std::size_t index) {
            if (items[index].onChosen) items[index].onChosen();
        });

        float y = 30;
        for (const auto& item : m_items) {
            auto entity = std::make_shared<Entity>(item.text);
            entity->addComponent<TransformComponent>(30, y, 0.0f, 1.0f, 1.0f)->setAnchor(0.0f, 0.0f);
            auto label = entity->addComponent<TextLabelComponent>(m_font, m_idleColor, item.text);
            label->generateTexture(m_textureManager);
            menu->addItem(label);
            panel->addChildEntity(entity);
            entity->start();
            y += 50;
        }

        panel->start();
        addChildEntity(panel);
    }

    void MenuScene::shutdown() {
        m_elapsedTime = 0.0;
        m_backgroundEntity.reset();
        Scene::shutdown();
    }

}
