#include "retronomicon/input/input_map.h"

namespace retronomicon::input {

    void InputMap::updateFromRawInput(std::shared_ptr<RawInput> raw, std::shared_ptr<InputState> state) const
    {

        // --- Actions ---
        // An action is active while any of its keys is pressed.
        std::unordered_map<std::string, bool> actions;
        for (const auto& [key, actionName] : m_actionBindings) {
            bool& active = actions[actionName];
            active = raw->isKeyPressed(key) || active;
        }
        for (const auto& [actionName, active] : actions) {
            state->setAction(actionName, active);
        }

        // --- Axes ---
        for (const auto& [axisName, bindings] : m_axisBindings) {
            float value = 0.f;

            for (const auto& [key, weight] : bindings) {
                if (raw->isKeyPressed(key)) {
                    value += weight;
                }
            }

            state->setAxis(axisName, value);
        }
    }

} // namespace retronomicon::input
