typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int substep;
} Ov020AiState;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9b4[0x38];
    int unk9ec;
    int unk9f0;
} Unk_0228204c;

extern Ov020AiState data_ov020_0227f858;
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_022331a0(int player);
extern int func_ov020_02248f9c(int player, int slot);
extern int func_ov020_02251628(int player);
extern void func_ov020_02220e5c(int event, u32 details);
extern int func_ov020_0222d8b4(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_02255418(void) {
    int player = data_ov020_0228204c.turnPlayer;

    switch (data_ov020_0227f858.substep) {
    case 0:
        if (!Ov020_CanStillEnterBattlePhase(player)) {
            return 1;
        }
        if (func_ov020_022331a0(player)) {
            if (!func_ov020_02248f9c(player, 0)) {
                return 1;
            }
            if (func_ov020_02251628(player)) {
                return 0;
            }
        }
        data_ov020_0228204c.unk9ec = 0;
        data_ov020_0228204c.unk9f0 = 0;
        data_ov020_0227f858.substep++;
        break;
    case 1:
        func_ov020_02220e5c(3, 0);
        data_ov020_0227f858.substep++;
        break;
    case 2:
        if (func_ov020_0222d8b4(player)) {
            data_ov020_0227f858.substep++;
        }
        break;
    case 3:
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0xf, 0, 0, 0);
        return 1;
    }
    return 0;
}
