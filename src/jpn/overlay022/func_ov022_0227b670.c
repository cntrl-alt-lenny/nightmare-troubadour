#include "../game/ov022_shared.h"

/* The original reaches the count as a word of the whole scene; the member compiles differently in
 * the loop. */
#define SCENE_WORD(member) ((u32)&((Ov022_02267e44 *)0)->member / 4)
#define CARD_COUNT(scene, player) ((int *)(scene) + (player))[SCENE_WORD(unk11c4)]

extern void func_020272fc(int arg0, int arg1);
extern void func_02027348(int arg0, int arg1);
extern int func_02007dec(void);
extern void Ov022_LoadTradeCard(int slot, int card);
extern void func_ov022_0227bfd4(int arg0);
extern void func_ov022_0227b79c(int arg0);

void func_ov022_0227b670(int isDone) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;
    int player, i;

    if (isDone != 0) {
        int theirCard = scene->unk11CC[1][scene->unk1204[1]].id;

        func_020272fc(scene->unk11CC[0][scene->unk1204[0]].id, 1);
        func_02027348(theirCard, 1);
        func_02007dec();
        scene->unk11c4[0]--;
        scene->unk11c4[1]--;
        for (player = 0; player < 2; player++) {
            for (i = scene->unk1204[player]; i < CARD_COUNT(scene, player); i++) {
                scene->unk11CC[player][i] = scene->unk11CC[player][i + 1];
                Ov022_LoadTradeCard(i + player * 7, scene->unk11CC[player][i].id);
            }
        }
    }
    func_ov022_0227bfd4(1);
    func_ov022_0227b79c(0);
    scene->unk120c[0] = 0;
    scene->unk120c[1] = 0;
    scene->unk1214[0] = 0;
    scene->unk1214[1] = 0;
    scene->unk1204[0] = 0;
    scene->unk1204[1] = 0;
    scene->unk48--;
}
