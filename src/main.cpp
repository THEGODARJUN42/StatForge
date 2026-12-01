#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

void applyForgedStats() {
    auto gsm = GameStatsManager::sharedState();
    auto mod = Mod::get();

    // Common GD Stat IDs:
    // "6" = Stars, "28" = Moons, "13" = Diamonds, "5" = Demons
    int stars = mod->getSettingValue<int64_t>("stars");
    int moons = mod->getSettingValue<int64_t>("moons");
    int diamonds = mod->getSettingValue<int64_t>("diamonds");
    int demons = mod->getSettingValue<int64_t>("demons");

    gsm->setStat("6", stars);
    gsm->setStat("28", moons);
    gsm->setStat("13", diamonds);
    gsm->setStat("5", demons);

    Notification::create("StatForge: Stats Updated!", NotificationIcon::Success)->show();
}

$execute {
    listenForAllSettingChanges([](std::shared_ptr<SettingV3> setting) {
        if (Mod::get()->getSettingValue<bool>("apply-on-startup")) {
            applyForgedStats();
        }
    });
}

class $modify(StatForgeMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        if (Mod::get()->getSettingValue<bool>("apply-on-startup")) {
            applyForgedStats();
        }

        auto spr = CCSprite::createWithSpriteFrameName("GJ_optionsBtn02_001.png");
        spr->setScale(0.75f);

        auto btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(StatForgeMenuLayer::onStatForgeButton)
        );

        if (auto menu = this->getChildByID("bottom-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        }

        return true;
    }

    void onStatForgeButton(CCObject*) {
        openSettingsPopup(Mod::get());
    }
};
