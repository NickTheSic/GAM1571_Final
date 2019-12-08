#include "GamePCH.h"

#include "Game.h"
#include "Base/Mesh.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Ball.h"
#include "GameObjects/Player.h"
#include "GameObjects/PlayerController.h"
#include "Tilemap/Tilemap.h"
#include "Base/Spritesheet.h"
#include "Camera.h"

using namespace fw;

Player::Player(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, GLuint textureID, fw::vec2 position, int playerNum, Tilemap* pTilemap, PlayerController* pController, Spritesheet* sheet)
: GameObject( pGame, pMesh, pShader, textureID, position )
, m_PlayerNumber( playerNum )
, m_pTilemap( pTilemap )
, m_pController( pController )
, m_pSpriteSheet( sheet)
{
	m_CurrentFrame = 0;
	playerState = PlayerDirection::Down;
}
    
Player::~Player()
{
}

void Player::Draw(Camera* cam)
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

void Player::Update(float deltaTime)
{
    //GameObject::Update( deltaTime, pFramework );

    float speed = 30;
    vec2 dir( 0, 0 );

	if (m_pController->m_Up)
	{
		dir.y = 1;
		playerState = PlayerDirection::Up;
	}

    if( m_pController->m_Down )
	{ 
		dir.y = -1;
		playerState = PlayerDirection::Down;
	}
    if( m_pController->m_Left )
    { 
		dir.x = -1;
		playerState = PlayerDirection::Left;
	}
	if (m_pController->m_Right)
	{
		dir.x = 1;
		playerState = PlayerDirection::Right;
	}

	float animSpeed = deltaTime * 5;

	if (playerState == PlayerDirection::Up)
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

	if (playerState == PlayerDirection::Right)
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

	if (playerState == PlayerDirection::Left)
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

	if (playerState == PlayerDirection::Down)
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

    // X check.
    vec2 newPosition = m_Position + vec2(dir.x, 0) * speed * deltaTime;
    if( FitsOnTilemap( newPosition ) )
        m_Position = newPosition;

    // Y check.
    newPosition = m_Position + vec2(0, dir.y) * speed * deltaTime;
    if( FitsOnTilemap( newPosition ) )
        m_Position = newPosition;

    ImGui::Begin( "Player Stuff" );
    ImGui::Text( "Hello" );
    ImGui::Text( "Position (%f, %f)", m_Position.x, m_Position.y );
    ImGui::DragFloat( "X", &m_Position.x );
    ImGui::DragFloat( "Y", &m_Position.y );
    ImGui::End();

    // Get the world width and height
    float worldWidth = m_pGame->GetWorldWidth();
    float worldHeight = m_pGame->GetWorldHeight();

    Clamp( m_Position.x, 0.0f, worldWidth );
    Clamp( m_Position.y, 0.0f, worldHeight );
}

bool Player::FitsOnTilemap(vec2 newPos)
{
    if( m_pTilemap->IsTileWalkable( vec2( newPos.x-2.0f, newPos.y-4.0f ) ) == false ) return false;
    if( m_pTilemap->IsTileWalkable( vec2( newPos.x-2.0f, newPos.y+4.0f ) ) == false ) return false;
    if( m_pTilemap->IsTileWalkable( vec2( newPos.x+2.0f, newPos.y+4.0f ) ) == false ) return false;
    if( m_pTilemap->IsTileWalkable( vec2( newPos.x+2.0f, newPos.y-4.0f ) ) == false ) return false;
    return true;
}
