typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
} UnkCommandQueue;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_Player gOv020_Duel_GraveCount[];
extern Unk_Player gOv020_RemovedCounts[];
extern int Ov020_FindInGrave(int player, int idx);
extern void Ov020_MoveGraveCopyToEnd(int player, u16 idx);
extern int Ov020_GetCopyCardId(int copy);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_FindInRemoved(int player, int idx);
extern void Ov020_MoveRemovedCopyToEnd(int player, u16 idx);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int Ov020_FindInHand(int player, int copy);

void Ov020_CommandShowTarget(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.unk2;
    int copy = gOv020_CommandQueue.unk4;
    int flag = gOv020_CommandQueue.unk6 & 1;
    int handIndex;

    switch (gOv020_CommandQueue.unk810) {
    case 0:
        if (area == 0xe) {
            if (Ov020_FindInGrave(player, copy) != gOv020_Duel_GraveCount[player & 1].unk0 - 1) {
                Ov020_MoveGraveCopyToEnd(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, Ov020_GetCopyCardId(copy));
            }
        }
        if (area == 0xf) {
            if (Ov020_FindInRemoved(player, copy) != gOv020_RemovedCounts[player & 1].unk0 - 1) {
                Ov020_MoveRemovedCopyToEnd(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, Ov020_GetCopyCardId(copy));
            }
        }
        gOv020_CommandQueue.unk810++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        if (area != 0xb) {
            handIndex = 0;
        } else {
            handIndex = Ov020_FindInHand(player, copy);
        }
        Ov020_StartScreenCommand(0x17, (u16)((u8)player | ((u8)flag << 8)), area, handIndex);
        gOv020_CommandQueue.unk810++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x17) == 0) {
            gOv020_CommandQueue.unk80c = 0;
        }
        return;
    }
}
