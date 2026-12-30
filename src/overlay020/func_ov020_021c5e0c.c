typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    int lifePoints;
    char pad4[8];
    u32 handCount;
    char pad10[0x148];
    Ov020CardWord hand[0x19d];
} Ov020Player;

typedef struct {
    u32 count;
    char pad4[0x7c8];
} UnkCount;

extern Ov020Player data_ov020_0228104c[];
extern UnkCount data_ov020_02281058[];
extern u32 Card_GetLevel(int id);

int func_ov020_021c5e0c(int player) {
    u32 i = 0;
    int count = 0;

    if (i < data_ov020_02281058[player & 1].count) {
        do {
            if ((int)Card_GetLevel(data_ov020_0228104c[player & 1].hand[i].id) >= 5) {
                count++;
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].handCount);
    }
    return count;
}
