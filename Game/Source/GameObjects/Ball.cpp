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
    Timer = 2.0f;
    SwitchState(State::Idle);
    m_Direction = Direction::Down;
    m_CurrentFrame = 0;
}
    
Ball::~Ball()
{
    //delete m_pPathfinder;
}

void Ball::Update(float deltaTime)
{

    (this->*m_currentStateFunc)(deltaTime);
   
}

void Ball::Draw(Camera* cam)
{
    GLuint program = m_pShader->GetProgram();

    int index = (int)m_CurrentFrame;

    glUseProgram(program);

    GLint uUV = glGetUniformLocation(program, "u_UVTranslation");
    if (uUV != -1)
    {
        glUniform2f(uUV, m_pSpriteSheet->GetScaledUVTranslation(index).x, m_pSpriteSheet->GetScaledUVTranslation(index).y);
    }

    GLint uUVTrans = glGetUniformLocation(program, "u_UVScale");
    if (uUVTrans != -1)
    {
        glUniform2f(uUVTrans, m_pSpriteSheet->GetScaledUVScale(index).x, m_pSpriteSheet->GetScaledUVScale(index).y);
    }

    GameObject::Draw(cam);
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

void Ball::SwitchState(State state)
{
    switch (state)
    {
    case(State::Searching):
            m_State = State::Searching;
            m_currentStateFunc = (AIStateFunc)&Ball::FindingPath;
            break;
    case(State::Idle):
        m_State = State::Idle;
        m_currentStateFunc = (AIStateFunc)& Ball::Waiting;
        break;
    case(State::Walking):
        m_State = State::Walking;
        m_currentStateFunc = (AIStateFunc)& Ball::FollowingPath;
        break;
    }
}

void Ball::FindingPath(float deltaTime)
{
    ImGui::Begin("Ball Finding Path");
    ImGui::Text("Position (%f, %f)", m_Position.x, m_Position.y);
    ImGui::End();

    vec2 pPos = m_pGame->GetPlayer()->GetPosition();
    vec2 ePos = this->GetPosition();
    vec2 tileSize = m_pTilemap->GetTileSize();
    int sx = ePos.x / tileSize.x;
    int sy = ePos.y / tileSize.y;
    int ex = pPos.x / tileSize.x;
    int ey = pPos.y / tileSize.y;

    if (m_pPathfinder->FindPath(sx, sy, ex, ey))
    {
        PathSize = m_pPathfinder->GetPath(m_pPathToFollow, 36, ex, ey);
        currentPathNode = 1;
        SwitchState(State::Walking);
    }
}

void Ball::FollowingPath(float deltaTime)
{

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

    vec2 dir(0, 0);

    if (GetPosition().x < mapx + 3
        && GetPosition().x > mapx - 3
        && GetPosition().y < mapy + 3
        && GetPosition().y > mapy - 3)
    {
        currentPathNode++;
    }

    else
    {
        if (GetPosition().x > mapx + 2 || GetPosition().x < mapx - 2)
        {
            if (speedX > 1)
            {
                newPos.x -= speed * deltaTime;
                m_Direction = Direction::Left;
            }
            if (speedX < 1)
            {
                newPos.x += speed * deltaTime;
                m_Direction = Direction::Right;
            }
            dir.x = 1;
        }

        if (GetPosition().y > mapy + 2 || GetPosition().y < mapy - 2)
        {
            if (speedY > 1)
            {
                newPos.y -= speed * deltaTime;
                m_Direction = Direction::Down;
            }
            if (speedY < 1)
            {
                newPos.y += speed * deltaTime;
                m_Direction = Direction::Up;
            }
            dir.y = 1;
        }
    }

    float animSpeed = deltaTime * 5;


    if (m_Direction == Direction::Up)
    {
        if (dir.x == 0 && dir.y == 0)
        {
            m_CurrentFrame = 9;
        }
        else
        {
            m_CurrentFrame += animSpeed;
            if (m_CurrentFrame < 9 || m_CurrentFrame > 11.9) m_CurrentFrame = 9;
        }
    }

    if (m_Direction == Direction::Right)
    {
        if (dir.x == 0 && dir.y == 0)
        {
            m_CurrentFrame = 6;
        }
        else
        {
            m_CurrentFrame += animSpeed;
            if (m_CurrentFrame < 6 || m_CurrentFrame > 8.9) m_CurrentFrame = 6;
        }
    }

    if (m_Direction == Direction::Left)
    {
        if (dir.x == 0 && dir.y == 0)
        {
            m_CurrentFrame = 3;
        }
        else
        {
            m_CurrentFrame += animSpeed;
            if (m_CurrentFrame < 3 || m_CurrentFrame > 5.9) m_CurrentFrame = 3;
        }
    }

    if (m_Direction == Direction::Down)
    {
        if (dir.x == 0 && dir.y == 0)
        {
            m_CurrentFrame = 0;
        }
        else
        {
            m_CurrentFrame += animSpeed;
            if (m_CurrentFrame < 0 || m_CurrentFrame > 2.9) m_CurrentFrame = 0;
        }
    }



    SetPosition(newPos);

    if (currentPathNode > PathSize)
    {
        SwitchState(State::Idle);
    }

    ImGui::Begin("Ball Following Path");
    ImGui::Text("Position (%f, %f)", m_Position.x, m_Position.y);
    ImGui::End();
}

void Ball::Waiting(float delta)
{
    Timer -= delta;

    if (Timer < 0)
    {
        Timer = 2;
        SwitchState(State::Searching);
    }

    ImGui::Begin("Ball Waiting");
    ImGui::Text("Timer (%f)", Timer);
    ImGui::End();

}
