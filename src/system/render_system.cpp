#include "retronomicon/system/render_system.h"
#include "retronomicon/component/camera_component.h"
#include "retronomicon/component/clip_component.h"
#include "retronomicon/component/renderable.h"
#include "retronomicon/component/screen_space_component.h"
#include "retronomicon/entity/entity.h"

#include <algorithm>
#include <vector>

namespace retronomicon::system {
namespace {
using namespace retronomicon::component;
using graphics::renderer::RenderingServer;

struct SceneViews {
    std::vector<std::shared_ptr<CameraComponent>> cameras;
    std::vector<const entity::Entity*> screenRoots;
};

void collect(entity::Entity& entity, SceneViews& views) {
    if (!entity.isVisible()) return;
    if (entity.hasComponent<CameraComponent>()) {
        auto camera = entity.getComponent<CameraComponent>();
        if (camera->isEnabled()) views.cameras.push_back(std::move(camera));
    }
    if (entity.hasComponent<ScreenSpaceComponent>()) {
        views.screenRoots.push_back(&entity);
        return;
    }
    for (const auto& child : entity.getChildren()) collect(*child, views);
}

void submitTree(const entity::Entity& entity, RenderingServer& server, bool skipScreenSpace) {
    if (!entity.isVisible()) return;
    if (skipScreenSpace && entity.hasComponent<ScreenSpaceComponent>()) return;

    const bool clipped = entity.hasComponent<ClipComponent>();
    if (clipped) {
        // Component lookup is not const, although it does not change the entity.
        server.pushClip(const_cast<entity::Entity&>(entity).getComponent<ClipComponent>()->getArea());
    }
    for (const auto& component : entity.getRenderables()) {
        if (component->isVisible()) component->submit(server);
    }
    for (const auto& child : entity.getChildren()) {
        submitTree(*child, server, skipScreenSpace);
    }
    if (clipped) server.popClip();
}
} // namespace

void RenderSystem::submit(const entity::Entity& entity, RenderingServer& server) {
    submitTree(entity, server, false);
}

void RenderSystem::submitScene(const entity::Entity& root, RenderingServer& server) {
    SceneViews views;
    collect(const_cast<entity::Entity&>(root), views);
    std::stable_sort(views.cameras.begin(), views.cameras.end(),
        [](const auto& a, const auto& b) { return a->getOrder() < b->getOrder(); });

    if (views.cameras.empty()) submitTree(root, server, true);
    const math::Vec2 size(server.getWidth(), server.getHeight());
    for (const auto& camera : views.cameras) {
        server.beginView(camera->getCamera(), camera->getArea(size));
        submitTree(root, server, true);
    }

    if (views.screenRoots.empty()) return;
    server.beginView({});
    for (const auto* entity : views.screenRoots) submitTree(*entity, server, false);
}

} // namespace retronomicon::system
