#include <Geode/Geode.hpp>
#include "main.hpp"
#include "impl.hpp"

using namespace geode::prelude;

namespace {
constexpr int kFirstCustomID = 180001;

// The custom objects inherit the collision and base behavior of the matching
// vanilla object, while keeping their own IDs in saved levels.
void registerVariant(
    int customID,
    int vanillaBaseID,
    int editorTab,
    cocos2d::ccColor3B tint,
    GLubyte opacity = 255
) {
    auto toolbox = ObjectToolbox::sharedState();
    if (!toolbox) {
        log::error("Chaos Objects: ObjectToolbox is not ready");
        return;
    }

    auto frame = std::string(toolbox->intKeyToFrame(vanillaBaseID));
    auto config = GameObjectsFactory::createObjectConfig(
        customID,
        frame,
        [tint, opacity](GameObject* object) {
            if (!object) return;
            object->setColor(tint);
            object->setOpacity(opacity);
        },
        vanillaBaseID
    );

    if (!config) {
        log::error("Chaos Objects: failed to create object config for {}", customID);
        return;
    }

    config->tab(editorTab)->insertIndex(-1)->registerMe();
}

void registerChaosObjects() {
    // Blocks tab: vanilla object 1 is used as the solid block base.
    registerVariant(kFirstCustomID + 0, 1, 0, ccc3(0, 235, 255));       // Neon
    registerVariant(kFirstCustomID + 1, 1, 0, ccc3(175, 235, 255), 170); // Glass-like
    registerVariant(kFirstCustomID + 2, 1, 0, ccc3(255, 70, 220));      // Animated-style tint
    registerVariant(kFirstCustomID + 3, 1, 0, ccc3(255, 165, 35));      // Changing-texture tint

    // Spike/hazard tab: vanilla object 8 is used as the hazard base.
    registerVariant(kFirstCustomID + 4, 8, 3, ccc3(255, 255, 255));     // Double
    registerVariant(kFirstCustomID + 5, 8, 3, ccc3(190, 120, 255));     // Round
    registerVariant(kFirstCustomID + 6, 8, 3, ccc3(80, 220, 255));      // Electric
    registerVariant(kFirstCustomID + 7, 8, 3, ccc3(0, 255, 220));       // Neon
    registerVariant(kFirstCustomID + 8, 8, 3, ccc3(255, 90, 90));       // Animated-style tint

    log::info("Chaos Objects: registered 4 block variants and 5 spike variants");
}
} // namespace

$on_mod(Loaded) {
    registerChaosObjects();
}
