#include "retronomicon/manager/render_manager.h"
#include "retronomicon/system/render_system.h"
#include <utility>

namespace retronomicon::manager {

RenderManager::RenderManager(std::shared_ptr<IRenderer> renderer)
    : m_renderer(std::move(renderer)) {
    // GameEngine::init validates missing renderers before the first frame.
    if (m_renderer) {
        m_server = std::make_unique<graphics::renderer::RenderingServer>(*m_renderer);
    }
}

void RenderManager::clear() {
    if (m_server) m_server->beginFrame();
}

void RenderManager::render(std::weak_ptr<entity::Entity> root) {
    if (auto entity = root.lock(); entity && m_server) {
        system::RenderSystem::submitScene(*entity, *m_server);
    }
}

void RenderManager::show() {
    if (m_server) m_server->endFrame();
}

} // namespace retronomicon::manager
