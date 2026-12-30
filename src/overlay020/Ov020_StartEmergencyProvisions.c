typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4;
    u16 unk6;
    u16 targets[3];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int startState;
} UnkState;

typedef struct {
    u8 pad0[0xa28];
    int selectionPlayer;
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
} Unk_0228204c;

extern int gOv020_PlayerTypes[];
extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern void func_ov020_0224e1c8(int player, int id, int (*fits)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern int func_ov020_0222c4dc(void);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_StartEmergencyProvisions(Ov020Effect *self, Ov020Effect *other) {
    switch (data_ov020_02280274.startState) {
    case 0:
        self->targets[0] = 0;
        func_ov020_021b8a00(self->player, 0x3a);
        if (gOv020_PlayerTypes[self->player] == 1) {
            if (other->player == self->player && Ov020_EffectFitsSlot(self, other->player, other->slot) != 0) {
                data_ov020_0228204c.selectionPlayer = self->player;
                func_ov020_0222c098(other->player, other->slot, 0, 0xb);
                data_ov020_02280274.startState++;
                return 0;
            }
            func_ov020_0224e1c8(self->player, self->id, Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 2:
        if (Ov020_CountFittingSlots(self) == 0) {
            return 1;
        }
        if (gOv020_PlayerTypes[self->player] == 1) {
            return 1;
        }
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        data_ov020_02280274.startState = 4;
        return 0;
    case 3:
        return 1;
    case 1:
    case 4:
        if (func_ov020_0222c4dc() == 0) {
            data_ov020_02280274.startState--;
        } else {
            Ov020_SendSlotToGrave(self, data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            self->targets[0]++;
            data_ov020_02280274.startState = 2;
        }
        return 0;
    }
    return 1;
}
