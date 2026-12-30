typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} UnkCard;

typedef struct {
    u32 copy : 8;
    u32 controller : 1;
    u32 slot : 4;
    u32 unk0_13 : 4;
    u32 sourcePlayer : 1;
    u32 destination : 4;
    u32 unk0_22 : 10;
} SlotDepartureEvent;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_0222a378(int side, int count);
extern int Card_IsMonster(int id);
extern void func_ov020_022293e4(int side, int count);
extern void func_ov020_021d93dc(SlotDepartureEvent details, UnkCard *saved, int c);
extern void func_ov020_02220e5c(int event, u32 details);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021d8318(UnkCard *saved, int player, int slot, int flags);

void func_ov020_021d735c(UnkCard *saved, u32 event) {
    SlotDepartureEvent *details = (SlotDepartureEvent *)&event;
    int player = details->controller;
    int slot = details->slot;
    int opposingPlayers = details->sourcePlayer != player;
    int toGrave = details->destination == 0xe;
    int flags;

    if (saved->id == 0) {
        return;
    }
    if (slot >= 5) {
        return;
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x31), (u16)slot,
        (u16)!toGrave, (u16)(opposingPlayers ? 1 : 0));
    if (toGrave) {
        func_ov020_0222a378(saved->player, 1);
        if (Card_IsMonster(saved->id) != 0) {
            func_ov020_022293e4(saved->player, 1);
        }
    }
    func_ov020_021d93dc(*details, saved, 0);
    func_ov020_02220e5c(0x16, event);
    flags = 6;
    if (opposingPlayers) {
        flags |= 1;
    }
    if (Ov020_CountActiveCards(0x1332) != 0) {
        flags |= 0x10000;
    }
    func_ov020_021d8318(saved, player, slot, flags);
}
