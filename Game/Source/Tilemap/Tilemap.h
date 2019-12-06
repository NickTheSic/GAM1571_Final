#pragma once
#include "Game.h"

class Mesh;
class Camera;

enum class TileType
{
    Grass,
    Wall,
    NumTypes,
};

struct TileProperties
{
    Mesh* m_pMesh;
    fw::ShaderProgram* m_pShader;
    GLuint m_TextureID;
    vec2 Offset;
    vec2 Size;
    bool m_IsWalkable;
};

class Tilemap
{
protected:
    ivec2 m_MapSize;
    vec2 m_TileSize;

    Mesh* m_pMesh;
    fw::ShaderProgram* m_pShader;

    TileType* m_Layout;
    TileProperties* m_Props;

public:
    Tilemap(Game* game, char* filename, GLuint TextureID);
    virtual ~Tilemap();

    void Draw(Camera* pCamera);
    bool IsTileWalkable(vec2 worldPos);
    bool IsTileWalkablePathfinder(vec2 worldPos);

    ivec2 GetMapSize() { return m_MapSize; }
    vec2 GetTileSize() { return m_TileSize; }
};