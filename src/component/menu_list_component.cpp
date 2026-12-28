#include "retronomicon/component/menu_list_component.h"

namespace retronomicon::component {

    void MenuListComponent::setColors(std::shared_ptr<graphics::Color> idle,
                                      std::shared_ptr<graphics::Color> selected,
                                      std::shared_ptr<graphics::Color> disabled) {
        m_idleColor = std::move(idle);
        m_selectedColor = std::move(selected);
        m_disabledColor = std::move(disabled);
        recolor();
    }

    std::size_t MenuListComponent::addItem(std::shared_ptr<TextLabelComponent> label, bool enabled) {
        const bool first = enabled && !hasSelection();
        m_items.push_back({std::move(label), enabled});
        const auto index = m_items.size() - 1;
        if (first) m_selected = index;
        recolor();
        return index;
    }

    void MenuListComponent::clear() {
        m_items.clear();
        m_selected = 0;
    }

    void MenuListComponent::setEnabled(std::size_t index, bool enabled) {
        if (index >= m_items.size()) return;
        const bool hadSelection = hasSelection();
        m_items[index].enabled = enabled;
        if (enabled && !hadSelection) m_selected = index;
        if (!enabled && index == m_selected) selectNext();
        recolor();
    }

    bool MenuListComponent::isEnabled(std::size_t index) const {
        return index < m_items.size() && m_items[index].enabled;
    }

    bool MenuListComponent::select(std::size_t index) {
        if (!isEnabled(index)) return false;
        m_selected = index;
        recolor();
        return true;
    }

    bool MenuListComponent::choose() {
        if (!hasSelection()) return false;
        // Copy the callback, because it may replace itself.
        const auto callback = m_onChosen;
        if (callback) callback(m_selected);
        return true;
    }

    void MenuListComponent::move(std::size_t step) {
        const auto count = m_items.size();
        for (std::size_t i = 1; i < count; ++i) {
            const auto index = (m_selected + i * step) % count;
            if (select(index)) return;
        }
    }

    void MenuListComponent::recolor() {
        for (std::size_t i = 0; i < m_items.size(); ++i) {
            const auto& item = m_items[i];
            const auto& color = !item.enabled ? m_disabledColor
                              : i == m_selected ? m_selectedColor : m_idleColor;
            if (item.label && color) item.label->setColor(color);
        }
    }

} // namespace retronomicon::component
