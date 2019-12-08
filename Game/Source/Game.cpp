#include "GamePCH.h"

#include "Game.h"
#include "Base/Mesh.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Ball.h"
#include "GameObjects/Camera.h"
#include "GameObjects/Player.h"
#include "GameObjects/PlayerController.h"
#include "Tilemap/Tilemap.h"
#include "Tilemap/Pathfinder.h"
#include "Base/Spritesheet.h"

using namespace fw;

Game::Game(Framework* pFramework)
: GameCore( pFramework )
{
    m_pImGuiManager = nullptr;

    m_pShaderColor = nullptr;
    m_pShaderTexture = nullptr;
    m_pMeshTriangle = nullptr;
    m_pMeshCircle = nullptr;
    m_TextureBall = 0;

    m_pTilemap = nullptr;

    m_pPlayer = nullptr;
    m_pCamera = nullptr;
    m_pBall = nullptr;
    m_pPathfinder = nullptr;
	m_pSpriteSheet = nullptr;

    m_pController = new PlayerController();
}

Game::~Game()
{
    delete m_pController;

    delete m_pPlayer;
    delete m_pCamera;
    delete m_pBall;

    delete m_pTilemap;
    delete m_pPathfinder;
	delete m_pSpriteSheet;

    glDeleteTextures( 1, &m_TextureBall );
    glDeleteTextures(1, &m_TextureSheet);

    delete m_pMeshTriangle;
    delete m_pMeshCircle;

    delete m_pShaderColor;
    delete m_pShaderTexture;

    delete m_pImGuiManager;
}

void Game::Init()
{
    m_pImGuiManager = new fw::ImGuiManager();
    m_pImGuiManager->Init();

    // Turn on v-sync.
    wglSwapInterval( 1 );

    // Create our shaders.
    m_pShaderColor = new ShaderProgram( "Data/Shaders/basic.vert", "Data/Shaders/basic.frag" );
    m_pShaderTexture = new ShaderProgram( "Data/Shaders/sheet.vert", "Data/Shaders/sheet.frag" );

    // Create our meshes.
    m_pMeshTriangle = new Mesh();
    m_pMeshTriangle->GenerateSquare(5,9);

    m_pMeshCircle = new Mesh();
    m_pMeshCircle->GenerateCircle();

    // Load our textures.
    m_TextureBall = LoadTexture( "Data/Textures/SoccerBall.png" );
    m_TextureSheet = LoadTexture("Data/Textures/Bomberman.png");

	//Have to make the sprite sheet before I try to use it
	m_pSpriteSheet = new Spritesheet("Data/JSON/Bomberman.json");

    m_pTilemap = new Tilemap(this, "Data/JSON/Layout.json", m_TextureSheet );

    m_pPathfinder = new Pathfinder(m_pTilemap, m_pTilemap->GetMapSize());

    // Create our GameObjects.
    m_pPlayer = new Player( this, m_pMeshTriangle, m_pShaderTexture, m_TextureSheet, vec2( 30, 50 ), 0, m_pTilemap, m_pController, m_pSpriteSheet );
    m_pCamera = new Camera( this, vec2( 50, 50 ), vec2( 1/(GetWorldWidth()/2), 1/(GetWorldHeight()/2) ) );
    m_pBall = new Ball( this, m_pMeshTriangle, m_pShaderTexture, m_TextureSheet, vec2( 20, 20 ), m_pSpriteSheet );
    m_pBall->SetTilemap(m_pTilemap);
    m_pBall->SetPathfinder(m_pPathfinder);
}

void Game::OnEvent(Event* pEvent)
{
    m_pImGuiManager->OnEvent( pEvent );

    m_pController->OnEvent( pEvent );
}

void Game::Update(float deltaTime)
{
    m_pImGuiManager->StartFrame( (float)m_pFramework->GetWindowWidth(), (float)m_pFramework->GetWindowHeight(), deltaTime );

    if( m_pFramework->IsKeyDown( VK_F1 ) )
        wglSwapInterval( 0 );
    if( m_pFramework->IsKeyDown( VK_F2 ) )
        wglSwapInterval( 1 );

    m_pPlayer->Update( deltaTime );
    m_pCamera->Update( deltaTime );

    //vec2 pPos = m_pPlayer->GetPosition();
    //vec2 ePos = m_pBall->GetPosition();
    //vec2 tileSize = m_pTilemap->GetTileSize();
    //int sx = ePos.x / tileSize.x;
    //int sy = ePos.y / tileSize.y;
    //int ex = pPos.x / tileSize.x;
    //int ey = pPos.y / tileSize.y;

    //if (m_pBall->IsMovingToPos == false)
    //{
    //    if (m_pPathfinder->FindPath(sx, sy, ex, ey))
    //    {
    //        m_pBall->PathSize = m_pPathfinder->GetPath(m_pBall->m_pPathToFollow, 36, ex, ey);
    //        m_pBall->currentPathNode = 1;
    //        m_pBall->IsMovingToPos = true;
    //    }
    //}
    
    //if (m_pBall->IsMovingToPos)
    {
        m_pBall->Update(deltaTime);
    }

    CheckForCollisions();
}

void Game::Draw()
{
    // Setup the values we will clear to, then actually clear the color and depth buffers.
    glClearColor( 0.0f, 0.0f, 0.4f, 0.0f ); // dark blue
    glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    m_pTilemap->Draw( m_pCamera );

    // Draw our game objects.
    m_pPlayer->Draw( m_pCamera );
    m_pBall->Draw( m_pCamera );

    m_pImGuiManager->EndFrame();
}

void Game::CheckForCollisions()
{
    if( m_pBall->IsColliding( m_pPlayer ) )
    {
        m_pPlayer->OnCollision( m_pBall );
        m_pBall->OnCollision( m_pPlayer );
    }
}