#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/EndLevelLayer.hpp>

using namespace geode::prelude;

class $modify(ExtraPlayerObject, PlayerObject) {
    void setVisible(bool visible) {
        if (Mod::get()->getSettingValue<bool>("force-player-visibility")) {
            visible = true;
        }
        PlayerObject::setVisible(visible);
    }
};

class $modify(NoGlowGameObject, GameObject) {
    void setGlowColor(cocos2d::ccColor3B const& color) {
        if (Mod::get()->getSettingValue<bool>("no-glow")) return;
        GameObject::setGlowColor(color);
    }
};

class $modify(ExtraEndLevelLayer, EndLevelLayer) {
    void showLayer(bool instant) {
        if (Mod::get()->getSettingValue<bool>("fast-end-screen")) instant = true;
        EndLevelLayer::showLayer(instant);
    }
};
