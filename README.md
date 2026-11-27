# Chaos Objects

Geode mod project for Geometry Dash 2.2081 (Android target).

## Object set

### Blocks
- Neon Block
- Glass Block
- Animated Block
- Changing Texture Block

### Spikes
- Double Spike
- Round Spike
- Electric Spike
- Neon Spike
- Animated Spike

The object catalog lives in `objects/blocks.json` and its C++ counterpart in
`src/objects/blocks.hpp`.

These files define the intended objects; they are not yet a compiled or
in-game-tested Geode implementation. The next step is to connect each entry to
real editor registration, sprites, serialization, and verified collision
behavior. Existing Color Pulse, Shake, and Gravity triggers are intentionally
not included in this object set.
