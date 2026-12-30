typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    Unk_Card unk0;
    int unk4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0_0 : 2;
    u16 unk0_2 : 14;
} Unk_02281ff4;

typedef struct {
    u16 player : 1;
    u16 slot : 4;
    u16 copy : 8;
    u16 state : 2;
    u16 unk0_15 : 1;
} Ov020PackedTarget;

typedef struct {
    u8 pad0[4];
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

extern Unk_02281ff4 data_ov020_02281ff4[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d4620(int player, int area);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

void Ov020_AddTarget(Ov020Effect *effect, int player, int slot) {
    Ov020PackedTarget target;
    int cardId;

    target.player = player;
    target.slot = slot;
    target.copy = func_ov020_021ca8b8(player, slot)->unk0.unk0_13 +
                  func_ov020_021ca8b8(player, slot)->unk0.unk0_22 * 2;
    target.state = data_ov020_02281ff4[target.copy].unk0_0;
    func_ov020_021d4620(player, slot);
    Ov020_AppendEffectChoice(effect, *(u16 *)&target);
    effect->targetCount++;
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return;
    }
    if (slot > 4) {
        return;
    }
    cardId = func_ov020_021ca8b8(player, slot)->unk0.unk0_0;
    if (cardId != 0x1596 && cardId != 0x1598) {
        return;
    }
    Ov020_QueueAddSlotEffect(player, slot, 0x1596, 2, effect->copy);
}
