typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
} Ov020Effect;

typedef struct {
    int player;
    u8 pad4[0x18];
    int slot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern int Ov020_CanActivateOnOpposingAttack(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountAttackTargets(int a, int b);
extern int func_ov020_021c0b0c(int player, int slot);

int Ov020_CanActivateEarthboundSpiritsInvitation(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateOnOpposingAttack(effect, context) != 0) {
        int targets = Ov020_CountAttackTargets(gOv020_Battle.player, gOv020_Battle.slot);
        if (targets >= 2) {
            return 1;
        }
        if (targets != 0 && func_ov020_021c0b0c(gOv020_Battle.player, gOv020_Battle.slot) == 1) {
            return 1;
        }
    }
    return 0;
}
