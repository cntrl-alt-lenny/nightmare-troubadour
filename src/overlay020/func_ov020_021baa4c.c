typedef unsigned int u32;

typedef struct {
    int randomSeed;
    int localPlayer;
    int playerType[2];
    int startingPlayer;
} Ov020DuelInfo;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020DuelInfo gOv020_DuelInfo;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_UpdateDuelRecordMax(int id, int value);
extern int func_ov020_021c3a58(int player, int slot);
extern int Card_IsToken(int id);
extern int Card_HasSameName(int first, int second);
extern void Ov020_SetDuelRecord(int id, int value);

void func_ov020_021baa4c(void) {
    int cards[5];
    int count = 0;
    int unusable = 0;
    int i, j;
    int matching;

    for (i = 0; i <= 4; i++) {
        int found = func_ov020_021ca8b8(gOv020_DuelInfo.localPlayer, i)->unk0;
        if (found != 0) {
            cards[count++] = found;
            Ov020_UpdateDuelRecordMax(0, Ov020_GetSlotAttack(gOv020_DuelInfo.localPlayer, i));
        }
        if (func_ov020_021c3a58(gOv020_DuelInfo.localPlayer ^ 1, i) == 0) {
            unusable++;
        }
    }
    if (count >= 3) {
        for (i = 0; i <= count - 3; i++) {
            if (Card_IsToken(cards[i]) == 0) {
                matching = 0;
                for (j = i + 1; j < count; j++) {
                    if (Card_HasSameName(cards[i], cards[j]) != 0) {
                        matching++;
                    }
                }
                if (matching >= 2) {
                    Ov020_SetDuelRecord(0x1e, 1);
                }
            }
        }
    }
    if (count == 5) {
        Ov020_SetDuelRecord(0x1f, 1);
    }
    if (unusable == 5) {
        Ov020_SetDuelRecord(0x20, 1);
    }
}
