#include "game.h"
#include <string.h>

#define SAVE_MAGIC 0x43534731 // "CSG1"
#define SRAM_BASE  ((volatile u8*)0x0E000000)

Hero g_heroes[NUM_HEROES];
u32 g_story_flags = 0;
int g_leader_idx = 0;

void game_init_new(void) {
    g_story_flags = 0;
    g_leader_idx = 0;

    g_heroes[0] = (Hero){
        .name = "Darius",
        .hero_class = CLASS_WARRIOR,
        .field_skill_it = "Spinge blocchi e para con lo scudo",
        .hp = 110, .max_hp = 110, .mp = 20, .max_mp = 20,
        .atk = 24, .def = 22, .mag = 8, .spd = 12,
        .level = 1, .xp = 0, .active = 1,
        .palette_tint = RGB15(10, 18, 31)
    };

    g_heroes[1] = (Hero){
        .name = "Bram",
        .hero_class = CLASS_BARBARIAN,
        .field_skill_it = "Sfonda muri crepati e massi",
        .hp = 130, .max_hp = 130, .mp = 10, .max_mp = 10,
        .atk = 30, .def = 15, .mag = 5, .spd = 13,
        .level = 1, .xp = 0, .active = 1,
        .palette_tint = RGB15(31, 18, 8)
    };

    g_heroes[2] = (Hero){
        .name = "Lyra",
        .hero_class = CLASS_RANGER,
        .field_skill_it = "Colpisce leve lontane e usa corda",
        .hp = 88, .max_hp = 88, .mp = 30, .max_mp = 30,
        .atk = 22, .def = 13, .mag = 12, .spd = 22,
        .level = 1, .xp = 0, .active = 1,
        .palette_tint = RGB15(8, 26, 12)
    };

    g_heroes[3] = (Hero){
        .name = "Kael",
        .hero_class = CLASS_THIEF,
        .field_skill_it = "Apre serrature e disattiva trappole",
        .hp = 82, .max_hp = 82, .mp = 25, .max_mp = 25,
        .atk = 21, .def = 12, .mag = 10, .spd = 26,
        .level = 1, .xp = 0, .active = 0,
        .palette_tint = RGB15(20, 10, 28)
    };

    g_heroes[4] = (Hero){
        .name = "Elowen",
        .hero_class = CLASS_MAGE,
        .field_skill_it = "Accende bracieri e cristalli magici",
        .hp = 74, .max_hp = 74, .mp = 65, .max_mp = 65,
        .atk = 10, .def = 10, .mag = 32, .spd = 15,
        .level = 1, .xp = 0, .active = 0,
        .palette_tint = RGB15(28, 10, 16)
    };

    g_heroes[5] = (Hero){
        .name = "Soren",
        .hero_class = CLASS_CLERIC,
        .field_skill_it = "Purifica altari e illumina zone oscure",
        .hp = 92, .max_hp = 92, .mp = 55, .max_mp = 55,
        .atk = 14, .def = 16, .mag = 24, .spd = 14,
        .level = 1, .xp = 0, .active = 1,
        .palette_tint = RGB15(31, 30, 20)
    };
}

int game_save_sram(void) {
    SaveData data;
    memset(&data, 0, sizeof(SaveData));
    data.magic = SAVE_MAGIC;
    data.story_flags = g_story_flags;
    data.active_leader = g_leader_idx;
    memcpy(data.heroes, g_heroes, sizeof(g_heroes));

    const u8 *src = (const u8*)&data;
    for (u32 i = 0; i < sizeof(SaveData); i++) {
        SRAM_BASE[i] = src[i];
    }
    return 1;
}

int game_load_sram(void) {
    SaveData data;
    u8 *dst = (u8*)&data;
    for (u32 i = 0; i < sizeof(SaveData); i++) {
        dst[i] = SRAM_BASE[i];
    }
    if (data.magic != SAVE_MAGIC) {
        return 0;
    }
    g_story_flags = data.story_flags;
    g_leader_idx = data.active_leader;
    memcpy(g_heroes, data.heroes, sizeof(g_heroes));
    return 1;
}

void dialog_show(const char *speaker, const char *line1, const char *line2) {
    tte_erase_screen();
    if (speaker && speaker[0] != '\0') {
        tte_printf("#{P:16,104}[%s]", speaker);
    }
    if (line1) {
        tte_printf("#{P:16,118}%s", line1);
    }
    if (line2) {
        tte_printf("#{P:16,130}%s", line2);
    }
    tte_printf("#{P:168,144}[A: Avanti]");

    while (1) {
        VBlankIntrWait();
        key_poll();
        if (key_hit(KEY_A)) {
            while (key_is_down(KEY_A)) {
                VBlankIntrWait();
                key_poll();
            }
            break;
        }
    }
}
int main(void) {
    irq_init(NULL);
    irq_add(II_VBLANK, NULL);
    irq_enable(II_VBLANK);

    REG_DISPCNT = DCNT_MODE0 | DCNT_BG0;
    tte_init_se_default(0, BG_CBB(0) | BG_SBB(31));

    game_init_new();
    dialog_show("Darius", "Le Cronache del Sigillo", "hanno inizio...");

    while (1) {
        VBlankIntrWait();
    }
}
int main(void) {
    *(volatile u16*)0x04000000 = 0x0403;

    volatile u16 *vram = (volatile u16*)0x06000000;
    for (int y = 0; y < 160; y++) {
        for (int x = 0; x < 240; x++) {
            if (y >= 100 && y <= 152 && x >= 10 && x <= 230) {
                vram[y * 240 + x] = RGB15(4, 6, 14);
            } else {
                vram[y * 240 + x] = RGB15(2, 10, 22);
            }
        }
    }

    game_init_new();

    while (1) {
        while ((*(volatile u16*)0x04000006) >= 160) {}
        while ((*(volatile u16*)0x04000006) < 160) {}
    }
}

