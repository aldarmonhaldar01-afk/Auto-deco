#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <random>

using namespace geode::prelude;

enum class DecoTheme {
    Hell,
    CyberNeon,
    GlacierIce,
    SolarGold
};

struct ThemePalette {
    std::string name;
    ccColor3B baseColor;
    ccColor3B detailColor;
    ccColor3B glowColor;
    int baseChannel;
    int detailChannel;
    int glowChannel;
};

static ThemePalette getPalette(DecoTheme theme) {
    switch (theme) {
        case DecoTheme::Hell:
            return {"Hell Theme", {18, 4, 6}, {225, 22, 22}, {255, 55, 15}, 101, 102, 103};
        case DecoTheme::CyberNeon:
            return {"Cyber Neon", {10, 14, 28}, {0, 235, 255}, {40, 140, 255}, 104, 105, 106};
        case DecoTheme::GlacierIce:
            return {"Glacier Ice", {14, 30, 48}, {140, 235, 255}, {195, 250, 255}, 107, 108, 109};
        case DecoTheme::SolarGold:
            return {"Solar Gold", {36, 20, 6}, {255, 185, 25}, {255, 225, 95}, 110, 111, 112};
    }
    return {"Hell Theme", {18, 4, 6}, {225, 22, 22}, {255, 55, 15}, 101, 102, 103};
}

static void configureChannel(LevelEditorLayer* editor, int channelID, ccColor3B col, bool blending) {
    if (!editor || !editor->m_levelSettings || !editor->m_levelSettings->m_effectManager) return;
    auto action = editor->m_levelSettings->m_effectManager->getColorAction(channelID);
    if (!action) return;
    action->m_fromColor = col;
    action->m_toColor = col;
    action->m_blending = blending;
    action->m_fromOpacity = 1.0f;
    action->m_toOpacity = 1.0f;
}

static void applyAutoDeco(EditorUI* ui, DecoTheme theme) {
    if (!ui) return;
    auto editor = LevelEditorLayer::get();
    if (!editor) return;

    auto selected = ui->getSelectedObjects();
    if (!selected || selected->count() == 0) {
        FLAlertLayer::create("Auto Deco", "Select at least one block or structure in the editor first.", "OK")->show();
        return;
    }

    auto pal = getPalette(theme);
    configureChannel(editor, pal.baseChannel, pal.baseColor, false);
    configureChannel(editor, pal.detailChannel, pal.detailColor, false);
    configureChannel(editor, pal.glowChannel, pal.glowColor, true);

    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> offsetDist(-12.0f, 12.0f);
    std::uniform_real_distribution<float> scaleDist(0.35f, 0.75f);

    auto spawned = CCArray::create();

    for (auto obj : CCArrayExt<GameObject*>(selected)) {
        if (!obj) continue;
        auto pos = obj->getPosition();

        if (obj->m_baseColor) obj->m_baseColor->m_colorID = pal.baseChannel;
        if (obj->m_detailColor) obj->m_detailColor->m_colorID = pal.detailChannel;

        if (auto innerFill = editor->createObject(211, pos, false)) {
            innerFill->setScale(0.92f);
            innerFill->m_zLayer = ZLayer::B2;
            innerFill->m_zOrder = obj->m_zOrder - 1;
            if (innerFill->m_baseColor) innerFill->m_baseColor->m_colorID = pal.baseChannel;
            spawned->addObject(innerFill);
        }

        if (auto glow = editor->createObject(1888, pos, false)) {
            glow->setScale(1.25f);
            glow->m_zLayer = ZLayer::T1;
            glow->m_zOrder = obj->m_zOrder + 2;
            if (glow->m_baseColor) glow->m_baseColor->m_colorID = pal.glowChannel;
            spawned->addObject(glow);
        }

        if (auto accent = editor->createObject(915, pos, false)) {
            accent->setScale(0.85f);
            accent->m_zLayer = ZLayer::B1;
            accent->m_zOrder = obj->m_zOrder + 1;
            if (accent->m_baseColor) accent->m_baseColor->m_colorID = pal.detailChannel;
            spawned->addObject(accent);
        }

        if (theme == DecoTheme::Hell) {
            for (int i = 0; i < 2; ++i) {
                CCPoint emberPos = ccp(pos.x + offsetDist(rng), pos.y + 14.0f + std::abs(offsetDist(rng)));
                if (auto ember = editor->createObject(1764, emberPos, false)) {
                    ember->setScale(scaleDist(rng));
                    ember->m_zLayer = ZLayer::T2;
                    if (ember->m_baseColor) ember->m_baseColor->m_colorID = pal.glowChannel;
                    spawned->addObject(ember);
                }
            }
        }
    }

    if (spawned->count() > 0) {
        ui->selectObjects(spawned, true);
        ui->updateButtons();
        Notification::create(fmt::format("Applied {}!", pal.name), NotificationIcon::Success)->show();
    }
}

class AutoDecoPopup : public geode::Popup {
protected:
    EditorUI* m_editorUI = nullptr;

    bool init(EditorUI* ui) {
        if (!Popup::init(250.f, 225.f)) return false;

        m_editorUI = ui;
        this->setTitle("Auto Deco Menu");

        auto winSize = m_mainLayer->getContentSize();
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(menu);

        struct BtnInfo {
            const char* label;
            DecoTheme theme;
            ccColor3B bg;
        };

        std::vector<BtnInfo> buttons = {
            {"Hell Theme", DecoTheme::Hell, {185, 20, 20}},
            {"Cyber Neon", DecoTheme::CyberNeon, {15, 110, 185}},
            {"Glacier Ice", DecoTheme::GlacierIce, {45, 145, 175}},
            {"Solar Gold", DecoTheme::SolarGold, {195, 130, 15}},
        };

        float startY = winSize.height - 68.f;
        for (size_t i = 0; i < buttons.size(); ++i) {
            auto& b = buttons[i];
            auto spr = ButtonSprite::create(b.label, 160, true, "bigFont.fnt", "GJ_button_01.png", 30.f, 0.7f);
            spr->setColor(b.bg);

            auto btn = CCMenuItemExt::createSpriteExtra(spr, [this, theme = b.theme](CCObject*) {
                auto targetUI = m_editorUI;
                this->onClose(nullptr);
                applyAutoDeco(targetUI, theme);
            });
            btn->setPosition({winSize.width / 2.f, startY - static_cast<float>(i) * 40.f});
            menu->addChild(btn);
        }

        return true;
    }

public:
    static AutoDecoPopup* create(EditorUI* ui) {
        auto ret = new AutoDecoPopup();
        if (ret && ret->init(ui)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto bg = CCLayerColor::create({215, 22, 22, 255}, 32.f, 32.f);
        bg->ignoreAnchorPointForPosition(false);
        bg->setAnchorPoint({0.5f, 0.5f});

        auto border = CCLayerColor::create({255, 255, 255, 220}, 34.f, 34.f);
        border->ignoreAnchorPointForPosition(false);
        border->setAnchorPoint({0.5f, 0.5f});
        border->setPosition({16.f, 16.f});

        auto container = CCNode::create();
        container->setContentSize({34.f, 34.f});
        bg->setPosition({17.f, 17.f});
        container->addChild(border, 0);
        container->addChild(bg, 1);

        auto letterA = CCLabelBMFont::create("A", "bigFont.fnt");
        letterA->setScale(0.75f);
        letterA->setColor({255, 255, 255});
        letterA->setPosition({17.f, 18.f});
        container->addChild(letterA, 2);

        auto btn = CCMenuItemExt::createSpriteExtra(container, [this](CCObject*) {
            if (auto popup = AutoDecoPopup::create(this)) {
                popup->show();
            }
        });
        btn->setID("auto-deco-menu-btn"_spr);

        auto menu = CCMenu::create();
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({winSize.width - 135.f, winSize.height - 26.f});
        menu->addChild(btn);
        this->addChild(menu, 100);

        return true;
    }
};
