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

    void unlockAllLayers() {
        if (Mod::get()->getSettingValue<bool>("level-edit")) {
            EditorUI::unlockAllLayers();
            return;
        }
        EditorUI::unlockAllLayers();
    }
};

class $modify(CreatorRuntimeEditorLayer, LevelEditorLayer) {
    bool init(GJGameLevel* level, bool) {
        if (!LevelEditorLayer::init(level, false)) return false;
        if (Mod::get()->getSettingValue<bool>("custom-star-rating") && level) {
            level->m_starsRequested = 10;
        }
        if (Mod::get()->getSettingValue<bool>("default-song-bypass") && level) {
            level->m_songID = 1;
        }
        return true;
    }
};
