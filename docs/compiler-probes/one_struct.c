/* func_02037754, G3d_SetBasePosition: the vector is a member of the same struct as the flags. As two objects 1.2
 * loads the flags before it stores the vector, and needs a frame. */
typedef struct { int x, y, z; } Vec3;
#ifndef OTHER
extern struct { int f0[0xec / 4]; Vec3 basePosition; int f8; unsigned int flags; } data_021ae8dc;
#define POSITION data_021ae8dc.basePosition
#else
extern struct { int f0[0xfc / 4]; unsigned int flags; } data_021ae8dc;
extern Vec3 data_021ae9c8;
#define POSITION data_021ae9c8
#endif

void func_02037754(const Vec3 *source) {
    POSITION = *source;
    data_021ae8dc.flags &= ~0xa4u;
}
