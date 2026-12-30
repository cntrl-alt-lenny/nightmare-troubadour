typedef unsigned short u16;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef union {
    u16 raw;
    Ov020BoardLocation location;
} Ov020Mark;

typedef struct {
    char pad0[0x596];
    Ov020Mark marks[5];
    int markCount;
    int markFade;
} Ov020BoardMarkers;

extern void func_ov020_02267cf0(Ov020BoardMarkers *self, int player, int area, int index, int fusion);

void func_ov020_02267c14(Ov020BoardMarkers *self, int player, int area, int index, int fusion) {
    int i;
    u16 swap;

    func_ov020_02267cf0(self, player, area, index, fusion);
    for (i = 0; i < self->markCount; i++) {
        if (self->marks[i].location.player == player && self->marks[i].location.area == area &&
                self->marks[i].location.index == index) {
            self->markCount--;
            self->markFade = 32;
            swap = self->marks[i].raw;
            self->marks[i].raw = self->marks[self->markCount].raw;
            self->marks[self->markCount].raw = swap;
            return;
        }
    }
}
