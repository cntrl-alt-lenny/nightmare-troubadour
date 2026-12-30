/* main 0x0203777c, the vector is a member of the same struct as the flags. As two objects 1.2
 * loads the flags before it stores the vector, and needs a frame. */
typedef struct { int x, y, z; } Vec3;
#ifndef OTHER
extern struct { int f0[0xe0 / 4]; Vec3 basePosition; int fec[4]; unsigned int flags; } data_021ae8dc;
#define POSITION data_021ae8dc.basePosition
#else
extern struct { int f0[0xfc / 4]; unsigned int flags; } data_021ae8dc;
extern Vec3 data_021ae9bc;
#define POSITION data_021ae9bc
#endif

void func_0203777c(const Vec3 *source) {
    POSITION = *source;
    data_021ae8dc.flags &= ~0xa4u;
}
