#include <Geode/Geode.hpp>
#include <Geode/ui/Label.hpp>
#include <Geode/binding/PlayLayer.hpp>

#include <cmath>

#include "RuntimeStats.hpp"

using namespace geode::prelude;

namespace {
    std::string formatTime(float seconds) {
        int total = static_cast<int>(seconds);
        int m = total / 60;
        int s = total % 60;
        char buf[32];
        snprintf(buf, sizeof(buf), "%02d:%02d", m, s);
        return buf;
    }

    std::string formatPercent(double v, bool decimals) {
        char buf[48];
        if (decimals) snprintf(buf, sizeof(buf), "%.2f%%", v);
        else snprintf(buf, sizeof(buf), "%d%%", static_cast<int>(v));
        return buf;
    }
}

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
        m_status->setAnchorPoint({0.f, 1.f});
        m_status->setPosition({10.f, win.height - 14.f});
        this->addChild(m_status);

        this->schedule(schedule_selector(HudLabelLayer::updateLabels), 0.25f);
        return true;
    }

    void updateLabels(float dt) {
        auto mod = Mod::get();
        m_elapsed += dt;

        std::string status;
        auto addLine = [&status](std::string const& line) {
            if (line.empty()) return;
            if (!status.empty()) status += "\n";
            status += line;
        };

        if (mod->getSettingValue<bool>("fps-counter")) {
            float fps = m_frames / dt;
            char buf[64];
            snprintf(buf, sizeof(buf), "FPS: %.0f", fps);
            addLine(buf);
        }
        m_frames = 0;

        auto pl = PlayLayer::get();
        bool decimals = mod->getSettingValue<bool>("accurate-percentage");

        if (mod->getSettingValue<bool>("progress-label") && pl) {
            addLine("Progress: " + formatPercent(static_cast<double>(pl->getCurrentPercent()), decimals));
        }
        if (mod->getSettingValue<bool>("accurate-percentage") && pl) {
            addLine("Accurate: " + formatPercent(static_cast<double>(pl->getCurrentPercent()), true));
        }
        if (mod->getSettingValue<bool>("noclip-accuracy")) {
            char buf[96];
            snprintf(buf, sizeof(buf), "Noclip Acc: %.2f%% (deaths %d)",
                RuntimeStats::accuracy, RuntimeStats::wouldDeaths);
            addLine(buf);
        }
        if (mod->getSettingValue<bool>("death-counter") && pl) {
            addLine("Deaths: " + std::to_string(mod->getSavedValue<int>("67676767_deaths", 0)));
        }
        if (mod->getSettingValue<bool>("session-time")) {
            addLine("Session: " + formatTime(m_elapsed));
        }
        if (mod->getSettingValue<bool>("best-run")) {
            addLine("Best Run: " + formatPercent(RuntimeStats::bestRun, decimals));
        }
        if (mod->getSettingValue<bool>("run-info") && pl) {
            char buf[128];
            snprintf(buf, sizeof(buf), "Run: %.0f%% -> %.0f%% (deaths %d, %.1fs)",
                RuntimeStats::runStart, static_cast<double>(pl->getCurrentPercent()),
                RuntimeStats::runDeaths, RuntimeStats::runTime);
            addLine(buf);
        }
        if (mod->getSettingValue<bool>("testmode-label") && pl) {
            bool editorPlaytest = pl->m_level && pl->m_level->m_levelType == GJLevelType::Editor;
            if (editorPlaytest || pl->m_isPracticeMode) addLine("Testmode");
        }
        if (mod->getSettingValue<bool>("cheat-indicator")) {
            int active = RuntimeStats::cheatsActive;
            if (active > 0) addLine("Cheats: " + std::to_string(active));
        }
        if (mod->getSettingValue<bool>("cps-counter") || mod->getSettingValue<bool>("cps-counter-extra")) {
            addLine("CPS: " + std::to_string(mod->getSavedValue<int>("67676767_cps", 0)));
        }

        if (mod->getSettingValue<bool>("rainbow-labels")) {
            float phase = m_elapsed * 2.5f;
            cocos2d::ccColor3B color = {
                static_cast<GLubyte>(127 + 127 * std::sin(phase)),
                static_cast<GLubyte>(127 + 127 * std::sin(phase + 2.094f)),
                static_cast<GLubyte>(127 + 127 * std::sin(phase + 4.188f)),
            };
            m_status->setColor(color);
        }
        else {
            m_status->setColor({255, 255, 255});
        }

        m_status->setText(status);
        m_status->setVisible(!status.empty());
    }

    void visit() override {
        m_frames++;
        CCLayer::visit();
    }

protected:
    Label* m_status = nullptr;
    float m_elapsed = 0.f;
    int m_frames = 0;
};

$execute {
    SceneEvent().listen([](cocos2d::CCScene* scene) {
        if (!scene) return;
        if (scene->getChildByID("67676767-hud-labels")) return;
        scene->addChild(HudLabelLayer::create(), scene->getHighestChildZ() + 1);
    }).leak();
}
