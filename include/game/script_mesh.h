#ifndef GAME_SCRIPT_MESH_H_
#define GAME_SCRIPT_MESH_H_

/* Script_DrawModelVertices sends x, y and z as raw halfwords and scales signed u and v. */
typedef struct {
    short x, y, z;
} ScriptVertex;

typedef struct {
    short u, v;
} ScriptUV;

typedef struct {
    ScriptVertex vertices[4];
    char pad18[8];
} PaddedScriptQuad;

#endif
