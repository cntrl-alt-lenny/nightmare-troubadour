typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x14];
    u32 atk;
    u8 pad18[0x28 - 0x18];
} Ov020BattleCard;

typedef struct {
    int amount;
    int source;
    int slot;
    int target;
    int targetSlot;
} Ov020BattleDamage;

typedef struct {
    int player;
    int other;
    int direct;
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
    int unk24;
    Ov020BattleCard sides[2];
    Ov020BattleDamage damage[2];
    u8 padA0[0x114 - 0xa0];
} Ov020Battle;

typedef struct {
    int unk0;
    u8 pad4[0x28 - 4];
} Unk_0227f964;

typedef struct {
    int unk0;
    u8 pad4[0x7cc - 4];
} UnkPlayer;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
} AttackPrediction;

#define EFFECT_ACTIVE(p, s) \
    (~((Ov020_GetSlot(p, s)->unk14 >> 1) & 1) & \
     (Ov020_GetSlot(p, s)->unkC & ~((Ov020_GetSlot(p, s)->unk14 >> 5) & 1)))

extern Ov020Battle gOv020_Battle;
extern Unk_0227f964 data_ov020_0227f964[];
extern Unk_0227f964 data_ov020_0227f968[];
extern UnkPlayer gOv020_Duel[];

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void func_ov020_021b7bd8(int apply, int arg1);
extern int func_ov020_021c45c8(int player, int cardId);
extern void func_ov020_021b6430(int apply, int arg1);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

void func_ov020_02249dfc(int player, int source, int target, AttackPrediction *out) {
    Ov020Battle saved;
    int force;
    int i;
    int count;

    out->unk4 = 0;
    out->unk10 = source;
    out->unk14 = target;
    out->unk20 = 0;
    out->unk24 = 0;
    out->unk18 = 0;
    out->unk1C = 0;
    if (EFFECT_ACTIVE(player, source)) {
        switch (Ov020_GetSlot(player, source)->id) {
        case 0x1524:
        case 0x15e0:
        case 0x17d7:
        case 0x17d8:
        case 0x1829:
            if (Ov020_GetSlot(1 - player, target)->unkC == 0 &&
                Ov020_GetSlot(1 - player, target)->unk8 != 0) {
                out->unkC = 1;
                out->unk1C = 1;
                return;
            }
            break;
        }
    }
    /* The battle is calculated in the live workspace, which is restored at the end. */
    saved = gOv020_Battle;
    force = 0;
    gOv020_Battle.direct = 0;
    gOv020_Battle.player = player;
    gOv020_Battle.slot = source;
    gOv020_Battle.other = 1 - player;
    gOv020_Battle.otherSlot = target;
    func_ov020_021b7bd8(0, 1);
    for (count = func_ov020_021c45c8(1 - player, 0x1381); count != 0; count--) {
        gOv020_Battle.sides[player].atk /= 2;
    }
    func_ov020_021b6430(0, 1);
    for (i = 0; i < 2; i++) {
        if (player == gOv020_Battle.damage[i].target) {
            out->unk20 += gOv020_Battle.damage[i].amount;
        } else {
            out->unk24 += gOv020_Battle.damage[i].amount;
        }
    }
    if (((Ov020_GetSlot(player, source)->unk14 >> 5) & 1) == 0) {
        switch (Ov020_GetSlot(player, source)->id) {
        case 0x10a6:
        case 0x1657:
        case 0x172c:
            out->unk1C = 1;
            out->unk18 = 1;
            break;
        case 0x13cb:
            if (Ov020_GetSlot(1 - player, target)->unk8 == 0) {
                out->unk24 += 500;
            }
            break;
        case 0x16bf:
            force = 1;
            break;
        }
    }
    if (EFFECT_ACTIVE(1 - player, target)) {
        switch (Ov020_GetSlot(1 - player, target)->id) {
        case 0x10a6:
        case 0x1657:
        case 0x172c:
            out->unk1C = 1;
            out->unk18 = 1;
            break;
        case 0x129a:
            if (Ov020_GetSlot(1 - player, target)->unk8 == 0) {
                out->unk20 += Ov020_GetSlotAttack(player, source);
                out->unk1C = 1;
            }
            break;
        }
    }
    if (Ov020_SlotHasEffect(player, 0xb, 0x1669) != 0) {
        force = 1;
    }
    out->unk18 |= data_ov020_0227f964[player].unk0 | data_ov020_0227f968[player].unk0;
    out->unk1C |= data_ov020_0227f964[1 - player].unk0 | data_ov020_0227f968[1 - player].unk0;
    out->unkC = out->unk24 > 0 || out->unk1C > out->unk18;
    if (gOv020_Duel[player & 1].unk0 <= out->unk20) {
        out->unkC = 0;
    }
    if (force != 0) {
        out->unkC = 1;
    }
    gOv020_Battle = saved;
}
