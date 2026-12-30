typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    char pad0[0x9b8];
    int phase;
} Ov020Turn;

extern Ov020Turn data_ov020_0228204c;
extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);

int Ov020_CanActivateMakiu(Ov020Effect *effect) {
    if (data_ov020_0228204c.phase != 2) {
        return 0;
    }
    return Ov020_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
}
