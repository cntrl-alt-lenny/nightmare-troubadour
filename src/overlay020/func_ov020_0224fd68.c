typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} CardWord;

typedef struct {
    u32 unk0;
    char pad4[0x7c8];
} UnkCount;

typedef struct {
    char pad0[0xc];
    u32 handCount;
    char pad10[0x148];
    CardWord hand[1];
    char pad15c[0x670];
} UnkPlayer;

typedef struct {
    char pad0[0x9b8];
    int phase;
} Unk_0228204c;

typedef int (*Filter)(int player, int slot, int index);

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;

extern u32 Card_GetLevel(int id);
extern int func_ov020_02246d1c(int player, int flag, u16 id);
extern unsigned int Ov020_Random(unsigned int upperBound);
extern int func_ov020_021c5f0c(int player, u32 cardId);
extern int func_ov020_0224da28(int player, int targetId);
extern int Ov020_CountInGraveByExactId(int side, u32 id);

int func_ov020_0224fd68(int player, Filter filter) {
    u32 index;
    int highestLevelIndex = -1;
    int nightAssailant = -1;
    int serpent = -1;
    int unlimited = -1;
    int fallback = -1;
    int id;

    index = 0;
    if (index < data_ov020_02281058[player & 1].unk0) {
        do {
            if (!filter(player, 11, index)) {
                continue;
            }
            id = data_ov020_0228104c[player & 1].hand[index].id;
            if ((int)Card_GetLevel(id) > 4) {
                if (highestLevelIndex < 0 ||
                        (int)Card_GetLevel(id) > (int)Card_GetLevel(
                                data_ov020_0228104c[player & 1].hand[highestLevelIndex].id)) {
                    highestLevelIndex = index;
                }
            }
            switch (id) {
            case 0x1181:
                serpent = index;
                break;
            case 0x179a:
                nightAssailant = index;
                break;
            }
            if (func_ov020_02246d1c(player, 1, (u16)id) == 0) {
                if (unlimited < 0 || Ov020_Random(2)) {
                    unlimited = index;
                }
            } else {
                if (fallback < 0 || Ov020_Random(2)) {
                    fallback = index;
                }
            }
        } while (++index < data_ov020_0228104c[player & 1].handCount);
    }
    if (func_ov020_021c5f0c(player, 0x12ea) > -1 || func_ov020_021c5f0c(player, 0x1366) > -1 ||
            func_ov020_0224da28(player, 0x137d)) {
        if (highestLevelIndex >= 0) {
            return highestLevelIndex;
        }
    }
    if (Ov020_CountInGraveByExactId(player, 0x179a) && data_ov020_0228204c.phase != 5) {
        if (nightAssailant >= 0) {
            return nightAssailant;
        }
    }
    if (serpent >= 0) {
        return serpent;
    }
    if (unlimited >= 0) {
        return unlimited;
    }
    return fallback;
}
