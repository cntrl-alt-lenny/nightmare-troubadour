typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    int unk0;
    char pad4[0x7c8];
} Unk_Player;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    int unk0;
    char pad4[0x294];
    UnkCard unk298[1];
    char pad29c[0x530];
} UnkPlayer;

typedef struct {
    char pad0[0xa04];
    int unka04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_Player data_ov020_0228105c[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];

extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void func_ov020_021dadcc(int player);
extern void func_ov020_021d4550(int player);
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern void Ov020_QueueSetLifePoints(int player, int lifePoints);

int Ov020_ResolveReversalQuiz(Ov020Effect *self) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (data_ov020_0228105c[self->player & 1].unk0 == 0) return 0;
        if (gOv020_PlayerTypes[self->player] == 1)
            data_ov020_0228204c.unka04 = 0;
        else
            func_ov020_021b88fc(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 15);
        return 0x7f;
    case 0x7f:
        data_ov020_02280274.unk4a4 = data_ov020_0228204c.unka04;
        Ov020_RequestCardListChoice(1 - self->player, self->id, data_ov020_0228204c.unka04);
        return 0x7e;
    case 0x7e:
        if (Ov020_IsCardVisible(self->player, 13, 0) == 0) {
            func_ov020_021dadcc(self->player);
            func_ov020_021d4550(self->player);
            func_ov020_021dadcc(self->player);
        }
        return 0x7d;
    case 0x7d: {
        int id = data_ov020_0228104c[self->player & 1].unk298[0].id;
        switch (data_ov020_02280274.unk4a4) {
        case 0:
            if (!Card_IsMonster(id)) return 0;
            break;
        case 1:
            if (Card_GetType(id) != 0x16) return 0;
            break;
        case 2:
            if (Card_GetType(id) != 0x17) return 0;
            break;
        }
        Ov020_QueueSetLifePoints(self->player, data_ov020_0228104c[(1 - self->player) & 1].unk0);
        Ov020_QueueSetLifePoints(1 - self->player, data_ov020_0228104c[self->player & 1].unk0);
        return 0;
    }
    }
    return 0;
}
