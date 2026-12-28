#pragma once

#include <memory>
#include <unordered_map>
#include <string>

#include <retronomicon/scene/scene.h>

namespace retronomicon::scene {

    /**
     * @brief Manages all scenes in the engine and handles scene transitions.
     *
     * The SceneManager stores named scene instances and provides:
     *  - registering scenes (`registerScene`)
     *  - retrieving scenes (`getScene`)
     *  - switching scenes (`changeScene`)
     *  - storing the currently active scene
     *
     * Scene lifecycle expectations:
     *  - When switching scenes, the previous scene's `shutdown()` is called.
     *  - The new scene’s `start()` method is called before use.
     *  - Requesting the active scene shuts it down and starts it again.
     */
    class SceneManager {
    public:
        SceneManager() = default;

        /**
         * @brief Register a scene with a unique string identifier.
         *
         * @param name  Name used to reference this scene (e.g., "menu", "gameplay").
         * @param scene Shared pointer to the scene instance.
         */
        void registerScene(const std::string& name, std::shared_ptr<Scene> scene);

        /**
         * @brief Retrieve a previously registered scene by name.
         *
         * @param name Scene identifier.
         * @return Shared pointer to the scene, or nullptr if not found.
         */
        std::shared_ptr<Scene> getScene(const std::string& name) const;

        /**
         * @brief Switch to a named scene, handling shutdown/start transitions.
         *
         * Steps:
         *  1. Look up the new scene by name. An unknown name changes nothing.
         *  2. Shutdown the current scene (if one exists).
         *  3. Call the new scene's `start()` method, or `reset()` if it is already
         *     initialized and requires a reset.
         *  4. Mark it as the active scene.
         *
         * Do not call this while the current scene updates. Use
         * GameEngine::changeScene(), which waits for the update to finish.
         *
         * @param name Scene identifier to switch to.
         * @return The newly activated scene, or nullptr if not found.
         */
        std::shared_ptr<Scene> changeScene(const std::string& name);

        /**
         * @brief Set the active scene without starting it or shutting down the previous one.
         */
        void setCurrentScene(std::shared_ptr<Scene> scene) noexcept;

        /**
         * @brief Get the currently active scene.
         *
         * @return Shared pointer to the active scene, or nullptr if none active.
         */
        std::shared_ptr<Scene> getCurrentScene() const;

    private:
        std::unordered_map<std::string, std::shared_ptr<Scene>> m_scenes; ///< Registered scenes.
        std::shared_ptr<Scene> m_currentScene = nullptr;                   ///< Current active scene.
    };

} // namespace retronomicon::scene
