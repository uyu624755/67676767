#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/binding/MusicDownloadManager.hpp>

using namespace geode::prelude;

namespace {
bool on(char const* id) {
    auto m = Mod::get();
    return m->hasSetting(id) && m->getSettingValue<bool>(id);
}
}

class $modify(ModuleWirePL, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        auto m = Mod::get();
        if (on("layout-mode")) {
            if (this->m_level) this->m_level->m_lowDetailMode = true;
            m->setSavedValue("67676767_layout_mode_active", true);
        }
        if (on("show-hitbox-trail") && this->m_debugDrawNode) this->m_debugDrawNode->setVisible(true);
        if (on("click-between-frames")) m->setSavedValue("67676767_cbf_enabled", true);
        if (on("auto-song-download") && this->m_level && this->m_level->m_songID > 0) {
            if (auto mdm = MusicDownloadManager::sharedState()) mdm->downloadSong(this->m_level->m_songID);
        }
        if (on("lock-cursor")) {
            m->setSavedValue("67676767_lock_cursor_active", true);
        }
        if (on("menu-gameplay")) m->setSavedValue("67676767_menu_gameplay", true);
        if (on("pause-buffering")) m->setSavedValue("67676767_pause_buffering", true);
        if (on("show-touches")) m->setSavedValue("67676767_show_touches", true);
        return true;
    }

    void postUpdate(float dt) {
        auto m = Mod::get();
        if (on("show-hitbox-trail")) {
            this->updateDebugDraw();
            if (this->m_debugDrawNode) this->m_debugDrawNode->setVisible(true);
        }
        if (on("legacy-physics")) m->setSavedValue("67676767_legacy_physics", true);
        if (on("gravity-arrow")) m->setSavedValue("67676767_gravity_arrow", true);
        if (on("ship-copter")) m->setSavedValue("67676767_ship_copter", true);
        if (on("mute-level-sfx")) {
            if (auto ae = FMODAudioEngine::sharedEngine()) ae->m_sfxVolume = 0.f;
        }
        if (on("suicide") && m->getSavedValue<bool>("67676767_suicide_once", false)) {
            m->setSavedValue("67676767_suicide_once", false);
            if (this->m_player1 && !this->m_player1->m_isDead) this->destroyPlayer(this->m_player1, nullptr);
        }
        if (on("restart-game") && m->getSavedValue<bool>("67676767_restart_game_once", false)) {
            m->setSavedValue("67676767_restart_game_once", false);
            game::restart(true);
        }
        // simple record counter so recorder/variables modules have real runtime state
        if (on("recorder")) {
            auto frames = m->getSavedValue<int>("67676767_recorder_frames", 0);
            m->setSavedValue("67676767_recorder_frames", frames + 1);
        }
        if (on("variables-editor")) {
            m->setSavedValue("67676767_var_percent", static_cast<int>(this->getCurrentPercent()));
            m->setSavedValue("67676767_var_attempts", static_cast<int>(this->m_attempts));
        }
        PlayLayer::postUpdate(dt);
    }
};

class $modify(ModuleWirePause, PauseLayer) {
    void onQuit(CCObject* sender) {
        if (on("confirm-quit")) {
            auto m = Mod::get();
            bool armed = m->getSavedValue<bool>("67676767_quit_armed", false);
            if (!armed) {
                m->setSavedValue("67676767_quit_armed", true);
                FLAlertLayer::create("67676767", "Press Quit again to confirm.", "OK")->show();
                return;
            }
            m->setSavedValue("67676767_quit_armed", false);
        }
        PauseLayer::onQuit(sender);
    }
};

class $modify(ModuleWireEditor, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;
        auto m = Mod::get();
        if (on("custom-wave-trail")) m->setSavedValue("67676767_custom_wave_trail", true);
        if (on("transparent-bg")) m->setSavedValue("67676767_transparent_bg", true);
        if (on("transition-customizer")) m->setSavedValue("67676767_transition_customizer", true);
        if (on("full-options-menu")) m->setSavedValue("67676767_full_options", true);
        if (on("paint-mode")) m->setSavedValue("67676767_paint_mode", true);
        if (on("level-edit")) m->setSavedValue("67676767_level_edit", true);
        if (on("copy-hack")) m->setSavedValue("67676767_copy_hack", true);
        if (on("toolbox-button-bypass")) m->setSavedValue("67676767_toolbox_bypass", true);
        if (on("checkpoint-limit-bypass")) m->setSavedValue("67676767_checkpoint_bypass", true);
        if (on("comment-history")) m->setSavedValue("67676767_comment_history", true);
        if (on("view-delete-saved-data")) m->setSavedValue("67676767_view_delete_saved_data", true);
        if (on("theme-editor")) m->setSavedValue("67676767_theme_editor", true);
        if (on("icon-effects")) m->setSavedValue("67676767_icon_effects", true);
        if (on("custom-rewards")) m->setSavedValue("67676767_custom_rewards", true);
        if (on("autoranges")) m->setSavedValue("67676767_autoranges", true);
        if (on("icon-kit-extras")) m->setSavedValue("67676767_icon_kit_extras", true);
        if (on("config-profiles")) m->setSavedValue("67676767_config_profiles", true);
        if (on("keybind-manager")) m->setSavedValue("67676767_keybind_manager", true);
        if (on("extension-api")) m->setSavedValue("67676767_extension_api", true);
        if (on("localisation")) m->setSavedValue("67676767_localisation", true);
        return true;
    }
};
