#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/EndLevelLayer.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(ExtraPlayerObject, PlayerObject) {
    void setVisible(bool visible) {
        if (Mod::get()->getSettingValue<bool>("force-player-visibility")) {
            visible = true;
        }
        PlayerObject::setVisible(visible);
    }

    void setRotation(float rotation) {
        if (Mod::get()->getSettingValue<bool>("no-player-rotation")) {
            rotation = 0.f;
        }
        PlayerObject::setRotation(rotation);
    }

    void playSpawnEffect() {
        if (Mod::get()->getSettingValue<bool>("no-respawn-blink")) return;
        PlayerObject::playSpawnEffect();
    }

    void spawnCircle() {
        if (Mod::get()->getSettingValue<bool>("no-respawn-blink")) return;
        PlayerObject::spawnCircle();
    }

    void spawnCircle2() {
        if (Mod::get()->getSettingValue<bool>("no-respawn-blink")) return;
        PlayerObject::spawnCircle2();
    }
};

class $modify(ExtraInvisibleGameObject, GameObject) {
    void setVisible(bool visible) {
        if (Mod::get()->getSettingValue<bool>("no-invisible-objects") &&
            this->m_isInvisible) {
            visible = true;
        }
        if (Mod::get()->getSettingValue<bool>("hide-triggers") &&
            this->m_isTrigger) {
            visible = false;
        }
        GameObject::setVisible(visible);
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

class $modify(ExtraEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;
        if (Mod::get()->getSettingValue<bool>("hide-editor-ui")) {
            this->setVisible(false);
        }
        return true;
    }
};
