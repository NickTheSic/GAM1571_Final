#ifndef __Game_H__
#define __Game_H__

class Ball;
class Camera;
class GameObject;
class ImGuiManager;
class Mesh;
class Player;
class PlayerController;
class Tilemap;
class Spritesheet;

class Game : public fw::GameCore
{
protected:
    fw::ImGuiManager* m_pImGuiManager;

    fw::ShaderProgram* m_pShaderColor;
    fw::ShaderProgram* m_pShaderTexture;
    Mesh* m_pMeshTriangle;
    Mesh* m_pMeshCircle;
    GLuint m_TextureBall;

    GLuint m_TextureSheet;

    Tilemap* m_pTilemap;

    Player* m_pPlayer;
    Camera* m_pCamera;
    Ball* m_pBall;
    
    class Pathfinder* m_pPathfinder;

    PlayerController* m_pController;

	Spritesheet* m_pSpriteSheet;

public:
    Game(fw::Framework* pFramework);
    virtual ~Game();

    virtual void Init() override;
    virtual void OnEvent(fw::Event* pEvent) override;
    virtual void Update(float deltaTime) override;
    virtual void Draw() override;

    void CheckForCollisions();

    // Getters.
    float GetWorldWidth() { return 100.0f; }
    float GetWorldHeight() { return 100.0f; }

	Spritesheet* GetSpritesheetData() { return m_pSpriteSheet; }
    Player* GetPlayer() { return m_pPlayer; }

};

#endif //__Game_H__
