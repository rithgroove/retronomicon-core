#include "retronomicon/engine/game_engine.h"

#include <iostream>
#include <stdexcept>
#include <chrono>
#include <thread>

namespace retronomicon::engine {
    using retronomicon::graphics::IWindow;
    /***************************** Constructor *****************************/
    
    /**
     * @brief default constructor
     */
    GameEngine::GameEngine(std::shared_ptr<RenderManager> renderManager, 
            std::shared_ptr<SceneManager> sceneManager):
            m_renderManager(renderManager),
            m_sceneManager(sceneManager){
        m_inputState = std::make_shared<InputState> ();
    }

    /***************************** Destructor *****************************/
    
    // GameEngine::~GameEngine() = default;

    /***************************** Main Methods *****************************/
    
    void GameEngine::changeScene(const std::string& name) {
        // Shutting down a scene destroys the systems and entities being updated.
        if (m_updating) {
            m_pendingScene = name;
            return;
        }
        if (!m_sceneManager->changeScene(name)) {
            std::cerr << "Failed to change scene, stopping: unknown scene \"" << name << "\"" << std::endl;
            m_running = false;
        }
    }

    void GameEngine::setScene(std::shared_ptr<Scene> newScene) noexcept {
        m_sceneManager->setCurrentScene(std::move(newScene));
    }

    /**
     * @brief method to init all necessary components
     * @params title title of the game
     * @params width the window width 
     * @params height the window height
     */
    bool GameEngine::init(const char* title, int width, int height) {
        (void)title;
        (void)width;
        (void)height;

        try{
            if (!m_renderManager) {
                std::cerr << "Failure to init game engine: render manager is not configured." << std::endl;
                return false;
            }

            if (!m_renderManager->getRenderer()) {
                std::cerr << "Failure to init game engine: renderer is not configured." << std::endl;
                return false;
            }

            if (!m_sceneManager) {
                std::cerr << "Failure to init game engine: scene manager is not configured." << std::endl;
                return false;
            }

            if (!m_inputState) {
                m_inputState = std::make_shared<InputState>();
            }
        }catch (const std::runtime_error &e){
            std::cerr << "Failure to init game engine: " << e.what() << std::endl;
            return false;
        }catch (...) { 
            // Catch-all handler for any other exception type
            std::cerr << "Caught an unknown exception during game engine initialization." << std::endl;
            return false;
        }
        return true;
    }


    /**
     * @brief method to start mainloop
     */

    void GameEngine::run() {
        using clock = std::chrono::steady_clock;
        using namespace std::chrono_literals;

        const double targetDelta = 1.0 / 60.0; // 60 FPS target
        auto lastTime = clock::now();

        m_running = true;

        while (m_running) {
            auto currentTime = clock::now();
            std::chrono::duration<double> elapsed = currentTime - lastTime;
            double deltaTime = elapsed.count();
            lastTime = currentTime;

            tick(static_cast<float>(deltaTime));

            // Frame limiting (avoid CPU spin)
            auto frameDuration = clock::now() - currentTime;
            double frameTime = frameDuration.count();
            if (frameTime < targetDelta) {
                auto sleepDuration = std::chrono::duration<double>(targetDelta - frameTime);
                std::this_thread::sleep_for(std::chrono::duration_cast<std::chrono::milliseconds>(sleepDuration));
            }
        }
    }

    void GameEngine::tick(float dt) {
        handleEvents();
        update(dt);
        render();
    }

    /***************************** Main Private Methods *****************************/
    /**
     * @brief method to pool event before updating
     */
    void GameEngine::handleEvents() {
        if (m_inputMap && m_rawInput && m_inputState){
            // m_rawInput->beginFrame();       // optional depending on backend
            m_inputState->beginFrame();
            m_inputMap->updateFromRawInput(m_rawInput, m_inputState);
            if (m_rawInput->isQuitRequested()) stop();
        }
    }

    /**
     * @brief method to pool event before updating
     * 
     * @param dt, the delta time since last update
     */
    void GameEngine::update(float dt) {
        // Hold the scene so setScene() cannot destroy it during its own update.
        if (auto scene = getCurrentScene()) {
            struct Guard {
                bool& flag;
                explicit Guard(bool& value) : flag(value) { flag = true; }
                ~Guard() { flag = false; }
            } guard(m_updating);
            scene->update(dt);
        }
        if (m_pendingScene) {
            const std::string name = std::move(*m_pendingScene);
            m_pendingScene.reset();
            changeScene(name);
        }
    }

    /**
     * @brief the render method
     */
    void GameEngine::render() {
        m_renderManager->clear();
        if (auto scene = getCurrentScene()) {
            m_renderManager->render(scene);
        }
        m_renderManager->show();
    }


} // namespace retronomicon::core
