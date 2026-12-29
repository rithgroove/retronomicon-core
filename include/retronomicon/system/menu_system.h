#pragma once

#include "retronomicon/input/input_state.h"
#include "retronomicon/system/system.h"

#include <memory>

namespace retronomicon::system {

    /**
     * @brief Drives every visible MenuListComponent from the menu actions.
     *
     * Each press of "up" or "down" moves the selection once, and "confirm" chooses the
     * selected item. InputMap::bindMenuActions() binds keys to them. A hidden entity's
     * menus ignore input.
     */
    class MenuSystem : public System {
    public:
        explicit MenuSystem(std::shared_ptr<input::InputState> state) : m_inputState(std::move(state)) {}

        void update(float dt, std::weak_ptr<Entity> entity) override;

    private:
        std::shared_ptr<input::InputState> m_inputState;
    };

} // namespace retronomicon::system
