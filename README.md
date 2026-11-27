# Chaos Objects

Geode mod project for Geometry Dash 2.2081 (Android arm64).

## Blocks
- Neon Block — shiny-outline sprite, solid-block collision.
- Glass Block — translucent beveled sprite, solid-block collision.
- Animated Block — distinct mechanical sprite (currently static).
- Changing Texture Block — distinct gradient sprite (currently static).

## Spikes
- Double Spike — distinct multi-spike sprite, standard spike collision.
- Round Spike — round hazard sprite, standard spike collision.
- Electric Spike — electric visual sprite, standard spike collision.
- Neon Spike — shiny-outline sprite, standard spike collision.
- Animated Spike — fireball visual sprite (currently static), standard spike collision.

## Custom trigger entries
- Random — inherits native Random Trigger behavior and settings.
- Speed — inherits native TimeWarp behavior and settings.
- Screen Effect — inherits native Shock Wave shader trigger behavior and settings.
- Chaos — inherits native Advanced Random behavior and settings.

Color Pulse, Shake and Gravity are not duplicated.

## Implementation notes
Custom objects use built-in Geometry Dash sprite frames, not a new custom sprite atlas yet.
Animated Block and Animated Spike are visual prototypes and do not animate yet.
The trigger entries reuse native trigger implementations; they are custom editor entries,
not newly invented trigger engines. Build success does not replace in-game testing on
Geometry Dash 2.2081 Android arm64.
