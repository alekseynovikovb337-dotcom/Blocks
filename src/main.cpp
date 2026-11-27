#include <Geode/Geode.hpp>
#include "main.hpp"
#include "impl.hpp"

using namespace geode::prelude;

namespace {
constexpr int kFirstCustomID = 180001;

void registerSpriteVariant(
    int customID,
    int collisionBaseID,
    int spriteSourceID,
    int editorTab,
    cocos2d::ccColor3B tint = ccc3(255, 255, 255),
    GLubyte opacity = 255
) {
    auto toolbox = ObjectToolbox::sharedState();
    if (!toolbox) {
        log::error("Chaos Objects: ObjectToolbox is not ready");
        return;
    }

    auto frame = std::string(toolbox->intKeyToFrame(spriteSourceID));
    if (frame.empty()) {
        log::error("Chaos Objects: missing sprite frame for source {}", spriteSourceID);
        return;
    }

    auto config = GameObjectsFactory::createObjectConfig(
        customID,
        frame,
        [tint, opacity](GameObject* object) {
            if (!object) return;
            object->setColor(tint);
            object->setOpacity(opacity);
        },
        collisionBaseID
    );

    if (!config) {
        log::error("Chaos Objects: failed to create object config for {}", customID);
        return;
    }

    config->tab(editorTab)->insertIndex(-1)->registerMe();
}

void registerNativeTriggerVariant(int customID, int vanillaTriggerID) {
    auto toolbox = ObjectToolbox::sharedState();
    if (!toolbox) {
        log::error("Chaos Objects: ObjectToolbox is not ready for trigger {}", customID);
        return;
    }

    auto frame = std::string(toolbox->intKeyToFrame(vanillaTriggerID));
    if (frame.empty()) {
        log::error("Chaos Objects: missing trigger frame for source {}", vanillaTriggerID);
        return;
    }

    // Reuse the native trigger implementation and its edit popup/settings.
    // The custom ID is preserved in level data by the factory hooks.
    auto config = GameObjectsFactory::createObjectConfig(
        customID, frame, nullptr, vanillaTriggerID
    );
    if (!config) {
        log::error("Chaos Objects: failed to create trigger config {}", customID);
        return;
    }

    config->tab(12)->insertIndex(-1)->registerMe();
}

void registerChaosObjects() {
    // All blocks keep the solid-block collision base (ID 1), but use distinct
    // in-game sprite frames instead of all reusing the same block texture.
    registerSpriteVariant(kFirstCustomID + 0, 1, 2973, 0, ccc3(255, 255, 255)); // Neon Block: shiny outline
    registerSpriteVariant(kFirstCustomID + 1, 1, 890, 0, ccc3(210, 235, 255), 190); // Glass Block
    registerSpriteVariant(kFirstCustomID + 2, 1, 76, 0, ccc3(255, 255, 255)); // Animated Block base art
    registerSpriteVariant(kFirstCustomID + 3, 1, 1903, 0, ccc3(255, 255, 255)); // Changing Texture base art

    // Spikes preserve the standard hazard collision base (ID 8), while using
    // different built-in Geometry Dash sprite frames.
    registerSpriteVariant(kFirstCustomID + 4, 8, 18, 3); // Double Spike
    registerSpriteVariant(kFirstCustomID + 5, 8, 446, 3); // Round Spike
    registerSpriteVariant(kFirstCustomID + 6, 8, 2884, 3); // Electric Spike
    registerSpriteVariant(kFirstCustomID + 7, 8, 2973, 3, ccc3(0, 255, 220)); // Neon Spike
    registerSpriteVariant(kFirstCustomID + 8, 8, 1582, 3); // Animated Spike base art

    // Four custom trigger entries, each inheriting a native working trigger
    // so the normal Geometry Dash settings popup and behavior are retained.
    registerNativeTriggerVariant(kFirstCustomID + 9, 1912);  // Random
    registerNativeTriggerVariant(kFirstCustomID + 10, 1935); // Speed / TimeWarp
    registerNativeTriggerVariant(kFirstCustomID + 11, 2905); // Screen Effect / Shock Wave
    registerNativeTriggerVariant(kFirstCustomID + 12, 2068); // Chaos / Advanced Random

    log::info("Chaos Objects: registered 4 blocks, 5 spikes and 4 trigger variants");
}
} // namespace

$on_mod(Loaded) {
    registerChaosObjects();
}
