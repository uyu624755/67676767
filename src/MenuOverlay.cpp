#include "MenuOverlay.hpp"
#include "ModuleRegistry.hpp"

#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/Label.hpp>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/ui/Toggler.hpp>
#include <Geode/utils/string.hpp>

#include <algorithm>
#include <functional>

using namespace geode::prelude;

namespace {
    constexpr char const* kPanelBg = "GJ_square01.png";
    constexpr char const* kItemBg = "square02b_001.png";

    ccColor3B selectedBg() { return ccColor3B{86, 140, 235}; }
    ccColor3B unselectedBg() { return ccColor3B{34, 34, 48}; }
    ccColor3B mutedText() { return ccColor3B{170, 175, 195}; }
}

MenuOverlay* MenuOverlay::create() {
    auto ret = new MenuOverlay();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

MenuOverlay::~MenuOverlay() {
    CCTouchDispatcher::get()->unregisterForcePrio(this);
    if (s_open == this) s_open = nullptr;
}

bool MenuOverlay::init() {
    auto winSize = CCDirector::get()->getWinSize();
    if (!CCLayerColor::initWithColor({0, 0, 0, 130}, winSize.width, winSize.height)) return false;

    s_open = this;
    CCTouchDispatcher::get()->registerForcePrio(this, 2, 0);
    setTouchEnabled(true);
    setKeypadEnabled(true);
    setKeyboardEnabled(true);

    buildUi(winSize);

    if (Mod::get()->hasSetting("menu-ui-scale") && m_panel) {
        m_panel->setScale(Mod::get()->getSettingValue<float>("menu-ui-scale"));
    }

    rebuildList();
    return true;
}

void MenuOverlay::registerWithTouchDispatcher() {
    CCTouchDispatcher::get()->addTargetedDelegate(this, -500, true);
}

bool MenuOverlay::ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    (void)event;
    if (!m_panel) return true;

    auto local = m_panel->convertTouchToNodeSpace(touch);
    auto size = m_panel->getContentSize();
    if (local.x < 0.f || local.y < 0.f || local.x > size.width || local.y > size.height) {
        this->closeAsync();
    }
    return true;
}

void MenuOverlay::keyDown(cocos2d::enumKeyCodes key, double ts) {
    (void)ts;
    if (key == cocos2d::KEY_Escape) {
        this->closeAsync();
    }
}

void MenuOverlay::keyBackClicked() {
    this->closeAsync();
}

bool MenuOverlay::isOpen() {
    return s_open != nullptr;
}

void MenuOverlay::open() {
    if (s_open) return;
    auto scene = CCScene::get();
    if (!scene) return;

    auto overlay = MenuOverlay::create();
    if (!overlay) return;
    scene->addChild(overlay, scene->getHighestChildZ() + 1);
}

void MenuOverlay::close() {
    if (!s_open) return;
    s_open->closeAsync();
}

void MenuOverlay::toggle() {
    if (s_open) {
        close();
    }
    else {
        open();
    }
}

void MenuOverlay::onSceneChanged() {
    if (s_open) {
        s_open->closeSelf();
    }
}

void MenuOverlay::setUiScaleForCurrent(float scale) {
    if (s_open && s_open->m_panel) {
        s_open->m_panel->setScale(scale);
    }
}

void MenuOverlay::closeAsync() {
    if (m_closed) return;
    if (!s_open) return;

    WeakRef<MenuOverlay> weak(s_open);
    Loader::get()->queueInMainThread([weak]() {
        if (auto self = weak.lock()) {
            self->closeSelf();
        }
    });
}

void MenuOverlay::closeSelf() {
    if (m_closed) return;
    m_closed = true;
    if (s_open == this) s_open = nullptr;

    this->setKeypadEnabled(false);
    this->setKeyboardEnabled(false);
    this->setTouchEnabled(false);
    this->removeFromParentAndCleanup(true);
}

void MenuOverlay::buildUi(CCSize const& winSize) {
    m_panelW = std::clamp(winSize.width - 16.f, 320.f, 470.f);
    m_panelH = std::clamp(winSize.height - 16.f, 240.f, 300.f);
    m_listX = 6.f + m_sidebarW + 6.f;
    m_listW = m_panelW - m_listX - 6.f;
    float listTop = m_panelH - m_headerH - 34.f;
    m_listH = listTop - 8.f;

    m_panel = CCNode::create();
    m_panel->setContentSize({m_panelW, m_panelH});
    m_panel->setAnchorPoint({0.5f, 0.5f});
    m_panel->ignoreAnchorPointForPosition(false);
    m_panel->setPosition(winSize / 2.f);
    this->addChild(m_panel);

    auto bg = NineSlice::create(kPanelBg);
    bg->setContentSize({m_panelW, m_panelH});
    bg->setColor({28, 28, 40});
    bg->setOpacity(245);
    bg->setPosition({m_panelW / 2.f, m_panelH / 2.f});
    m_panel->addChild(bg, -1);

    // Header
    auto title = Label::create("67676767", "goldFont.fnt");
    title->setAnchorPoint({0.f, 0.5f});
    title->setScale(0.6f);
    title->setPosition({10.f, m_panelH - m_headerH / 2.f});
    m_panel->addChild(title);

    m_countLabel = Label::create("", "chatFont.fnt");
    m_countLabel->setAnchorPoint({1.f, 0.5f});
    m_countLabel->setScale(0.6f);
    m_countLabel->setColor(mutedText());
    m_countLabel->setPosition({m_panelW - 42.f, m_panelH - m_headerH / 2.f});
    m_panel->addChild(m_countLabel);

    auto closeBtn = Button::createWithSpriteFrameName("GJ_closeBtn_001.png", [](Button*) {
        MenuOverlay::close();
    });
    closeBtn->setScale(0.6f);
    closeBtn->setTouchMultiplier(1.6f);
    closeBtn->setPosition({m_panelW - 16.f, m_panelH - m_headerH / 2.f});
    m_panel->addChild(closeBtn);

    // Sidebar filters
    struct Entry {
        Filter filter;
        ModuleCategory category;
        char const* text;
    };
    static const Entry entries[] = {
        {Filter::All, ModuleCategory::System, "All"},
        {Filter::Favourites, ModuleCategory::System, "Favs"},
        {Filter::Category, ModuleCategory::Level, "Level"},
        {Filter::Category, ModuleCategory::Hud, "HUD"},
        {Filter::Category, ModuleCategory::Cosmetic, "Cosmetic"},
        {Filter::Category, ModuleCategory::Universal, "Universal"},
        {Filter::Category, ModuleCategory::Creator, "Creator"},
        {Filter::Category, ModuleCategory::Shortcuts, "Shortcuts"},
        {Filter::Category, ModuleCategory::System, "System"},
    };

    float sideY = m_panelH - m_headerH - 12.f;
    for (auto const& entry : entries) {
        auto* btn = makeSidebarButton(entry.filter, entry.category, entry.text, 6.f + m_sidebarW / 2.f, sideY);
        m_panel->addChild(btn);
        sideY -= 24.f;
    }
    updateFilterButtons();

    // Search box
    m_search = TextInput::create(m_listW, "Search modules...", "chatFont.fnt");
    m_search->setCommonFilter(static_cast<CommonFilter>(
        static_cast<uint32_t>(CommonFilter::Text) | static_cast<uint32_t>(CommonFilter::Space)
    ));
    m_search->setPosition({m_listX + m_listW / 2.f, m_panelH - m_headerH - 17.f});
    m_search->setCallback([this](std::string const& value) {
        m_query = geode::utils::string::toLower(geode::utils::string::trim(value));
        requestRebuild();
    });
    m_panel->addChild(m_search);

    // Module list
    m_list = ScrollLayer::create({m_listW, m_listH});
    m_list->m_contentLayer->setLayout(ScrollLayer::createDefaultListLayout(2.5f));
    m_list->setPosition({m_listX + m_listW / 2.f, 8.f + m_listH / 2.f});
    m_panel->addChild(m_list);
}

Button* MenuOverlay::makeSidebarButton(Filter filter, ModuleCategory category, std::string const& text, float x, float y) {
    auto* btn = Button::create([this, filter, category](Button*) {
        selectFilter(filter, category);
    });
    btn->setContentSize({m_sidebarW, 22.f});
    btn->setTouchMultiplier(1.1f);
    btn->setScaleMultiplier(1.06f);
    btn->setPosition({x, y});

    auto* bg = NineSlice::create(kItemBg);
    bg->setContentSize({m_sidebarW, 22.f});
    bg->setPosition({m_sidebarW / 2.f, 11.f});
    btn->addChild(bg);

    auto* label = Label::create(text, "chatFont.fnt");
    label->setAnchorPoint({0.5f, 0.5f});
    label->setPosition({m_sidebarW / 2.f, 11.f});
    label->setLimitLabelWidth(m_sidebarW - 8.f, 0.62f, 0.3f);
    btn->addChild(label);

    m_filterButtons.push_back(FilterButton{filter, category, btn, bg});
    return btn;
}

void MenuOverlay::updateFilterButtons() {
    for (auto& fb : m_filterButtons) {
        bool selected = fb.filter == m_filter && (fb.filter != Filter::Category || fb.category == m_category);
        if (fb.bg) {
            fb.bg->setColor(selected ? selectedBg() : unselectedBg());
            fb.bg->setOpacity(selected ? 255 : 200);
        }
    }
}

void MenuOverlay::selectFilter(Filter filter, ModuleCategory category) {
    m_filter = filter;
    m_category = category;
    updateFilterButtons();
    requestRebuild();
}

bool MenuOverlay::matchesFilter(Module* module) const {
    if (m_filter == Filter::Favourites && !module->isFavourited()) return false;
    if (m_filter == Filter::Category && module->category != m_category) return false;

    if (!m_query.empty()) {
        auto name = geode::utils::string::toLower(module->name);
        auto desc = geode::utils::string::toLower(module->description);
        auto id = geode::utils::string::toLower(module->id);
        auto cat = geode::utils::string::toLower(moduleCategoryName(module->category));
        if (name.find(m_query) == std::string::npos &&
            desc.find(m_query) == std::string::npos &&
            id.find(m_query) == std::string::npos &&
            cat.find(m_query) == std::string::npos) {
            return false;
        }
    }
    return true;
}

CCNode* MenuOverlay::makeRow(Module* module) {
    auto row = CCNode::create();
    row->setContentSize({m_listW, 38.f});
    row->setAnchorPoint({0.5f, 0.5f});

    auto bg = NineSlice::create(kItemBg);
    bg->setColor({40, 40, 56});
    bg->setOpacity(150);
    bg->setContentSize({m_listW - 2.f, 36.f});
    row->addChildAtPosition(bg, Anchor::Center);

    auto id = module->id;

    auto* toggler = Toggler::createWithStandardSprites(0.65f, [id](Toggler*, bool isToggled) {
        if (auto* mod = ModuleRegistry::get().get(id)) {
            mod->setEnabled(isToggled);
        }
    });
    if (!toggler) return nullptr;
    toggler->setToggled(module->isEnabled(), false);
    toggler->setTouchMultiplier(1.6f);
    row->addChildAtPosition(toggler, Anchor::Left, {22.f, 0.f});

    float maxNameW = std::max(80.f, m_listW - 128.f);

    auto nameLabel = Label::create(module->name, "bigFont.fnt");
    nameLabel->setAnchorPoint({0.f, 0.5f});
    nameLabel->setLimitLabelWidth(maxNameW, 0.45f, 0.25f);
    row->addChildAtPosition(nameLabel, Anchor::Left, {44.f, 6.f});

    auto subLabel = Label::create(
        std::string(moduleCategoryName(module->category)) + " - " + module->phase,
        "chatFont.fnt"
    );
    subLabel->setAnchorPoint({0.f, 0.5f});
    subLabel->setColor(mutedText());
    subLabel->setScale(0.55f);
    row->addChildAtPosition(subLabel, Anchor::Left, {44.f, -9.f});

    // Favourite toggle
    bool fav = module->isFavourited();
    auto* favBtn = Button::create([this, id](Button*) {
        if (auto* mod = ModuleRegistry::get().get(id)) {
            mod->setFavourited(!mod->isFavourited());
        }
        this->requestRebuild();
    });
    if (!favBtn) return nullptr;
    favBtn->setContentSize({34.f, 30.f});
    favBtn->setTouchMultiplier(1.25f);
    favBtn->setScaleMultiplier(1.08f);

    auto favBg = NineSlice::create(kItemBg);
    favBg->setColor(fav ? ccColor3B{255, 200, 60} : ccColor3B{32, 32, 46});
    favBg->setOpacity(fav ? 255 : 200);
    favBg->setContentSize({34.f, 30.f});
    favBtn->addChildAtPosition(favBg, Anchor::Center);

    auto favLabel = Label::create("FAV", "chatFont.fnt");
    favLabel->setScale(0.5f);
    favLabel->setColor(fav ? ccColor3B{30, 24, 10} : ccColor3B{220, 220, 230});
    favBtn->addChildAtPosition(favLabel, Anchor::Center);
    row->addChildAtPosition(favBtn, Anchor::Right, {-58.f, 0.f});

    // Info button
    auto* infoBtn = Button::create([id](Button*) {
        if (auto* mod = ModuleRegistry::get().get(id)) {
            FLAlertLayer::create(mod->name.c_str(), mod->description, "OK")->show();
        }
    });
    if (!infoBtn) return nullptr;
    infoBtn->setContentSize({26.f, 30.f});
    infoBtn->setTouchMultiplier(1.3f);
    infoBtn->setScaleMultiplier(1.08f);

    auto infoBg = NineSlice::create(kItemBg);
    infoBg->setColor({32, 32, 46});
    infoBg->setOpacity(200);
    infoBg->setContentSize({26.f, 30.f});
    infoBtn->addChildAtPosition(infoBg, Anchor::Center);

    auto infoLabel = Label::create("i", "goldFont.fnt");
    infoLabel->setScale(0.5f);
    infoBtn->addChildAtPosition(infoLabel, Anchor::Center);
    row->addChildAtPosition(infoBtn, Anchor::Right, {-18.f, 0.f});

    auto makeAction = [&](std::string const& text, float x, std::function<void()> fn) {
        auto* b = Button::create([fn](Button*) { fn(); });
        if (!b) return;
        b->setContentSize({30.f, 30.f});
        b->setTouchMultiplier(1.25f);
        b->setScaleMultiplier(1.08f);
        auto bg2 = NineSlice::create(kItemBg);
        bg2->setColor({55, 55, 80});
        bg2->setOpacity(220);
        bg2->setContentSize({30.f, 30.f});
        b->addChildAtPosition(bg2, Anchor::Center);
        auto lab = Label::create(text, "chatFont.fnt");
        lab->setScale(0.45f);
        b->addChildAtPosition(lab, Anchor::Center);
        row->addChildAtPosition(b, Anchor::Right, {x, 0.f});
    };

    if (id == "frame-stepper") {
        makeAction("STEP", -96.f, [id]() {
            if (auto* mod = ModuleRegistry::get().get(id); mod && mod->isEnabled()) {
                Mod::get()->setSavedValue("67676767_frame_step_once", true);
            }
        });
    } else if (id == "startpos-picker") {
        makeAction("<", -132.f, []() {
            auto m = Mod::get();
            int idx = m->getSavedValue<int>("67676767_startpos_index", 0);
            m->setSavedValue("67676767_startpos_index", idx - 1);
            m->setSavedValue("67676767_startpos_apply", true);
        });
        makeAction(">", -96.f, []() {
            auto m = Mod::get();
            int idx = m->getSavedValue<int>("67676767_startpos_index", 0);
            m->setSavedValue("67676767_startpos_index", idx + 1);
            m->setSavedValue("67676767_startpos_apply", true);
        });
    } else if (id == "replay-engine" || id == "macro-editor") {
        makeAction("CLR", -96.f, []() {
            Mod::get()->setSavedValue("67676767_replay_frame_count", 0);
            Mod::get()->setSavedValue("67676767_macro_frames", 0);
        });
    } else if (id == "config-profiles") {
        makeAction("SAV", -132.f, []() {
            auto& reg = ModuleRegistry::get();
            std::string blob;
            for (auto* m : reg.all()) {
                blob += m->id;
                blob += m->isEnabled() ? "=1;" : "=0;";
            }
            Mod::get()->setSavedValue("67676767_profile_blob", blob);
            FLAlertLayer::create("67676767", "Profile saved.", "OK")->show();
        });
        makeAction("LOD", -96.f, [this]() {
            auto blob = Mod::get()->getSavedValue<std::string>("67676767_profile_blob", "");
            if (blob.empty()) { FLAlertLayer::create("67676767", "No saved profile.", "OK")->show(); return; }
            auto& reg = ModuleRegistry::get();
            size_t i = 0;
            while (i < blob.size()) {
                auto eq = blob.find('=', i); if (eq == std::string::npos) break;
                auto sc = blob.find(';', eq); if (sc == std::string::npos) break;
                auto id2 = blob.substr(i, eq - i);
                bool en = (eq + 1 < blob.size() && blob[eq + 1] == '1');
                if (auto* m = reg.get(id2)) m->setEnabled(en);
                i = sc + 1;
            }
            this->requestRebuild();
            FLAlertLayer::create("67676767", "Profile loaded.", "OK")->show();
        });
    } else if (id == "keybind-manager") {
        makeAction("F2", -96.f, []() {
            MenuOverlay::toggle();
        });
    } else if (id == "restart-attempt-shortcut" || id == "restart-attempt") {
        makeAction("RST", -96.f, []() {
            Mod::get()->setSavedValue("67676767_restart_attempt", true);
        });
    } else if (id == "toggle-practice-shortcut") {
        makeAction("PRC", -96.f, []() {
            Mod::get()->setSavedValue("67676767_toggle_practice", true);
        });
    } else if (id == "suicide") {
        makeAction("KILL", -96.f, []() {
            if (auto pl = PlayLayer::get(); pl && pl->m_player1 && !pl->m_player1->m_isDead) {
                pl->destroyPlayer(pl->m_player1, nullptr);
            }
        });
    }

    return row;
}

void MenuOverlay::rebuildList() {
    if (!m_list || !m_list->m_contentLayer) return;
    m_list->m_contentLayer->removeAllChildrenWithCleanup(true);

    int shown = 0;
    for (auto* module : ModuleRegistry::get().all()) {
        if (!matchesFilter(module)) continue;
        auto row = makeRow(module);
        if (!row) continue;
        m_list->m_contentLayer->addChild(row);
        ++shown;
    }

    if (shown == 0) {
        auto row = CCNode::create();
        row->setContentSize({m_listW, 40.f});
        row->setAnchorPoint({0.5f, 0.5f});
        auto empty = Label::create("No modules match this filter", "chatFont.fnt");
        empty->setColor(mutedText());
        empty->setScale(0.6f);
        row->addChildAtPosition(empty, Anchor::Center);
        m_list->m_contentLayer->addChild(row);
    }

    m_list->m_contentLayer->updateLayout();
    m_list->scrollToTop();

    if (m_countLabel) {
        m_countLabel->setText(std::to_string(shown) + " modules");
    }
}

void MenuOverlay::requestRebuild() {
    if (m_rebuildQueued) return;
    m_rebuildQueued = true;
    WeakRef<MenuOverlay> weak(this);
    Loader::get()->queueInMainThread([weak]() {
        if (auto self = weak.lock()) {
            self->m_rebuildQueued = false;
            self->rebuildList();
        }
    });
}




