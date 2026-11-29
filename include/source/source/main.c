#include <tonc.h>
#include "game.h"

int main(void) {
    irq_init(NULL);
    irq_add(II_VBLANK, NULL);

    REG_DISPCNT = DCNT_MODE0 | DCNT_BG0 | DCNT_OBJ | DCNT_OBJ_1D;
    tte_init_se_default(0, BG_CBB(0) | BG_SBB(30));

    game_init_new();
    g_story_flags |= FLAG_VILLAGE_ENTERED;

    dialog_show("Narratore", "Il villaggio natale e' ridotto in cenere", "sotto una nebbia che non appartiene al vento.");
    dialog_show("Darius", "Restiamo uniti. Qui non c'e' stato un", "semplice saccheggio: cercavano qualcosa.");
    dialog_show("Soren", "L'altare e' profanato da un'ombra antica...", "Dobbiamo scoprire chi ha colpito e perche'.");

    int player_x = 104;
    int player_y = 64;

    while (1) {
        VBlankIntrWait();
        key_poll();

        int dx = key_tri_horz();
        int dy = key_tri_vert();
        player_x += dx * 2;
        player_y += dy * 2;

        if (player_x < 8) player_x = 8;
        if (player_x > 216) player_x = 216;
        if (player_y < 8) player_y = 8;
        if (player_y > 88) player_y = 88;

        if (key_hit(KEY_L)) {
            g_leader_idx = (g_leader_idx + NUM_HEROES - 1) % NUM_HEROES;
        }
        if (key_hit(KEY_R)) {
            g_leader_idx = (g_leader_idx + 1) % NUM_HEROES;
        }
        if (key_hit(KEY_START)) {
            game_save_sram();
            dialog_show("Sistema", "Partita salvata su memoria SRAM.", "Pronto per la Anbernic RG40XX H.");
        }

        tte_erase_screen();
        Hero *leader = &g_heroes[g_leader_idx];
        tte_printf("#{P:8,8}CAPO: %s (%s)", leader->name, leader->field_skill_it);
        tte_printf("#{P:8,20}L/R: Cambia | START: Salva");
        tte_printf("#{P:%d,%d}@", player_x, player_y);
    }

    return 0;
}
