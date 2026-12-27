#pragma once

#include <Geode/Geode.hpp>

#include "Module.hpp"

#include <string>
#include <vector>

/// Full-screen in-game overlay that lists all registered modules.
/// Geode-native widgets only (no ImGui), touch-first for iOS/Android.
class MenuOverlay : public cocos2d::CCLayerColor {
public:
    static MenuOverlay* create();

    static bool isOpen();
    static void open();
    static void close();
    static void toggle();

    /// Called from the SceneEvent listener before the next scene is shown.
    static void onSceneChanged();

    /// Apply a live change of the "menu-ui-scale" setting.
    static void setUiScaleForCurrent(float scale);

protected:
    enum class Filter {
        All,
        Favourites,
        Category,
    };

    struct FilterButton {
        Filter filter = Filter::All;
        ModuleCategory category = ModuleCategory::System;
        geode::Button* button = nullptr;
        geode::NineSlice* bg = nullptr;
    };

    MenuOverlay() = default;
    ~MenuOverlay() override;

    bool init() override;
    void registerWithTouchDispatcher() override;
    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void keyDown(cocos2d::enumKeyCodes key, double ts) override;
    void keyBackClicked() override;

    void buildUi(cocos2d::CCSize const& winSize);
    geode::Button* makeSidebarButton(Filter filter, ModuleCategory category, std::string const& text, float x, float y);
    void updateFilterButtons();
    cocos2d::CCNode* makeRow(Module* module);
    bool matchesFilter(Module* module) const;
    void selectFilter(Filter filter, ModuleCategory category);
    void rebuildList();
    void requestRebuild();
    void closeAsync();
    void closeSelf();

    cocos2d::CCNode* m_panel = nullptr;
    geode::ScrollLayer* m_list = nullptr;
    geode::TextInput* m_search = nullptr;
    geode::Label* m_countLabel = nullptr;

    Filter m_filter = Filter::All;
    ModuleCategory m_category = ModuleCategory::System;
    std::string m_query;
    bool m_rebuildQueued = false;
    bool m_closed = false;

    float m_panelW = 470.f;
    float m_panelH = 300.f;
    float m_sidebarW = 86.f;
    float m_listX = 98.f;
    float m_listW = 366.f;
    float m_listH = 228.f;
    float m_headerH = 30.f;

    std::vector<FilterButton> m_filterButtons;

    static inline MenuOverlay* s_open = nullptr;
};
