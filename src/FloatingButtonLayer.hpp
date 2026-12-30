#pragma once

#include <Geode/Geode.hpp>

namespace cocos2d {
    class CCScene;
}

/// Persistent layer that shows the small floating "67676767" button used to
/// toggle the overlay menu. One instance lives on the current scene.
/// Supports tap to open, drag to move and persists the position in mod save data.
class FloatingButtonLayer : public cocos2d::CCLayer {
public:
    static FloatingButtonLayer* create();

    /// Attach a floating button layer to a scene if it doesn't have one yet.
    static void attachToScene(cocos2d::CCScene* scene);

    /// Live updates from the mod settings.
    static void setShownForCurrent(bool shown);
    static void setScaleForCurrent(float scale);

    ~FloatingButtonLayer() override;

protected:
    FloatingButtonLayer() = default;
    bool init() override;
    void registerWithTouchDispatcher() override;
    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;

    void applyShown(bool shown);
    void applyButtonScale(float scale);
    void refreshPosition();
    cocos2d::CCRect buttonRect() const;
    void clampPosition(cocos2d::CCPoint& pos) const;

    cocos2d::CCNode* m_button = nullptr;
    geode::NineSlice* m_bg = nullptr;
    geode::Label* m_label = nullptr;
    float m_buttonScale = 1.f;
    cocos2d::CCPoint m_touchOffset = {0.f, 0.f};
    bool m_dragging = false;
    bool m_moved = false;

    static inline FloatingButtonLayer* s_current = nullptr;
};
