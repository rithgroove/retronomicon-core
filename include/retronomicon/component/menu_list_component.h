#pragma once

#include "retronomicon/component/component.h"
#include "retronomicon/component/text_label_component.h"
#include "retronomicon/graphics/color.h"

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

namespace retronomicon::component {

    /**
     * @brief A list of choices with one selected.
     *
     * The component tracks the selection and reports the chosen item. The labels belong to
     * other entities, which place and draw them. MenuSystem moves the selection from input.
     *
     * @code
     * auto menu = entity->addComponent<MenuListComponent>();
     * menu->setColors(white, yellow);
     * menu->addItem(startLabel);
     * menu->addItem(exitLabel);
     * menu->setOnChosen([](std::size_t index) { ... });
     * @endcode
     */
    class MenuListComponent : public Component {
    public:
        using ChosenCallback = std::function<void(std::size_t index)>;

        /// Colors for labels. A null color leaves labels in that state unchanged.
        void setColors(std::shared_ptr<graphics::Color> idle,
                       std::shared_ptr<graphics::Color> selected,
                       std::shared_ptr<graphics::Color> disabled = nullptr);

        /**
         * @brief Add an item at the end. The first enabled item starts selected.
         *
         * @param label   Label to recolor with the selection, or null.
         * @param enabled Whether the item can be selected and chosen.
         * @return Index of the item.
         */
        std::size_t addItem(std::shared_ptr<TextLabelComponent> label = nullptr, bool enabled = true);

        /// Remove every item, for example before showing other choices.
        void clear();

        std::size_t getItemCount() const { return m_items.size(); }

        /// Disabling the selected item selects the next enabled one.
        void setEnabled(std::size_t index, bool enabled);
        bool isEnabled(std::size_t index) const;

        /// Whether any item can be chosen.
        bool hasSelection() const { return isEnabled(m_selected); }

        /// Index of the selected item. Meaningless without hasSelection().
        std::size_t getSelected() const { return m_selected; }

        /// Select an item. Returns false if it is missing or disabled.
        bool select(std::size_t index);

        /// Move to the next or previous enabled item, wrapping at the ends.
        void selectNext() { move(1); }
        void selectPrevious() { move(m_items.size() - 1); }

        /// Report the selected item to the callback. Returns false if nothing is selected.
        bool choose();

        /// The callback may change this menu or remove it from the scene.
        void setOnChosen(ChosenCallback callback) { m_onChosen = std::move(callback); }

    private:
        struct Item {
            std::shared_ptr<TextLabelComponent> label;
            bool enabled = true;
        };

        void move(std::size_t step);
        void recolor();

        std::vector<Item> m_items;
        std::size_t m_selected = 0;
        ChosenCallback m_onChosen;
        std::shared_ptr<graphics::Color> m_idleColor;
        std::shared_ptr<graphics::Color> m_selectedColor;
        std::shared_ptr<graphics::Color> m_disabledColor;
    };

} // namespace retronomicon::component
