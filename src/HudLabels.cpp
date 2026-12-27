#include <Geode/Geode.hpp>
#include <Geode/ui/Label.hpp>
#include <Geode/binding/PlayLayer.hpp>

using namespace geode::prelude;

class HudLabelLayer final : public cocos2d::CCLayer {
public:
    static HudLabelLayer* create() {
        auto ret = new HudLabelLayer();
        if (ret->init()) { ret->autorelease(); return ret; }
        delete ret;
        return nullptr;
    }

    bool init() override {
        if (!CCLayer::init()) return false;
        this->setID("67676767-hud-labels");

        auto win = CCDirector::get()->getWinSize();
        m_status = Label::create("", "chatFont.fnt");
        m_status->setScale(0.55f);
        m_status->setAnchorPoint({0.f, 0.5f});
        m_status->setPosition({10.f, win.height - 36.f});
        this->addChild(m_status);

        this->schedule(schedule_selector(HudLabelLayer::updateLabels), 0.25f);
        return true;
    }

    void updateLabels(float) {
        std::string status;
        if (Mod::get()->getSettingValue<bool>("progress-label") && PlayLayer::get()) {
            status += "Progress: " + std::to_string(static_cast<int>(PlayLayer::get()->getCurrentPercent())) + "%";
        }
        if (Mod::get()->getSettingValue<bool>("death-counter") && PlayLayer::get()) {
            if (!status.empty()) status += "  ";
            status += "Deaths: " + std::to_string(Mod::get()->getSavedValue<int>("67676767_deaths", 0));
        }
        m_status->setText(status);
        m_status->setVisible(!status.empty());
    }

protected:
    Label* m_status = nullptr;
};

$execute {
    SceneEvent().listen([](cocos2d::CCScene* scene) {
        if (!scene) return;
        if (scene->getChildByID("67676767-hud-labels")) return;
        scene->addChild(HudLabelLayer::create(), scene->getHighestChildZ() + 1);
    }).leak();
}
