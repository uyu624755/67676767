#include <Geode/Geode.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/GameManager.hpp>

using namespace geode::prelude;

class $modify(CreatorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        if (Mod::get()->getSettingValue<bool>("free-scroll")) {
            this->setScale(std::clamp(this->getScale(), 0.1f, 2.0f));
        }
        return true;
    }
};

class $modify(CreatorGameManager, GameManager) {
    bool getGameVariable(char const* key) {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("unlock-icons") || mod->getSettingValue<bool>("unlock-all-icons")) {
            if (std::string_view(key).starts_with("001") || std::string_view(key).starts_with("002")) {
                return true;
            }
        }
        if ((mod->getSettingValue<bool>("unlock-main-levels") ||
             mod->getSettingValue<bool>("main-level-bypass")) &&
            std::string_view(key).starts_with("010")) {
            return true;
        }
        return GameManager::getGameVariable(key);
    }
};
