#include "retronomicon/input/key_name.h"
#include <catch2/catch_test_macros.hpp>

#include "retronomicon/input/input_map.h"
#include "retronomicon/input/input_state.h"
#include "retronomicon/input/raw_input.h"

#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

using retronomicon::input::InputMap;
using retronomicon::input::keyFromName;
using retronomicon::input::keyName;
using retronomicon::input::Key;

class FakeKeys : public retronomicon::input::RawInput {
public:
    void poll() override {}
    void clear() override { pressed.clear(); }
    const std::vector<std::string>& getEvents() const override { return m_events; }
    bool isKeyPressed(Key key) const override { return pressed.count(key) > 0; }
    int getMouseX() const override { return 0; }
    int getMouseY() const override { return 0; }
    unsigned int getMouseButtons() const override { return 0; }

    std::unordered_set<Key> pressed;

private:
    std::vector<std::string> m_events;
};

} // namespace

TEST_CASE("Keys bound to the same action all trigger it", "[input]") {
    auto keys = std::make_shared<FakeKeys>();
    auto map = std::make_shared<retronomicon::input::InputMap>();
    map->bindAction(Key::Space, "confirm");
    map->bindAction(Key::Enter, "confirm");
    auto state = std::make_shared<retronomicon::input::InputState>(keys, map);
    const auto frame = [&](std::unordered_set<Key> pressed) {
        keys->pressed = std::move(pressed);
        state->beginFrame();
        map->updateFromRawInput(keys, state);
    };

    for (Key key : {Key::Space, Key::Enter}) {
        frame({key});
        REQUIRE(state->wasActionJustPressed("confirm"));
        frame({});
        REQUIRE(state->wasActionJustReleased("confirm"));
    }

    frame({Key::Space, Key::Enter});
    REQUIRE(state->wasActionJustPressed("confirm"));

    // Releasing one key keeps the action active, whichever key it is.
    for (Key key : {Key::Space, Key::Enter}) {
        frame({key});
        REQUIRE(state->isActionActive("confirm"));
        REQUIRE_FALSE(state->wasActionJustPressed("confirm"));
        REQUIRE_FALSE(state->wasActionJustReleased("confirm"));
    }

    frame({});
    REQUIRE(state->wasActionJustReleased("confirm"));
    frame({});
    REQUIRE_FALSE(state->wasActionJustReleased("confirm"));
}

TEST_CASE("A key triggers every action it is bound to", "[input]") {
    auto keys = std::make_shared<FakeKeys>();
    retronomicon::input::InputMap map;
    map.bindAction(Key::Escape, "back");
    map.bindAction(Key::Escape, "pause");
    map.bindAction(Key::Escape, "pause"); // Binding twice changes nothing.
    map.bindAction(Key::PadB, "back");
    REQUIRE(map.getActionBindings().at(Key::Escape).size() == 2);
    auto state = std::make_shared<retronomicon::input::InputState>();
    const auto frame = [&](std::unordered_set<Key> pressed) {
        keys->pressed = std::move(pressed);
        state->beginFrame();
        map.updateFromRawInput(keys, state);
    };

    frame({Key::Escape});
    REQUIRE(state->wasActionJustPressed("back"));
    REQUIRE(state->wasActionJustPressed("pause"));
    frame({Key::PadB});
    REQUIRE(state->isActionActive("back"));
    REQUIRE_FALSE(state->isActionActive("pause"));

    // Rebinding a held key releases the actions it no longer triggers.
    frame({Key::Escape});
    map.unbindActions(Key::Escape);
    map.bindAction(Key::Escape, "menu");
    frame({Key::Escape});
    REQUIRE(state->isActionActive("menu"));
    REQUIRE_FALSE(state->isActionActive("back"));
    REQUIRE_FALSE(state->isActionActive("pause"));
}

TEST_CASE("Every key has its own name", "[input]") {
    std::unordered_set<std::string> names;
    for (int i = 1; i < int(Key::Count); ++i) {
        CAPTURE(i);
        const auto name = keyName(Key(i));
        REQUIRE_FALSE(name.empty());
        REQUIRE(names.insert(name).second);
        REQUIRE(keyFromName(name) == Key(i));
    }
    REQUIRE(keyName(Key::Z) == "Z");
    REQUIRE(keyName(Key::F12) == "F12");
    REQUIRE(keyName(Key::PageDown) == "Page Down");
    REQUIRE(keyName(Key::NumpadDecimal) == "Num .");
    REQUIRE(keyName(Key::PadMenu) == "Pad Menu");
    REQUIRE(keyName(Key::Unknown).empty());
    REQUIRE(keyFromName("") == Key::Unknown);
    REQUIRE(keyFromName("nothing") == Key::Unknown);
}

TEST_CASE("Unbinding an action keeps the other actions of its keys", "[input]") {
    InputMap map;
    map.bindAction(Key::Space, "jump");
    map.bindAction(Key::Space, "confirm");
    map.bindAction(Key::Z, "jump");
    map.unbindAction("jump");
    REQUIRE(map.getActionBindings().at(Key::Space) == std::vector<std::string>{"confirm"});
    REQUIRE(map.getActionBindings().at(Key::Z).empty());
}
