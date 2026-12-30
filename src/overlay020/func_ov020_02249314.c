typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x24];
    int unk24[5];
    u8 pad38[8];
    int unk40;
} Ov020AiState;

extern Ov020AiState data_ov020_0227f858;
extern Unk_021ca8b8 gOv020_Duel_Slots[5];
extern Unk_021ca8b8 gOv020_Duel_Player1Monsters[5];

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_CopyDuelBytes(void *destination, const void *source, int size);

void func_ov020_02249314(Unk_021ca8b8 (*backup)[5], int player) {
    int i;

    for (i = 0; i < 5; i++) {
        data_ov020_0227f858.unk24[i] = (Ov020_GetSlot(player, i)->unk14 >> 21) & 1;
    }
    Ov020_CopyDuelBytes(gOv020_Duel_Slots, backup[0], sizeof(backup[0]));
    Ov020_CopyDuelBytes(gOv020_Duel_Player1Monsters, backup[1], sizeof(backup[1]));
}
