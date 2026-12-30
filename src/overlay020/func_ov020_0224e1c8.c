typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Ov020Effect Ov020Effect;

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
} UnkState;

typedef struct {
    u8 pad0[0xa28];
    int unka28;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_0222ba00(Ov020Effect *effect, Ov020SlotTest test);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern int func_ov020_0224ffac(int player, u32 mask, int arg2);
extern int func_ov020_022502c0(int player, u32 mask);
extern int func_ov020_022503c0(int player, u32 mask, int unk2);
extern int func_ov020_022507fc(int player, u32 mask, int unk2, int unk3);
extern int Ov020_AiPickRandomSlot(int player, unsigned int mask);

void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test) {
    u32 mask = func_ov020_0222ba00(data_ov020_02280274.unk484, test);
    int slot;

    data_ov020_0228204c.unka28 = player;
    switch (id) {
    case 1:
        slot = func_ov020_022503c0(1 - player, mask, 0);
        if (slot >= 0) {
            func_ov020_0222c098(1 - player, slot, 0, 0xb);
            return;
        }
        slot = func_ov020_0224ffac(player, mask, 0);
        if (slot >= 0) {
            func_ov020_0222c098(player, slot, 0, 0xb);
            return;
        }
        break;
    case 0x1147:
    case 0x1254:
    case 0x12e3:
    case 0x1470:
    case 0x1711:
    case 0x1738:
    case 0x17f2:
        slot = func_ov020_022503c0(1 - player, mask, 1);
        if (slot >= 0) {
            func_ov020_0222c098(1 - player, slot, 0, 0xb);
            return;
        }
        slot = func_ov020_022502c0(player, mask);
        if (slot >= 0) {
            func_ov020_0222c098(player, slot, 0, 0xb);
            return;
        }
        break;
    case 0x1391:
    case 0x151e:
        slot = func_ov020_022507fc(player, mask, 1, 0);
        if (slot >= 0) {
            func_ov020_0222c098(player, slot, 0, 0xb);
            return;
        }
        break;
    case 0x140a:
    case 0x1476:
    case 0x148a:
        slot = func_ov020_022507fc(1 - player, mask, -1, -1);
        if (slot >= 0) {
            func_ov020_0222c098(1 - player, slot, 0, 0xb);
            return;
        }
        slot = func_ov020_022507fc(player, mask, 1, 1);
        if (slot >= 0) {
            func_ov020_0222c098(player, slot, 0, 0xb);
            return;
        }
        break;
    }
    slot = Ov020_AiPickRandomSlot(1 - player, mask);
    if (slot >= 0) {
        func_ov020_0222c098(1 - player, slot, 0, 0xb);
        return;
    }
    slot = Ov020_AiPickRandomSlot(player, mask);
    if (slot >= 0) {
        func_ov020_0222c098(player, slot, 0, 0xb);
    }
}
