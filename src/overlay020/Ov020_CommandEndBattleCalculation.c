typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer unk0[2];
    u32 unkF98;
} UnkDuel;

typedef struct {
    u8 pad0[0x80c];
    int unk80c;
} UnkCommandQueue;

extern UnkDuel gOv020_Duel;
extern UnkCommandQueue gOv020_CommandQueue;

extern void func_ov020_021bd300(void);

void Ov020_CommandEndBattleCalculation(void) {
    gOv020_Duel.unkF98 &= ~1;
    func_ov020_021bd300();
    gOv020_CommandQueue.unk80c = 0;
}
