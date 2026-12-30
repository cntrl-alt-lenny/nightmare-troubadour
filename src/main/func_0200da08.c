typedef struct {
    unsigned short step;
    unsigned short period;
    unsigned short start;
} TrackChannel;

typedef struct {
    unsigned short unk0;
    TrackChannel scale[3];
    TrackChannel rotation[3];
    TrackChannel translation[3];
} NodeTrack;

typedef struct {
    int unk0;
    int *scales;
    int *rotations;
    int *translations;
    int unk10;
    NodeTrack *tracks;
} NodeAnimation;

typedef struct {
    char pad0[0x84];
    NodeAnimation *nodeAnimation;
} Object3d;

typedef struct {
    char pad0[0x4c];
    int scaleX;
    int scaleY;
    int scaleZ;
    short rotationX;
    short rotationY;
    short rotationZ;
    int x;
    int y;
    int z;
} ModelNode;

void func_0200da08(Object3d *object, int index, int frame, ModelNode *out) {
    NodeTrack *track;
    NodeAnimation *data = object->nodeAnimation;

    track = &data->tracks[index];
    out->scaleX = data->scales[track->scale[0].start + frame * track->scale[0].step % track->scale[0].period];
    out->scaleY = data->scales[track->scale[1].start + frame * track->scale[1].step % track->scale[1].period];
    out->scaleZ = data->scales[track->scale[2].start + frame * track->scale[2].step % track->scale[2].period];
    out->rotationX = data->rotations[track->rotation[0].start + frame * track->rotation[0].step % track->rotation[0].period];
    out->rotationY = data->rotations[track->rotation[1].start + frame * track->rotation[1].step % track->rotation[1].period];
    out->rotationZ = data->rotations[track->rotation[2].start + frame * track->rotation[2].step % track->rotation[2].period];
    out->x = data->translations[track->translation[0].start + frame * track->translation[0].step % track->translation[0].period];
    out->y = data->translations[track->translation[1].start + frame * track->translation[1].step % track->translation[1].period];
    out->z = data->translations[track->translation[2].start + frame * track->translation[2].step % track->translation[2].period];
}
