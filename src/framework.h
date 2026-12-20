// SPDX-License-Identifier: GPL-3.0-or-later
// Port to openrac-weapons (glawks, Dec 2026). Replaces RACRL's registry.h, catalog.h,
// icons.h (gone in port 0.6.0), grid.h, pages.h, vendor.h and session.h: the item, its row, menus, vendor and save
// now belong to the framework, reached only through its service (openrac-weapons/service.h).
// The names the weapon files use (binding_for, primary, ITEM, registry) keep their meaning.
#include <stddef.h>
#include <openrac-weapons/service.h>

typedef struct {
    const char *key, *title, *description, *successor;
    int source, capacity, initial, pickup, rate, damage_quarters;
    int (*trigger)(Blaster *, int);
} Definition;
typedef struct {
    const Definition *def;
    int slot, rig;
    int live;
} Binding;
// RACRL's logical definition, unchanged apart from the fields only its item row used.
static const Definition original = {
    .key = "rac1.blaster",
    .title = "Blaster",
    .description = "Rapid-fire energy bolts with short-range homing.",
    .successor = "rac1.gold_blaster", // metadata only, no upgrade registered
    .source = SOURCE_BLASTER,
    .capacity = 200,
    .initial = 100,
    .pickup = 25,
    .rate = 10,
    .damage_quarters = 1,
    .trigger = trigger};

// The framework shows every custom weapon through its borrowed id 33 (Phase 1 cleared it on all
// three discs; RACRL's 15 was ruled unsafe). The look is the Gravity Bomb (42), whose row and hand
// rig (class 3299) RACRL already copied into its own item, so the held moby is the same.
enum { PROXY_ITEM = 33, LOOK_ITEM = 42, LOOK_RIG = 3299 };
static Binding primary = {.def = &original, .slot = PROXY_ITEM, .rig = LOOK_RIG};
#define ITEM (primary.slot)

// gc_damage.h resolves a shot's source token to the item it credits through this list.
static struct {
    int used;
    struct {
        int source, slot;
    } list[1];
} registry = {1, {{SOURCE_BLASTER, PROXY_ITEM}}};

static const orw_service_v1 *orw;
static uint32_t weapon; // the framework's handle, 0 before registration
static orw_weapon_info orw_state;
static int orw_held, orw_seen; // the fire button, from the framework's trigger callback

// Port 0.8.0: every hit goes through the framework (post_hit_ex, framework 0.58.0+), unchanged, so
// a kill that comes after a switch to another custom weapon still gives the Blaster its XP. On an
// older framework, the port's moby_hit as before. Returns 0 when the hit was posted, as moby_hit.
static int orw_post_hit(const openrac_hit *hit) {
    if (orw && weapon && orw->size >= offsetof(orw_service_v1, post_hit_ex) + sizeof orw->post_hit_ex &&
        orw->post_hit_ex)
        return orw->post_hit_ex(weapon, (const orw_hit *)hit) == ORW_OK ? 0 : -1;
    return api->moby_hit(self, hit);
}

static Binding *binding_for(int id) {
    return id == ITEM && primary.live ? &primary : NULL;
}
// Called by openrac-weapons each tick the weapon is in hand. It masks Circle before any other
// mod's pad callback sees it, so the button state comes from here, not from our own on_pad.
static void on_trigger(void *unused, const orw_trigger *t) {
    (void)unused;
    orw_held = t->held;
    orw_seen = ticks;
}
static void refresh_state(void) {
    orw_state.size = sizeof orw_state;
    if (!weapon || orw->info(weapon, &orw_state) != ORW_OK) {
        orw_weapon_info none = {0};
        none.size = sizeof none;
        orw_state = none;
    }
}
// Port 0.6.0: RACRL's own Blaster icon (its hud_icon picture: a 256-colour palette in the PS2's
// CSM1 order, alpha 0..0x80, then 32 by 32 indices) handed to openrac-weapons as RGBA once, at
// registration. The framework owns the game's icon tables and puts it in after each level load
// (openrac-weapons 0.41.0, set_icon_pixels); this mod no longer patches them (icons.h removed).
static void give_icon(void) {
    static uint8_t rgba[32 * 32 * 4];
    for (int j = 0; j < 1024; j++) {
        int index = hud_icon[1024 + j];
        if ((index & 24) == 8 || (index & 24) == 16)
            index ^= 24;
        const uint8_t *p = hud_icon + 4 * index;
        for (int i = 0; i < 3; i++)
            rgba[j * 4 + i] = p[i];
        rgba[j * 4 + 3] = p[3] >= 128 ? 255 : 2 * p[3];
    }
    int rc = orw->set_icon_pixels(weapon, rgba, 32, 32);
    INFO("icon given to openrac-weapons (rc=%d)", rc);
}
static void find_framework(void *unused) {
    (void)unused;
    openrac_service s = {.size = sizeof s};
    if (api->service_find(self, ORW_SERVICE_NAME, ORW_SERVICE_VERSION, &s) != OPENRAC_OK ||
        !s.table || s.table_size < sizeof(orw_service_v1)) {
        api->fail(self, "Custom Weapon Framework 0.57.0 or later is needed (service " ORW_SERVICE_NAME
                        " not found).");
        return;
    }
    orw = (const orw_service_v1 *)s.table;
    // Levels: RACRL has none of its own; these mirror our earlier Blaster so XP shows progress.
    orw_weapon_desc d = {.size = sizeof d,
                         .owner = "racrl-blaster",
                         .id = "racrl-blaster/blaster",
                         .name = original.title,
                         .description = original.description,
                         .look = LOOK_ITEM,
                         .flags = ORW_FIRE_CUSTOM,
                         .cooldown_seconds = 0, // RACRL's trigger keeps its own cadence
                         .max_ammo = original.capacity,
                         .starting_ammo = original.initial,
                         .level_count = 3,
                         .level_xp = {3000, 9000},
                         .level_max_ammo = {200, 250, 300},
                         // sold in the vendor's own list (RaC1's price), from the start
                         .price = 2500,
                         .ammo_price = 5,
                         .vendor_planet = 0,
                         // RaC1's Blaster in the vendor's preview (menus only; the hand model
                         // stays RACRL's own). Turn and fallback scale found in game (18 Dec).
                         .menu_model_game = "rac1",
                         .menu_model_source = "level_00/mobys/moby_168.glb",
                         .menu_model_scale = 4.0f,
                         .menu_model_rotation = {-45.0f, -90.0f, 0.0f},
                         // openrac-weapons 0.39.0+: its picture on the Weapons screen (this mod's
                         // assets folder; older frameworks ignore it)
                         .menu_picture = "assets/blaster.png"};
    int rc = orw->register_weapon(&d, on_trigger, NULL, &weapon);
    if (rc != ORW_OK) {
        weapon = 0;
        INFO("registration refused by openrac-weapons (rc=%d)", rc);
        return;
    }
    primary.live = 1;
    INFO("registered key=%s id=%s handle=%u slot=%d look=%d", original.key, d.id, weapon, ITEM,
         LOOK_ITEM);
    give_icon();
}
