#ifndef GAME_H
#define GAME_H

#include <tonc.h>

#define NUM_HEROES 6
#define MAX_ACTIVE_HEROES 4

typedef enum {
    CLASS_WARRIOR = 0,
    CLASS_BARBARIAN,
    CLASS_RANGER,
    CLASS_THIEF,
    CLASS_MAGE,
    CLASS_CLERIC
} HeroClass;

typedef enum {
    FLAG_VILLAGE_ENTERED = 1 << 0,
    FLAG_CLUE_BANNER     = 1 << 1,
    FLAG_CLUE_ALTAR      = 1 << 2,
    FLAG_CLUE_ELDER      = 1 << 3,
    FLAG_DUNGEON1_DONE   = 1 << 4,
    FLAG_MALAKOR_FOUND   = 1 << 5,
    FLAG_FINAL_DONE      = 1 << 6
} StoryFlags;

typedef struct {
    const char *name;
    HeroClass hero_class;
    const char *field_skill_it;
    int hp;
    int max_hp;
    int mp;
    int max_mp;
    int atk;
    int def;
    int mag;
    int spd;
    int level;
    int xp;
    int active; // 1 = nei 4 attivi, 0 = in riserva
    COLOR palette_tint;
} Hero;

typedef struct {
    u32 magic;
    u32 story_flags;
    int active_leader;
    Hero heroes[NUM_HEROES];
} SaveData;

extern Hero g_heroes[NUM_HEROES];
extern u32 g_story_flags;
extern int g_leader_idx;

void game_init_new(void);
int game_save_sram(void);
int game_load_sram(void);
void dialog_show(const char *speaker, const char *line1, const char *line2);

#endif
