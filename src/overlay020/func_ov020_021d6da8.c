typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 18;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
} Ov020Battle;

/* A card location packed into one command argument. */
#define MOVE_LOCATION(player, area, index) \
    (((player) & 1) | (((area) & 0x1f) << 1) | ((index) << 6))

extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 gOv020_SavedBattleSlots[];
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern int Card_IsToken(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021d8318(Unk_021ca8b8 *saved, int player, int slot, int flags);

int func_ov020_021d6da8(Ov020Effect *effect, int combatant) {
    int flags = 0;
    int player = combatant == 0 ? gOv020_Battle.player : gOv020_Battle.other;
    int slot = combatant == 0 ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
    int id = gOv020_SavedBattleSlots[combatant].unk0;

    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (id != 0) {
        if (Card_IsToken(id) != 0) {
            Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x30),
                    (u16)((slot & 0xff) | 0xff00), 0, 0);
        } else {
            int effectPlayer = effect->player;
            int owner = gOv020_SavedBattleSlots[combatant].unk0_13;

            if (effectPlayer != player) {
                flags |= 1;
            }
            Ov020_QueueCommand(0x3f, (u16)MOVE_LOCATION(player, slot, 0xff),
                    (u16)MOVE_LOCATION(owner, 0xd, 1), (u16)flags);
        }
        if (Ov020_CountActiveCards(0x1332) != 0) {
            flags |= 0x10000;
        }
        func_ov020_021d8318(&gOv020_SavedBattleSlots[combatant], player, slot, flags);
        return 1;
    }
    return 0;
}
