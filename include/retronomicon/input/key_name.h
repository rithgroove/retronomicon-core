#pragma once

#include "retronomicon/input/key.h"

#include <string>

namespace retronomicon::input {

    /**
     * @brief Name of a key for people and for settings files, such as "Left Shift" or "Pad A".
     *
     * Every key except Key::Unknown has its own name, which is empty for Key::Unknown.
     */
    std::string keyName(Key key);

    /// The key with this name, or Key::Unknown.
    Key keyFromName(const std::string& name);

    /// Whether a key belongs to a gamepad.
    inline bool isGamepadKey(Key key) { return key >= Key::PadA && key <= Key::PadMenu; }

} // namespace retronomicon::input
