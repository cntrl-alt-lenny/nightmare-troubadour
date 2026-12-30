typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 8;
    u32 used : 1;
    u32 unk0_22 : 10;
} Ov020CardWord;

extern int Card_IsMonster(int id);
extern int Card_IsEffectMonster(int id);
extern u32 Ov020_FindCard(int idx);
extern int Ov020_CountActiveCards(int id);
extern int Card_GetFlipKind(int id);
extern int Ov020_IsCardVisible(int player, int loc, int idx);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_GetBattlePositionAt(int player, int loc, int idx);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern int Ov020_IsCardNegatedByField(int player, int id);
extern int func_ov020_021bec00(Ov020Effect *effect);

int func_ov020_021ee094(Ov020Effect *self) {
    if (Card_IsMonster(self->id) && Card_IsEffectMonster(self->id)) {
        u32 loc = Ov020_FindCard(self->copy);
        if (Ov020_CountActiveCards(0x148e) && Card_GetFlipKind(self->id) == 1) return 1;
        if (self->category != 2) {
            int locArea = (u8)((u16)loc >> 8);
            if ((u8)locArea <= 4) {
                int idx = (u16)(loc >> 16);
                int area = (u8)locArea;
                int player = (u8)loc;
                if (Ov020_IsCardVisible(player, area, idx)) {
                    if (Ov020_CountActiveCards(0x166c)) return 1;
                    if (Ov020_SlotHasEffect(0, 11, 0x12bf) && Ov020_GetBattlePositionAt(player, area, idx)) return 1;
                }
            }
        }
        if (self->slot <= 4 || self->slot > 10) {
            if (Ov020_SlotHasEffectValue(self->player, 11, 0x1679, 1)) return 1;
        }
        if (loc != 0x1000) {
            if (Ov020_GetCardWord((u8)loc, (u8)((u16)loc >> 8), (u16)(loc >> 16))->used) return 1;
        }
    }
    if (!Card_IsMonster(self->id)) {
        if (Ov020_SlotHasEffectValue(self->player, 11, 0x1679, 2)) return 1;
    }
    if (self->slot >= 5 && self->slot <= 10) {
        if (Ov020_IsCardNegatedByField(self->player, self->id)) return 1;
    }
    if (Ov020_CountActiveCards(0x159d) && func_ov020_021bec00(self)) return 1;
    return 0;
}
