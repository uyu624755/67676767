#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>

using namespace geode::prelude;

class $modify(CreatorRuntimeEditorUI, EditorUI) {
    void updateZoom(float zoom) {
        if (Mod::get()->getSettingValue<bool>("free-scroll")) {
            zoom = std::clamp(zoom, 0.05f, 100.f);
        }
        EditorUI::updateZoom(zoom);
    }
};

class $modify(CreatorRuntimeEditorLayer, LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) return false;
        if (Mod::get()->getSettingValue<bool>("custom-star-rating") && level) {
            level->m_starsRequested = 10;
        }
        if (Mod::get()->getSettingValue<bool>("default-song-bypass") && level) {
            level->m_songID = 1;
        }
        return true;
    }

    bool saveLevel() {
        if (Mod::get()->getSettingValue<bool>("reset-percent-on-save") && this->m_level) {
            this->m_level->setNormalPercent(0);
        }
        return LevelEditorLayer::saveLevel();
    }

    cocos2d::CCArray* createObjectsFromString(std::string const& str, bool noUndo, bool noLimit) {
        if (Mod::get()->getSettingValue<bool>("custom-object-limit")) {
            noLimit = true;
        }
        return LevelEditorLayer::createObjectsFromString(str, noUndo, noLimit);
    }

    void postUpdate(float dt) {
        auto mod = Mod::get();
        if (this->m_player1) {
            if (mod->getSettingValue<bool>("editor-wave-trail") && this->m_player1->m_waveTrail) {
                this->m_player1->m_waveTrail->setVisible(true);
            }
            if (mod->getSettingValue<bool>("editor-ghost-trail") && this->m_player1->m_ghostTrail) {
                this->m_player1->m_ghostTrail->setVisible(true);
            }
            if (mod->getSettingValue<bool>("smooth-trail") && this->m_player1->m_regularTrail) {
                this->m_player1->m_regularTrail->setVisible(true);
            }
        }
        LevelEditorLayer::postUpdate(dt);
    }
};
