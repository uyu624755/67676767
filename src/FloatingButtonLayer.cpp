#include "FloatingButtonLayer.hpp"
#include "MenuOverlay.hpp"

#include <Geode/ui/Button.hpp>
#include <Geode/ui/Label.hpp>
#include <Geode/ui/Layout.hpp>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/utils/general.hpp>

using namespace geode::prelude;

namespace {
    constexpr float kButtonW = 104.f;
    constexpr float kButtonH = 32.f;
    constexpr float kButtonMargin = 12.f;
    constexpr char const* kLayerId = "67676767-floating-button";
}

FloatingButtonLayer* FloatingButtonLayer::create() {
    auto ret = new FloatingButtonLayer();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

FloatingButtonLayer::~FloatingButtonLayer() {
    if (s_current == this) s_current = nullptr;
}

bool FloatingButtonLayer::init() {
    if (!CCLayer::init()) return false;
    this->setTouchEnabled(false);
    s_current = this;
    this->setID(kLayerId);

    m_button = Button::create([](Button*) {
        MenuOverlay::toggle();
    });
    if (!m_button) return false;
    m_button->setContentSize({kButtonW, kButtonH});
    m_button->setTouchMultiplier(1.25f);
    m_button->setScaleMultiplier(1.08f);

    auto bg = NineSlice::create("square02b_001.png");
    bg->setColor({22, 22, 32});
    bg->setOpacity(235);
    bg->setContentSize({kButtonW, kButtonH});
    m_button->addChildAtPosition(bg, Anchor::Center);

    auto label = Label::create("67676767", "goldFont.fnt");
    label->setScale(0.46f);
    m_button->addChildAtPosition(label, Anchor::Center);

    this->addChild(m_button);

    bool shown = true;
    if (Mod::get()->hasSetting("show-floating-button")) {
        shown = Mod::get()->getSettingValue<bool>("show-floating-button");
    }
    if (Mod::get()->hasSetting("floating-button-scale")) {
        m_buttonScale = Mod::get()->getSettingValue<float>("floating-button-scale");
    }

    applyShown(shown);
    applyScale(m_buttonScale);
    return true;
}

void FloatingButtonLayer::applyShown(bool shown) {
    if (!m_button) return;
    m_button->setVisible(shown);
    m_button->setEnabled(shown);
}

void FloatingButtonLayer::applyScale(float scale) {
    m_buttonScale = scale;
    refreshPosition();
}

void FloatingButtonLayer::refreshPosition() {
    if (!m_button) return;

    auto winSize = CCDirector::get()->getWinSize();
    auto safe = geode::utils::getSafeAreaRect();
    float right = safe.size.width > 0.f ? safe.getMaxX() : winSize.width;
    float top = safe.size.height > 0.f ? safe.getMaxY() : winSize.height;
    if (right <= 0.f) right = winSize.width;
    if (top <= 0.f) top = winSize.height;

    // Top-right, kept below the pause button zone so gameplay pause stays tappable.
    m_button->setScale(m_buttonScale);
    m_button->setPosition({
        right - kButtonMargin - (kButtonW / 2.f) * m_buttonScale,
        top - 56.f - (kButtonH / 2.f) * m_buttonScale
    });
}

void FloatingButtonLayer::attachToScene(CCScene* scene) {
    if (!scene) return;
    if (scene->getChildByID(kLayerId)) return;

    auto layer = FloatingButtonLayer::create();
    if (!layer) return;
    scene->addChild(layer, scene->getHighestChildZ() + 1);
}

void FloatingButtonLayer::setShownForCurrent(bool shown) {
    if (s_current) s_current->applyShown(shown);
}

void FloatingButtonLayer::setScaleForCurrent(float scale) {
    if (s_current) s_current->applyScale(scale);
}
