#include "retronomicon/input/key_name.h"

#include <array>

namespace retronomicon::input {

    namespace {
        constexpr std::size_t keyCount = static_cast<std::size_t>(Key::Count);

        // In the order of the enum.
        constexpr std::array<const char*, keyCount> names{
            "",
            "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M",
            "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z",
            "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
            "F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "F10", "F11", "F12",
            "Left Shift", "Right Shift", "Left Ctrl", "Right Ctrl", "Left Alt", "Right Alt",
            "Left Super", "Right Super",
            "Up", "Down", "Left", "Right",
            "Space", "Enter", "Escape", "Tab", "Backspace", "Delete", "Insert", "Home", "End",
            "Page Up", "Page Down",
            "-", "+", ",", ".", "/", ";", "'", "[", "]", "\\", "`",
            "Num 0", "Num 1", "Num 2", "Num 3", "Num 4", "Num 5", "Num 6", "Num 7", "Num 8", "Num 9",
            "Num +", "Num -", "Num *", "Num /", "Num Enter", "Num .",
            "Mouse Left", "Mouse Right", "Mouse Middle",
            "Pad A", "Pad B", "Pad X", "Pad Y", "Pad Up", "Pad Down", "Pad Left", "Pad Right",
            "Pad L1", "Pad R1", "Pad L2", "Pad R2", "Pad Select", "Pad Start", "Pad Menu",
        };
    }

    std::string keyName(Key key) {
        const auto index = static_cast<std::size_t>(key);
        return index < keyCount ? names[index] : "";
    }

    Key keyFromName(const std::string& name) {
        for (std::size_t i = 1; i < keyCount; ++i) {
            if (name == names[i]) return static_cast<Key>(i);
        }
        return Key::Unknown;
    }

} // namespace retronomicon::input
