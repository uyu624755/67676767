#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/EditLevelLayer.hpp>
#include <Geode/modify/CCTextInputNode.hpp>
#include <Geode/modify/SliderTouchLogic.hpp>
#include <Geode/binding/GameStatsManager.hpp>
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/binding/GJGameLevel.hpp>

using namespace geode::prelude;

class $modify(RBPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("no-copy-mark") && this->m_level) {
            this->m_level->m_originalLevel = 0;
        }
        if (mod->getSettingValue<bool>("anticheat-bypass")) {
            this->m_isTestMode = false;
        }
        return true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("anticheat-bypass")) {
            this->m_isTestMode = false;
        }
        if (mod->getSettingValue<bool>("no-copy-mark") && this->m_level) {
            this->m_level->m_originalLevel = 0;
        }
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if (Mod::get()->getSettingValue<bool>("anticheat-bypass")) {
            this->m_isTestMode = false;
        }
    }
};

class $modify(RBPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        if (!Mod::get()->getSettingValue<bool>("uncomplete-level")) return;
        auto menu = this->getChildByIDRecursive("right-button-menu");
        if (!menu) return;
        auto spr = ButtonSprite::create("Unc");
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(RBPauseLayer::onUncompleteLevel));
        btn->setID("uncomplete-level-btn"_spr);
        menu->addChild(btn);
        menu->updateLayout();
    }

    void onUncompleteLevel(CCObject*) {
        auto pl = PlayLayer::get();
        if (!pl || !pl->m_level) return;
        GameStatsManager::sharedState()->uncompleteLevel(pl->m_level);
        pl->m_level->m_normalPercent = 0;
        pl->m_level->m_practicePercent = 0;
        pl->m_level->m_newNormalPercent2 = 0;
        auto alert = FLAlertLayer::create("67676767", "Level marked as uncompleted locally.", "OK");
        if (alert) alert->show();
    }
};

class $modify(RBTextInput, CCTextInputNode) {
    void updateLabel(std::string text) {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("character-filter-bypass") || mod->getSettingValue<bool>("character-limit-bypass") || mod->getSettingValue<bool>("comment-history") || mod->getSettingValue<bool>("allow-low-volume") || mod->getSettingValue<bool>("main-level-bypass")) {
            this->m_allowedChars = " abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+[]{};:'\",.<>/?\\|`~";
            this->m_maxLabelLength = 999;
        }
        CCTextInputNode::updateLabel(text);
    }
};

class $modify(RBSlider, SliderTouchLogic) {
    void ccTouchMoved(CCTouch* touch, CCEvent* event) {
        if (Mod::get()->getSettingValue<bool>("slider-limit-bypass") || Mod::get()->getSettingValue<bool>("checkpoint-limit-bypass") || Mod::get()->getSettingValue<bool>("toolbox-button-bypass")) {
            this->m_length = 10000.f;
        }
        SliderTouchLogic::ccTouchMoved(touch, event);
    }
};

class $modify(RBLevelInfo, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (Mod::get()->getSettingValue<bool>("no-copy-mark") && level) {
            level->m_originalLevel = 0;
        }
        return LevelInfoLayer::init(level, challenge);
    }
};

class $modify(RBEditLevel, EditLevelLayer) {
    bool init(GJGameLevel* level) {
        if (Mod::get()->getSettingValue<bool>("no-copy-mark") && level) {
            level->m_originalLevel = 0;
        }
        return EditLevelLayer::init(level);
    }
};