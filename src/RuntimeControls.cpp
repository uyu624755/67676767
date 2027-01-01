#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(FrameStepPL, PlayLayer) {
    struct Fields {
        bool stepping = false;
    };

    void postUpdate(float dt) {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("frame-stepper")) {
            bool doStep = Mod::get()->getSavedValue<bool>("67676767_frame_step_once", false);
            if (!doStep && m_fields->stepping) {
                // after step frame, freeze again
                m_fields->stepping = false;
                return;
            }
            if (!doStep) {
                // frozen: don't advance gameplay
                return;
            }
            // consume step
            Mod::get()->setSavedValue("67676767_frame_step_once", false);
            m_fields->stepping = true;
        }
        PlayLayer::postUpdate(dt);
    }
};
