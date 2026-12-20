# FLESH & STEEL (Geode mod) - v0.1.0 (UNBUILT / UNTESTED)

**Status: source only. Nothing here has been compiled or run in Geometry Dash.**
Written against Geode SDK 6.1.0 + geode-sdk/bindings (hook names, enums and fields checked in the headers).

## Build
1. Install Geode CLI + SDK 6.1.0, set `GEODE_SDK`.
2. `geode build` in this folder (or cmake). Output: `bblot.flesh-and-steel.geode` -> put in GD's `geode/mods`.
3. Verify `gd` versions in mod.json match your game (set to 2.2081; bindings also contain 2.2091).

## Settings (persisted by Geode)
Theme (Gore/Mechanical/Vanilla), death effects, collision-specific effects, progressive damage, screen flash, trails (toggle only), particle quality, sounds, volume. A "FLESH & STEEL" button on the main menu opens the settings popup.

## Sounds (optional, none shipped) - put in resources/ as .ogg
gore_impact, gore_splash, gore_death, gore_damage, mech_metal_impact, mech_grinding, mech_breakdown, mech_spark. Missing files are skipped.

## Implemented (in code, untested)
Theme setting + live refresh; PlayLayer death hook that runs the original first; collision classification from the object passed to destroyPlayer (Spike/Saw/Wall/Unknown); pooled capped particles (3 quality presets); programmatic overlay with 4 damage stages on all gamemodes; flash; debounced sounds; cleanup on reset/quit.

## Not done / limitations
- No sprite art: overlays are drawn with CCDrawNode, not per-gamemode textures. Gamemode-specific art (8 x 2 sets) is NOT made.
- Floor/Ceiling are not distinguished (callback gives no object); they use the Unknown fallback.
- Saw vs spike uses a hand-written object-ID list (unverified).
- Custom trails, mechanical smoke, wires, cracked casing overlays: not implemented (trails setting is a placeholder).
- Particle position uses the player's position in the object layer; check alignment in-game.
- Settings UI is Geode's auto-generated popup, not a custom menu.

## Getting the .geode file without installing anything
Push this folder to a GitHub repo -> Actions tab -> "Build Mod" -> download the "Build Output" artifact (contains the .geode). Workflow is based on Geode's standard template and is untested; Windows only. Add a macOS/Android job if needed.
