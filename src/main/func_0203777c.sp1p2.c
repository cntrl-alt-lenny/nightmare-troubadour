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

extern Vec3 gG3dGlobal_BasePosition[];
extern State gG3dGlobal;

void func_0203777c(const Vec3 *src) {
    State *state;

    gG3dGlobal_BasePosition[0] = *src;
    state = &gG3dGlobal;
    state->flags &= ~0xa4;
}
