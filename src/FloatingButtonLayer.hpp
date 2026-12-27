#pragma once

#include <Geode/Geode.hpp>

namespace cocos2d {
    class CCScene;
}

/// Persistent layer that shows the small floating "67676767" button used to
/// toggle the overlay menu. One instance lives on the current scene.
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

    void applyShown(bool shown);
    void applyScale(float scale);
    void refreshPosition();

    geode::Button* m_button = nullptr;
    float m_buttonScale = 1.f;

    static inline FloatingButtonLayer* s_current = nullptr;
};
