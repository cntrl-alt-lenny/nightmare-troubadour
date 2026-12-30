typedef unsigned int u32;

typedef struct {
    int id;
} TradeCard;

typedef struct {
    char pad0[0x48];
    int unk48;
    char pad4c[0x1178];
    int unk11c4[2];
    TradeCard unk11cc[2][7];
    int unk1204[2];
    int unk120c[2];
    int unk1214[2];
} UnkOv022_02267e44;

/* The original reaches the count as a word of the whole scene; the member compiles differently in
 * the loop. */
#define SCENE_WORD(member) ((u32)&((UnkOv022_02267e44 *)0)->member / 4)
#define CARD_COUNT(scene, player) ((int *)(scene) + (player))[SCENE_WORD(unk11c4)]

extern UnkOv022_02267e44 data_ov022_02267e44;

extern void func_020274ec(int arg0, int arg1);
extern void func_02027538(int arg0, int arg1);
extern int func_02007ef8(void);
extern void Ov022_LoadTradeCard(int slot, int card);
extern void func_ov022_02267260(int arg0);
extern void func_ov022_02266a28(int arg0);

void func_ov022_022668fc(int isDone) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int player, i;

    if (isDone != 0) {
        int theirCard = scene->unk11cc[1][scene->unk1204[1]].id;

        func_020274ec(scene->unk11cc[0][scene->unk1204[0]].id, 1);
        func_02027538(theirCard, 1);
        func_02007ef8();
        scene->unk11c4[0]--;
        scene->unk11c4[1]--;
        for (player = 0; player < 2; player++) {
            for (i = scene->unk1204[player]; i < CARD_COUNT(scene, player); i++) {
                scene->unk11cc[player][i] = scene->unk11cc[player][i + 1];
                Ov022_LoadTradeCard(i + player * 7, scene->unk11cc[player][i].id);
            }
        }
    }
    func_ov022_02267260(1);
    func_ov022_02266a28(0);
    scene->unk120c[0] = 0;
    scene->unk120c[1] = 0;
    scene->unk1214[0] = 0;
    scene->unk1214[1] = 0;
    scene->unk1204[0] = 0;
    scene->unk1204[1] = 0;
    scene->unk48--;
}
