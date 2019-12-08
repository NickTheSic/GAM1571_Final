#ifndef __Ball_H__
#define __Ball_H__

#include "GameObject.h"

class Game;

typedef void (GameObject::*AIStateFunc)(float delta);

enum class Direction : unsigned char
{
    Up,
    Down,
    Left,
    Right,
};

enum class State : unsigned char
{
    Idle,
    Searching,
    Walking,
};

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

    float Timer;

    float m_CurrentFrame;

    State m_State;
    Direction m_Direction;

public:
    Ball(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, GLuint textureID, fw::vec2 position, class Spritesheet* sheet);
    ~Ball();

    virtual void Update(float deltaTime);
    virtual void Draw(class Camera* cam);
    
    virtual void OnCollision(GameObject* pOtherGameObject);

    void SetTilemap(Tilemap* t);
    void SetPlayer(Player* p) { m_pPlayerRef = p; }
    void SetPathfinder(Pathfinder* path) { m_pPathfinder = path; }

    bool IsMovingToPos = false;
    int m_pPathToFollow[6*6];
    int PathSize;
    int currentPathNode;

    void SwitchState(State state);

	AIStateFunc m_currentStateFunc;

    void FindingPath(float delta);
	void FollowingPath(float delta);
	void Waiting(float delta);

};

#endif //__Ball_H__
