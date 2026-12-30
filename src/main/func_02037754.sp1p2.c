typedef unsigned int u32;

typedef struct {
    int x;
    int y;
    int z;
} Vec3;

typedef struct {
    char pad0[0xfc];
    u32 flags;
} State;

extern Vec3 data_021ae9c8[];
extern State gG3dGlobal;

void func_02037754(const Vec3 *src) {
    State *state;

    data_021ae9c8[0] = *src;
    state = &gG3dGlobal;
    state->flags &= ~0xa4;
}
