#include "retronomicon/scene/splash/splash_scene.h"

#include "retronomicon/component/transform_component.h"
#include "retronomicon/component/renderable.h"
#include "retronomicon/component/animation_component.h"
#include "retronomicon/component/scene_change_component.h"
#include "retronomicon/component/sound_effect_component.h"
#include "retronomicon/animation/splash/splash_animation_listener.h"
#include "retronomicon/system/animation_system.h"
#include "retronomicon/system/input_system.h"
#include "retronomicon/system/scene_change_system.h"
#include "retronomicon/system/exit_game_system.h"
#include "retronomicon/system/generic_system.h"
#include "retronomicon/system/audio_system.h"
#include "retronomicon/component/sprite_component.h"
#include "retronomicon/component/bound_component.h"
#include "retronomicon/component/exit_game_component.h"
#include "retronomicon/input/splash/splash_input_action.h"

#include <iostream>
namespace retronomicon::scene::splash{
    using namespace retronomicon::component;
    using namespace retronomicon::system;
    using retronomicon::input::splash::SplashInputAction;
    using retronomicon::animation::splash::SplashAnimationListener;

    SplashScene::SplashScene(std::shared_ptr<GameEngine> gameEngine,
                             std::shared_ptr<TextureManager> textureManager,
                             const std::string& imagePath,
                             const std::string& nextScene)
        : Scene("SplashScene")
        , m_gameEngine(gameEngine)
        , m_renderer(gameEngine->getRenderer())
        , m_inputMap(gameEngine->getInputMap())
        , m_rawInput(gameEngine->getRawInput())
        , m_textureManager(textureManager)
        , m_imagePath(imagePath)
        , m_nextScene(nextScene)
    {}

    void SplashScene::start() {
        // Always call base version
        Scene::start();

        // Construct ImageAsset directly — it loads during construction
        // Keep it between visits, because the texture cache holds every image it has seen.
        if (!m_logoImage) try {
            m_logoImage = std::make_shared<ImageAsset>(m_imagePath);
        } catch (const std::exception& e) {
            std::cerr << "[SplashScene] Failed to create ImageAsset: "
                      << e.what() << " (" << m_imagePath << ")\n";
        }

        initiateEntities();
        initiateSystems();
        m_isActive = true;
    }

    void SplashScene::initiateSystems(){
        auto engine = m_gameEngine.lock();
        if (!engine) return;

        // Register systems in correct order
        addSystem(std::make_unique<AnimationSystem>());
        addSystem(std::make_unique<InputSystem>(engine->getInputState()));
        addSystem(std::make_unique<GenericSystem<SpriteComponent>>());
        addSystem(std::make_unique<AudioSystem>(engine->getAudioPlayer()));
        addSystem(std::make_unique<ExitGameSystem>(engine));
        addSystem(std::make_unique<SceneChangeSystem>(engine));
    }


    void SplashScene::initiateEntities() {
        m_logoEntity = std::make_shared<Entity>("SplashLogo");


        const auto engine = m_gameEngine.lock();
        if (!engine) return;
        const int windowWidth = engine->getRenderingServer()->getWidth();
        const int windowHeight = engine->getRenderingServer()->getHeight();

        // Place logo at center (temporary)
        auto transformComponent = m_logoEntity->addComponent<TransformComponent>(windowWidth/2.0f, windowHeight/ 2.0f);
        auto boundComponent = m_logoEntity->addComponent<BoundComponent>(400, 300);
        transformComponent->setScale(1.0f,1.0f);

        // Attach renderable using the image asset
        if (m_logoImage) {
            auto spriteComponent = m_logoEntity->addComponent<SpriteComponent>(m_logoImage);
            spriteComponent->generateTexture(m_textureManager);
        }

        // Simple animation + scene change
        // ---------------- setup animation component using m_duration as wait time ------------------------
        std::vector<AnimationFrame> frames; // array of frame
        const int logoWidth = m_logoImage ? m_logoImage->getWidth() : 0;
        const int logoHeight = m_logoImage ? m_logoImage->getHeight() : 0;
        frames.emplace_back(0, 0, logoWidth, logoHeight, this->m_duration); // create a single frame
        auto clip = std::make_shared<AnimationClip>(frames, std::string("logo_wait"), false);  // create animation clip 
        auto logoAnimationComponent = m_logoEntity->addComponent<AnimationComponent>(clip); // create animation component
        logoAnimationComponent->setListener(std::make_shared<SplashAnimationListener>()); // setup listener so it set scene changecomponent to true

        m_logoEntity->addComponent<SceneChangeComponent>(m_nextScene);
        m_logoEntity->addComponent<ExitGameComponent>();
        
        auto inputComp = m_logoEntity->addComponent<InputComponent>();

        // Bind the action named "Confirm"
        inputComp->bindAction(
            "confirm",
            std::make_unique<SplashInputAction>() // pass next scene
        );

        inputComp->bindAction(
            "exit",
            std::make_unique<SplashInputAction>() // pass next scene
        );

        if (m_sfx){
            auto sfx = m_logoEntity->addComponent<SoundEffectComponent>(m_sfx.get(),0);
            sfx->play();
        }
              

        addChildEntity(m_logoEntity);
        m_logoEntity->start();
        // continueComponent
    }

    void SplashScene::update(float dt) {
        Scene::update(dt);
    }
    
    void SplashScene::shutdown() {
        m_elapsedTime = 0.0;
        m_logoEntity.reset();
        Scene::shutdown();
    }

}
