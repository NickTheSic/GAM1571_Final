#ifndef __Player_H__
#define __Player_H__

#include "GameObject.h"

class Mesh;
class PlayerController;
class Tilemap;

class Player : public GameObject
{
protected:
    Tilemap* m_pTilemap;
    PlayerController* m_pController;
    int m_PlayerNumber;

public:
    Player(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, GLuint textureID, fw::vec2 position, int playerNum, Tilemap* pTilemap, PlayerController* pController);
    ~Player();

    virtual void Update(float deltaTime);
    bool FitsOnTilemap(vec2 newPos);
};

#endif //__Player_H__
