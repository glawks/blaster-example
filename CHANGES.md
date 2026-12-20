# Changes from RACRL's Blaster Dev 0.5.5

This folder is RACRL's "Expanded Arsenal - Blaster Dev" 0.5.5 (GPL-3.0-or-later),
ported by glawks in December 2026 to run as a custom weapon of `openrac-weapons`
(the framework in this repository). It is still GPL-3.0-or-later. RACRL's
LICENSE, `notices/` and SPDX headers are kept. Below is every change.

## Kept unchanged

`src/assets.h`, `barrel.h`, `blaster.h`, `blaster_play.h`, `blaster_target.h`,
`blaster_tone.h`, `feedback.h`, `gc_world.h`, `grip.h`,
`presentation.h`, `sprites.h`, `voices.h`, `world.h`, `local/falloff.glb`,
`local/falloff.png`, `billboard.py`, `LICENSE`, `notices/`. (`gc_damage.h`: one line changed since 0.8.0.)

## Removed

- `src/registry.h`, `src/catalog.h`: bound item 15 and filled its row from the
  Gravity Bomb row. The framework now owns the item (borrowed id 33, look 42).
- `src/icons.h`: installed the HUD icon into item 15's row.
- `src/grid.h`, `src/pages.h`: quick select pages and wheels.
- `src/vendor.h`: the Barlow vendor row.
- `src/session.h`: swapped item 15's fields around saves.
- `src/crt.def`, `src/kernel32.def`, `build.py`, `sdk/`, `lib/`: RACRL's own
  build. The mod is built by this repository's CMake against the pinned SDK.

## Added

- `src/framework.h`: finds `openrac-weapons/registry` v1 in `on_mods_loaded`
  and registers `racrl-blaster/blaster` (look 42, 200 max ammo, 100 at start,
  `ORW_FIRE_CUSTOM`, three levels). Provides the names the weapon files use
  (`binding_for`, `primary`, `ITEM` = 33, `registry`), the trigger callback
  that gives the fire button state, and the framework's ammo, XP and level.
- `CMakeLists.txt`, `CHANGES.md`.
- `src/local_files.h` and `tools/embed_local.py` (0.1.2): `local/falloff.glb`
  and `.png` as bytes, written into the mod folder at load, because the SDK
  packager leaves `local/` out of the archive (0.1.0 and 0.1.1 drew no bolts).
- `LICENSE-THIRD-PARTY.txt` (0.1.2): `notices/` joined, so the archive has it.

## Changed

- `src/blaster_mod.c`
  - Includes `framework.h` instead of the removed headers.
  - `_fltused` only when not built with MSVC (its runtime defines it).
  - No `on_pad` callback: `held` comes from the framework's trigger callback,
    because openrac-weapons masks Circle for a custom-fire weapon first.
  - The per-load item binding and Oozla auto-grant are gone. The frame waits
    for registration and the prop, then reads ammo, owned and in-hand from
    the framework. "Selected" is the framework saying the weapon is in hand.
  - Each shot asks the framework's `shoot()` for its round instead of writing
    `AMMO(15)`. A refused shot is not launched.
  - The selection log line shows the framework's XP and level.
  - Load: no item-binding check; no `Item_Give`, `Text_ById`, HUD texture or
    menu text functions; no `Save_Serialize`, `Item_Colors`,
    `Vendor_BuildList` or `Weapon_TakeAmmo` hooks. `Moby_GetHitMessage` and
    `Moby_RecordDeath` stay (kill credit). Mod id `racrl-blaster`, 0.1.0.
- `src/assets.h` (0.1.1): finds its own folder from the port's `plugins_folder`
  (plus `racrl-blaster`) before falling back to the DLL's path, makes
  `local/` if missing, and logs why a cache file could not be written.
- `src/equipment.h`: the `Weapon_TakeAmmo` guard and `isolate_button` are
  gone (the framework blocks the native spend and masks the button).
  `isolate_hand`/`release_hand` stay.
- `openrac-mod.json`: id, name, version, author and description; requires
  `openrac-weapons >= 0.8.0`; hooks reduced to `rac2.moby.record_death` and
  `rac2.combat.get_hit`; no plugin entry (the build writes it).
- `README.md`: a note at the top about the port.

## Behaviour that follows

- Kill credit: `gc_damage.h` still writes the item into the dying moby's
  credit byte before the game's `Moby_RecordDeath`; that item is now 33, and
  openrac-weapons moves the XP the game gives id 33 to the Blaster's own XP.
- Still NTSC-U only. Since 0.1.3 it works on every planet (`blaster_mod.c` and
  `presentation.h` no longer check for levels 1 and 4). Where the hidden hit
  sender (class 0x4a8) cannot spawn, hits are skipped, as in RACRL's code.

## 0.2.0 (18 Dec 2026)

- RACRL's `icons.h` is back, unchanged. After each level load the mod installs RACRL's own Blaster icon (key 61515, from `hud_icon`) into the game's icon tables, and hands it to openrac-weapons with `set_icon` (0.13.0 or later; older versions keep the Gravity Bomb icon). The quick select slot and the HUD then show the Blaster's own picture.

## 0.3.0 (18 Dec 2026)

- `include/openrac-weapons/service.h` updated to openrac-weapons 0.24.0's (service v1, stable).
- `src/framework.h` sets `price = 2500` (the RaC1 Blaster's price), so the Blaster is sold on the vendor's custom page with openrac-weapons 0.24.0 or later. Older frameworks ignore the field.

## 0.3.1 (18 Dec 2026)

- `src/framework.h` passes `menu_model_game`/`menu_model_source` (RaC1's
  `level_00/mobys/moby_168.glb`), so openrac-weapons 0.28.0+ shows the Blaster in
  the vendor's preview instead of the Gravity Bomb. The hand model is unchanged
  (RACRL's own). Older frameworks ignore the fields.
- `include/openrac-weapons/service.h` updated from openrac-weapons 0.28.0.

## 0.3.2 (18 Dec 2026)

- `src/framework.h` sets `menu_model_scale = 4` and `menu_model_rotation = {-45, -90, 0}`,
  so the vendor preview shows the Blaster upright at the size of the stock weapons
  (values found in game with openrac-weapons 0.28.1's tuning settings).

## 0.4.0 (18 Dec 2026)

- Built against openrac-weapons 0.37.0's re-laid-out service v1 (`include/openrac-weapons/service.h`
  copied from the framework); the description is filled in the new field order and sets
  `vendor_planet = 0` (sold from the start). Requires openrac-weapons >= 0.37.0.

## 0.5.0 (18 Dec 2026)

- `assets/blaster.png` (a generic AI-made example picture, supplied by glawks) is the Blaster's picture on the Weapons screen, passed as
  `menu_picture` (openrac-weapons 0.39.0+; older versions ignore it). The assets folder is
  declared in the manifest and copied into the package. Service header copied from 0.39.0.

## 0.5.1 (19 Dec 2026)

- `src/icons.h` is no longer unchanged: each place where `install_icon` gives up now records why, and the log line "icon 61515 not installed" names the reason (with the free and needed bytes when the level arena is too full). On Endako (level 3) the icon is not installed, so the quick select slot and HUD fall back to the look's (Mini-Nuke) icon; this finds out why. No change in behaviour.

## 0.5.2 (19 Dec 2026)

- The Blaster's icon now fits on Endako. RACRL's `install_icon` wanted 4096 spare bytes in the HUD memory pool beyond the icon's 5956, and Endako's pool has only 9648 free. The game only takes from that pool while a level loads, and the icon goes in during play after that, so the spare is now 512 bytes.

## 0.6.0 (19 Dec 2026)

- `src/icons.h` is removed again: this mod no longer writes the game's icon tables. Needs openrac-weapons 0.41.0, which owns the icon tables (its docs/23). At registration the mod turns RACRL's `hud_icon` picture (256-colour CSM1 palette and 32 by 32 indices, from the prepared RaC1 HUD bank) into RGBA and hands it over once with `set_icon_pixels`; the framework puts it in after each level load, in one batch with every other custom weapon's icon. `service.h` is the framework's 0.41.0 copy (`set_icon` replaced by `set_icon_pixels`). The 0.5.1/0.5.2 changes to `icons.h` go with it.

## 0.7.0 (20 Dec 2026)

- The framework is now Custom Weapon Framework (mod id `custom-weapon-framework`, 0.57.0). `requires` names the new id, and `service.h` is the framework's 0.57.0 copy, so the service looked up is `custom-weapon-framework/registry`. The framework's test tab is now only in its Developer mode; players buy the Blaster at a vendor.

## 0.8.0 (20 Dec 2026)

- `src/gc_damage.h` (one line) posts each hit with the framework's `post_hit_ex` (Custom Weapon Framework 0.58.0+) through `orw_post_hit` in `src/framework.h`, with the same hit as before. The framework then gives a kill to the Blaster even when the player switched to another custom weapon before the enemy died. With an older framework it calls `moby_hit` as before. `service.h` is the framework's 0.58.0 copy.
