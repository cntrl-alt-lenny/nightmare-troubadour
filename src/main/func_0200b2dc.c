typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int frameCount;
} NodeAnimation;

typedef struct {
    int on : 1;
    int forward : 1;
    int backward : 1;
    int stepForward : 1;
    int stepBackward : 1;
    int loop : 1;
    int frame : 16;
    int done : 1;
} NodeState;

typedef struct {
    u32 count;
    char pad4[8];
    u16 *durations;
} MatrixCurve;

typedef struct {
    int unk0;
    char pad4[4];
    MatrixCurve **curves;
} MatrixTrack;

typedef struct {
    u32 count;
    MatrixTrack **tracks;
} MatrixTracks;

typedef struct {
    short tick;
    short index;
} StateValue;

typedef struct {
    NodeState flags;
    StateValue values[5];
} MatrixState;

typedef struct {
    u16 count;
    u16 duration;
} ColourCurve;

typedef struct {
    int unk0;
    char pad4[8];
    ColourCurve **curves;
} ColourTrack;

typedef struct {
    u32 count;
    ColourTrack **tracks;
} ColourTracks;

typedef struct {
    int index : 10;
    int frame : 10;
} ColourValue;

typedef struct {
    int on : 1;
    int forward : 1;
    int backward : 1;
    int stepForward : 1;
    int stepBackward : 1;
    int loop : 1;
    int done : 1;
} StateFlags;

typedef struct {
    StateFlags flags;
    ColourValue values[13];
} ColourState;

typedef struct {
    u16 count;
    u16 duration;
    char pad4[8];
    u16 *starts;
} TextureCurve;

typedef struct {
    char pad0[4];
    TextureCurve curve;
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
    StateFlags flags;
    FramePosition pos;
} FrameState;

typedef struct Object3d {
    char pad0[0x68];
    u32 used : 1;
    u32 uploading : 1;
    u32 ready : 1;
    u32 unk68_3 : 1;
    u32 unk68_4 : 28;
    char pad6c[0x18];
    NodeAnimation *nodeAnimation;
    NodeState nodeState;
    MatrixTracks *matrixTracks;
    MatrixState matrixStates[32];
    ColourTracks *colourTracks;
    ColourState colourStates[32];
    TextureTracks *textureTracks;
    int unka98;
    FrameState textureStates[32];
    char padb9c[0x1c8];
    struct Object3d *parent;
} Object3d;

extern Object3d data_02117d28[0x80];

extern void func_0200bd58(Object3d *object);
extern int func_0200a4f0(Object3d *o, u32 mode, int val, int flag);
extern int func_0200a750(Object3d *object, u32 mode, u32 val, int flag);
extern int func_0200a2a8(Object3d *o, u32 mode, int val, int flag);

void func_0200b2dc(void) {
    int i;

    for (i = 0; i < 0x80; i++) {
        Object3d *object = &data_02117d28[i];
        int k;
        u32 j;
        NodeState *state;
        int count;
        int frame;

        if (object->unk68_3) {
            func_0200bd58(object);
        }
        if ((object->parent && object->parent->uploading) || object->uploading) {
            continue;
        }
        func_0200a4f0(object, 7, 0, -1);
        func_0200a750(object, 7, 0, -1);
        func_0200a2a8(object, 7, 0, -1);

        if (object->nodeAnimation) {
            state = &object->nodeState;
            if (state->on) {
                count = object->nodeAnimation->frameCount;
                frame = state->frame;
                if (state->forward || state->stepForward) {
                    state->frame = frame + 1;
                    if (state->frame >= count) {
                        if (state->loop) {
                            state->frame = 0;
                        } else {
                            state->frame = frame;
                        }
                    }
                } else if (state->backward || state->stepBackward) {
                    state->frame = frame - 1;
                    if (state->frame < 0) {
                        if (state->loop) {
                            state->frame = count - 1;
                        } else {
                            state->frame = frame;
                        }
                    }
                }
                if (state->stepForward || state->stepBackward) {
                    state->forward = 0;
                    state->backward = 0;
                    state->stepForward = 0;
                    state->stepBackward = 0;
                }
            }
        }

        if (object->colourTracks) {
            for (j = 0; j < object->colourTracks->count; j++) {
                ColourTrack *track = object->colourTracks->tracks[j];
                ColourState *state = &object->colourStates[j];

                if (track && track->unk0 && !state->flags.done) {
                    for (k = 0; k < 13; k++) {
                        ColourCurve *curve = track->curves[k];
                        ColourValue *value = &state->values[k];

                        frame = value->frame;

                        if (state->flags.forward || state->flags.stepForward) {
                            value->frame = frame + 1;
                        }
                        if (state->flags.backward || state->flags.stepBackward) {
                            value->frame--;
                        }
                        if (value->frame < 0) {
                            if (state->flags.loop) {
                                value->frame = curve->count * curve->duration - 1;
                            } else {
                                value->frame = frame;
                            }
                        }
                        if (value->frame >= curve->count * curve->duration) {
                            if (state->flags.loop) {
                                value->frame = 0;
                            } else {
                                value->frame = frame;
                            }
                        }
                    }
                    state->flags.done = 1;
                    if (state->flags.stepForward) {
                        state->flags.stepForward = 0;
                        state->flags.forward = 0;
                        state->flags.stepBackward = 0;
                        state->flags.backward = 0;
                    }
                    if (state->flags.stepBackward) {
                        state->flags.stepForward = 0;
                        state->flags.forward = 0;
                        state->flags.stepBackward = 0;
                        state->flags.backward = 0;
                    }
                }
            }
        }

        if (object->matrixTracks) {
            MatrixTrack **tracks = object->matrixTracks->tracks;

            if (tracks == 0) {
                continue;
            }
            for (j = 0; j < object->matrixTracks->count; j++) {
                MatrixState *state = &object->matrixStates[j];

                if (tracks[j] && tracks[j]->unk0 && !state->flags.done && state->flags.on) {
                    for (k = 0; k < 5; k++) {
                        if (state->flags.forward || state->flags.stepForward) {
                            short tick = state->values[k].tick;
                            short index = state->values[k].index;

                            state->values[k].tick++;
                            if (state->values[k].tick >=
                                tracks[j]->curves[k]->durations[state->values[k].index]) {
                                state->values[k].tick = 0;
                                state->values[k].index++;
                                if (state->values[k].index >= tracks[j]->curves[k]->count) {
                                    if (state->flags.loop) {
                                        state->values[k].index = 0;
                                    } else {
                                        state->values[k].tick = tick;
                                        state->values[k].index = index;
                                    }
                                }
                            }
                        } else if (state->flags.backward || state->flags.stepBackward) {
                            int wrapped = 0;
                            short tick = state->values[k].tick;
                            short index = state->values[k].index;

                            state->values[k].tick--;
                            if (state->values[k].tick < 0) {
                                state->values[k].index--;
                                if (state->values[k].index < 0) {
                                    state->values[k].index = tracks[j]->curves[k]->count - 1;
                                    wrapped = 1;
                                }
                                state->values[k].tick =
                                    tracks[j]->curves[k]->durations[state->values[k].index] - 1;
                                if (!state->flags.loop && wrapped) {
                                    state->values[k].tick = tick;
                                    state->values[k].index = index;
                                }
                            }
                        }
                    }
                    state->flags.done = 1;
                    if (state->flags.stepForward || state->flags.stepBackward) {
                        state->flags.stepForward = 0;
                        state->flags.stepBackward = 0;
                        state->flags.forward = 0;
                        state->flags.backward = 0;
                    }
                }
            }
        }

        if (object->textureTracks) {
            for (j = 0; j < object->textureTracks->count; j++) {
                TextureTrack *track = object->textureTracks->tracks[j];
                FrameState *state = &object->textureStates[j];

                if (state->flags.on && !state->flags.done) {
                    if (track) {
                        TextureCurve *curve = &track->curve;
                        FramePosition *pos = &state->pos;

                        if (state->flags.forward || state->flags.stepForward) {
                            int index;
                            int end;

                            pos->tick++;
                            index = pos->index;
                            end = index < curve->count - 1 ? curve->starts[index + 1]
                                                           : curve->duration;
                            if (pos->tick >= end) {
                                pos->index = index + 1;
                                pos->previous = 0;
                                if (pos->index >= curve->count) {
                                    pos->index = curve->count - 1;
                                    if (state->flags.loop) {
                                        pos->tick = 0;
                                        pos->index = 0;
                                    } else {
                                        pos->tick--;
                                    }
                                }
                            }
                        } else if (state->flags.backward || state->flags.stepBackward) {
                            int index;
                            int start;

                            pos->previous--;
                            pos->tick--;
                            index = pos->index;
                            start = index > 0 ? curve->starts[index] : 0;
                            if (pos->tick < start) {
                                pos->index = index - 1;
                                if (pos->index < 0) {
                                    pos->index = 0;
                                    if (state->flags.loop) {
                                        pos->tick = curve->duration;
                                        pos->index = curve->count - 1;
                                    } else {
                                        pos->tick++;
                                    }
                                }
                                pos->previous = 0;
                            }
                        }
                    }
                    state->flags.done = 1;
                    if (state->flags.stepForward || state->flags.stepBackward) {
                        state->flags.stepForward = 0;
                        state->flags.stepBackward = 0;
                        state->flags.forward = 0;
                        state->flags.backward = 0;
                    }
                }
            }
        }
    }
}
