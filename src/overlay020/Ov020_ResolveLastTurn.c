typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_e : 2;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_e : 8;
    u32 index : 7;
    u32 unk0_1d : 3;
} Unk_Card;

typedef struct {
    u8 pad0[0xc];
    int handCount;
    u8 pad10[0x148];
    Unk_Card hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u32 flags;
} Unk_0228104c;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9b4[0x7c];
    int selectedArea;
    int selectedIndex;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int targetIndex;
} UnkState;

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

extern UnkState data_ov020_02280274;
extern Unk_0228104c data_ov020_0228104c;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c53c(Ov020SlotTest filter);
extern int func_ov020_0222c4dc(void);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern u32 func_ov020_021d7510(Ov020Effect *effect, u32 mask);
extern void func_ov020_021d4d9c(int player, void *card, int a);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveLastTurn(Ov020Effect *effect) {
    if (effect->category == 0) {
        switch (data_ov020_02280274.resolveResult) {
        case 0x80:
            if (data_ov020_0228104c.flags & 1) {
                return 0;
            }
            data_ov020_02280274.targetIndex = 0x10;
            if (Ov020_CountFittingSlots(effect) != 0) {
                if (gOv020_PlayerTypes[effect->player] == 1) {
                    func_ov020_0224e1c8(effect->player, effect->id, Ov020_EffectStillFitsSlot);
                } else {
                    func_ov020_021b8a00(effect->player, 0x7c);
                    func_ov020_0222c53c(Ov020_EffectStillFitsSlot);
                }
                return 0x7f;
            }
            return 0x7d;
        case 0x7f:
            if (func_ov020_0222c4dc() == 0) {
                return 0x80;
            }
            data_ov020_02280274.targetIndex = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
            return 0x7e;
        case 0x7e:
            if (data_ov020_02280274.targetIndex <= 4) {
                Ov020_QueueAddSlotEffect(effect->player, data_ov020_02280274.targetIndex, effect->id, 1, 0);
            }
            return 0x7d;
        case 0x7d: {
            u32 mask = -1;
            if (data_ov020_02280274.targetIndex != 0x10) {
                mask &= ~(1 << (data_ov020_02280274.targetIndex + (effect->player << 4)));
            }
            func_ov020_021d7510(effect, mask);
            return 0x7c;
        }
        case 0x7c: {
            int i;
            for (i = 0; i < 2; i++) {
                int side = data_ov020_0228204c.turnPlayer ^ i;
                UnkPlayer *row = &data_ov020_0228104c.players[side & 1];
                if (row->handCount != 0) {
                    func_ov020_021d4d9c(side, row->hand, 0);
                    return 0x7c;
                }
            }
            return 0x7b;
        }
        case 0x7b:
            Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, 1, 0);
            return 0;
        }
    }
    return 0;
}
