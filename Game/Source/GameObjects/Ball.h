#ifndef __Ball_H__
#define __Ball_H__

#include "GameObject.h"

class Game;

typedef void (Ball::*AIStateFunc)(float delta);

class Ball : public GameObject
{
    const float BALL_SPEED_WHEN_HIT       = 120.0f; // Units per second
    const float BALL_FRICTION             = 100.0f; // Units per second

protected:
    float m_Speed;
    float m_Angle;

    class Tilemap* m_pTilemap;
    class Pathfinder* m_pPathfinder;
    class Player* m_pPlayerRef;
	class Spritesheet* m_pSpriteSheet;

public:
    Ball(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, GLuint textureID, fw::vec2 position, class Spritesheet* sheet);
    ~Ball();

    virtual void Update(float deltaTime);
    
    virtual void OnCollision(GameObject* pOtherGameObject);

    void SetTilemap(Tilemap* t);
    void SetPlayer(Player* p) { m_pPlayerRef = p; }
    void SetPathfinder(Pathfinder* path) { m_pPathfinder = path; }

    bool IsMovingToPos = false;
    int m_pPathToFollow[6*6];
    int PathSize;
    int currentPathNode;

	//AIStateFunc* m_currentState;
	/*
	void FindingPath
	void FollowingPath
	void Waiting
	*/
	

};

#endif //__Ball_H__
