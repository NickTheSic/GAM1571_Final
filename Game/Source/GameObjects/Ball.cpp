#include "GamePCH.h"

#include "Base/Mesh.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Ball.h"
#include "Game.h"
#include "Tilemap/Pathfinder.h"
#include "Tilemap/Tilemap.h"
#include "GameObjects/Player.h"
#include "Base/Spritesheet.h"

using namespace fw;

Ball::Ball(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, GLuint textureID, fw::vec2 position, Spritesheet* sheet)
: GameObject( pGame, pMesh, pShader, textureID, position )
, m_Speed( 0 )
, m_Angle( 0 )
, m_pSpriteSheet(sheet)
{
    m_pTilemap = nullptr;
    m_pPathfinder = nullptr;
    currentPathNode = 2;
}
    
Ball::~Ball()
{
    delete m_pPathfinder;
}

void Ball::Update(float deltaTime)
{

    if (currentPathNode > PathSize)
    {
        IsMovingToPos = false;
        return;
    }

    vec2 tileSize = m_pTilemap->GetTileSize();
    ivec2 mapSize = m_pTilemap->GetMapSize();
    int y = m_pPathToFollow[PathSize - currentPathNode] / mapSize.x;
    int x = m_pPathToFollow[PathSize - currentPathNode] % mapSize.x;

    float mapy = (y * tileSize.y) + (tileSize.y * 0.5);// - (3.6 * 0.6);
    float mapx = (x * tileSize.x) + (tileSize.x * 0.5);// - (3.6 * 0.6);

    vec2 newPos = GetPosition();

    float speedX = (GetPosition().x - mapx);
    float speedY = (GetPosition().y - mapy);

    float speed = 10;

    if (GetPosition().x < mapx + 3 
        && GetPosition().x > mapx - 3
        && GetPosition().y < mapy + 3 
        && GetPosition().y > mapy -3)
    {
        currentPathNode++;
    }

    else
    {
        if (GetPosition().x > mapx + 2 || GetPosition().x < mapx - 2)
        {
            if (speedX > 1)
                newPos.x -= speed * deltaTime;
            if (speedX < 1)
                newPos.x += speed * deltaTime;
        }

        if (GetPosition().y > mapy + 2 || GetPosition().y < mapy - 2)
        {
            if (speedY > 1)
                newPos.y -= speed * deltaTime;
            if (speedY < 1)
                newPos.y += speed * deltaTime;
        }
    }

    SetPosition(newPos);

    ImGui::Begin("Ball Stuff");
    ImGui::Text("Position (%f, %f)", m_Position.x, m_Position.y);
    ImGui::DragFloat("X", &m_Position.x);
    ImGui::DragFloat("Y", &m_Position.y);
    ImGui::End();

}

void Ball::OnCollision(GameObject* pOtherGameObject)
{
    vec2 dir = m_Position - pOtherGameObject->GetPosition();
    dir.Normalize();

    m_Angle = atan2f( dir.y, dir.x ) / PI * 180.0f;
    m_Speed = BALL_SPEED_WHEN_HIT;
}

void Ball::SetTilemap(Tilemap* t)
{
    m_pTilemap = t;
}
