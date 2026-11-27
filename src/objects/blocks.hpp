#pragma once

#include <array>
#include <string_view>

namespace chaos_objects {

enum class ObjectKind {
    SolidBlock,
    Hazard
};

struct ObjectDefinition {
    std::string_view key;
    std::string_view displayName;
    ObjectKind kind;
    std::string_view visualStyle;
};

// This catalog is the single source of truth for the custom block/hazard set.
// Geode object registration and sprite assets are wired in the next implementation
// layer; no vanilla trigger IDs are declared here.
inline constexpr std::array<ObjectDefinition, 9> kObjects{{
    {"neon_block", "Neon Block", ObjectKind::SolidBlock, "neon"},
    {"glass_block", "Glass Block", ObjectKind::SolidBlock, "glass"},
    {"animated_block", "Animated Block", ObjectKind::SolidBlock, "animated"},
    {"changing_texture_block", "Changing Texture Block", ObjectKind::SolidBlock, "changing_texture"},
    {"double_spike", "Double Spike", ObjectKind::Hazard, "double_spike"},
    {"round_spike", "Round Spike", ObjectKind::Hazard, "round_spike"},
    {"electric_spike", "Electric Spike", ObjectKind::Hazard, "electric"},
    {"neon_spike", "Neon Spike", ObjectKind::Hazard, "neon"},
    {"animated_spike", "Animated Spike", ObjectKind::Hazard, "animated"}
}};

} // namespace chaos_objects
