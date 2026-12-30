typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u16 unk4;
    char pad6[0xa];
    u16 *unk10;
} TextureTrack;

typedef struct {
    u32 count;
    TextureTrack **tracks;
} TextureTracks;

typedef struct {
    int index : 10;
    int previous : 10;
    int tick : 10;
} FramePosition;

typedef struct {
    int on : 1;
    int forward : 1;
    int backward : 1;
    int stepForward : 1;
    int stepBackward : 1;
    int loop : 1;
    int done : 1;
    FramePosition pos;
} FrameState;

typedef struct {
    char pad0[0xa94];
    TextureTracks *textureTracks;
    char pada98[4];
    FrameState textureStates[1];
} Object3d;

int func_0200a2a8(Object3d *o, u32 mode, int val, int flag) {
    if (o != 0 && o->textureTracks != 0) {
        u32 i;
        int j;
        u32 count = o->textureTracks->count;
        TextureTrack *g;
        FrameState *e;

        for (i = 0; i < count; i++) {
            g = o->textureTracks->tracks[i];
            e = &o->textureStates[i];
            e->on = 1;
            if (flag >= 0) {
                e->loop = flag;
            }
            switch (mode) {
            case 0:
                val = 0;
            case 6:
                e->pos.index = 0;
                for (j = 0; j < g->unk4; j++) {
                    FramePosition *pos = &e->pos;

                    if (g->unk10[j] > val) {
                        break;
                    }
                    pos->index++;
                }
                e->pos.previous = 0;
                e->pos.tick = val;
            case 5:
                e->forward = 0;
                e->backward = 0;
                e->stepForward = 0;
                e->stepBackward = 0;
                break;
            case 7:
                e->done = 0;
                break;
            case 1:
                e->forward = 1;
                e->backward = 0;
                e->stepBackward = 0;
                break;
            case 2:
                e->backward = 1;
                e->forward = 0;
                e->stepForward = 0;
                break;
            case 3:
                e->stepForward = 1;
                e->backward = 0;
                break;
            case 4:
                e->stepBackward = 1;
                e->forward = 0;
                break;
            }
        }
        return 1;
    }
    return 0;
}
