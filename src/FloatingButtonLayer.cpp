#include "FloatingButtonLayer.hpp"
#include "MenuOverlay.hpp"

#include <Geode/ui/Label.hpp>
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
    s_current = this;
    this->setID(kLayerId);
    this->setTouchEnabled(true);
    this->setTouchMode(cocos2d::kCCTouchesOneByOne);

    m_button = CCNode::create();
    m_button->setContentSize({kButtonW, kButtonH});
    m_button->setAnchorPoint({0.5f, 0.5f});

    m_bg = NineSlice::create("square02b_001.png");
    m_bg->setColor({22, 22, 32});
    m_bg->setOpacity(235);
    m_bg->setContentSize({kButtonW, kButtonH});
    m_bg->setAnchorPoint({0.5f, 0.5f});
    m_bg->setPosition({kButtonW / 2.f, kButtonH / 2.f});
    m_button->addChild(m_bg);

    m_label = Label::create("67676767", "goldFont.fnt");
    m_label->setScale(0.46f);
    m_label->setPosition({kButtonW / 2.f, kButtonH / 2.f});
    m_button->addChild(m_label);

    this->addChild(m_button);

    bool shown = true;
    if (Mod::get()->hasSetting("show-floating-button")) {
        shown = Mod::get()->getSettingValue<bool>("show-floating-button");
    }
    if (Mod::get()->hasSetting("floating-button-scale")) {
        m_buttonScale = Mod::get()->getSettingValue<float>("floating-button-scale");
    }

    applyShown(shown);
    applyButtonScale(m_buttonScale);
    return true;
}

void FloatingButtonLayer::registerWithTouchDispatcher() {
    CCTouchDispatcher::get()->addTargetedDelegate(this, -490, true);
}

CCRect FloatingButtonLayer::buttonRect() const {
    if (!m_button) return {0, 0, 0, 0};
    auto pos = m_button->getPosition();
    float w = kButtonW * m_buttonScale;
    float h = kButtonH * m_buttonScale;
    return {pos.x - w / 2.f, pos.y - h / 2.f, w, h};
}

void FloatingButtonLayer::clampPosition(cocos2d::CCPoint& pos) const {
    auto winSize = CCDirector::get()->getWinSize();
    float halfW = (kButtonW / 2.f) * m_buttonScale;
    float halfH = (kButtonH / 2.f) * m_buttonScale;
    pos.x = std::clamp(pos.x, halfW, winSize.width - halfW);
    pos.y = std::clamp(pos.y, halfH, winSize.height - halfH);
}

bool FloatingButtonLayer::ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    (void)event;
    if (!m_button || !m_button->isVisible()) return false;
    auto local = this->convertTouchToNodeSpace(touch);
    auto rect = buttonRect();
    if (!rect.containsPoint(local)) return false;
    m_dragging = true;
    m_moved = false;
    m_touchOffset = cocos2d::CCPoint(local.x - m_button->getPosition().x, local.y - m_button->getPosition().y);
    return true;
}

void FloatingButtonLayer::ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    (void)event;
    if (!m_dragging || !m_button) return;
    auto local = this->convertTouchToNodeSpace(touch);
    cocos2d::CCPoint pos = {local.x - m_touchOffset.x, local.y - m_touchOffset.y};
    if (std::abs(pos.x - m_button->getPosition().x) > 2.f ||
        std::abs(pos.y - m_button->getPosition().y) > 2.f) {
        m_moved = true;
    }
    clampPosition(pos);
    m_button->setPosition(pos);
}

void FloatingButtonLayer::ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    (void)touch;
    (void)event;
    if (!m_dragging) return;
    m_dragging = false;
    if (m_moved && m_button) {
        auto pos = m_button->getPosition();
        Mod::get()->setSavedValue<float>("67676767_float_x", pos.x);
        Mod::get()->setSavedValue<float>("67676767_float_y", pos.y);
        log::info("[67676767] floating button moved to ({:.1f}, {:.1f})", pos.x, pos.y);
    }
    else {
        MenuOverlay::toggle();
    }
    m_moved = false;
}

void FloatingButtonLayer::applyShown(bool shown) {
    if (!m_button) return;
    m_button->setVisible(shown);
}

void FloatingButtonLayer::applyButtonScale(float scale) {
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

    m_button->setScale(m_buttonScale);

    float savedX = Mod::get()->getSavedValue<float>("67676767_float_x", -1.f);
    float savedY = Mod::get()->getSavedValue<float>("67676767_float_y", -1.f);
    if (savedX >= 0.f && savedY >= 0.f) {
        cocos2d::CCPoint pos = {savedX, savedY};
        clampPosition(pos);
        m_button->setPosition(pos);
        return;
    }

    // Default: top-right, kept below the pause button zone so gameplay pause stays tappable.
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
    if (s_current) s_current->applyButtonScale(scale);
}
