#include "GamePCH.h"
#include "Tilemap.h"
#include "Base/Mesh.h"
#include "GameObjects/Camera.h"
#include "Base/Spritesheet.h"

Tilemap::Tilemap(Game* game, char* filename, GLuint TextureID)
{

    // Load JSON layout file.
    long fileLen;    
    char* fileContents = fw::LoadCompleteFile( filename, &fileLen );
    cJSON* jRoot = cJSON_Parse( fileContents );

    m_MapSize.x = cJSON_GetObjectItem( jRoot, "mapW" )->valueint;
    m_MapSize.y = cJSON_GetObjectItem( jRoot, "mapH" )->valueint;
    m_TileSize.x = (float)cJSON_GetObjectItem( jRoot, "tileW" )->valuedouble;
    m_TileSize.y = (float)cJSON_GetObjectItem( jRoot, "tileH" )->valuedouble;

    m_pMesh = new Mesh();
    m_pMesh->GenerateSquare(m_TileSize.x, m_TileSize.y);

    m_pShader = new fw::ShaderProgram("Data/Shaders/sheet.vert", "Data/Shaders/sheet.frag");

    // Create properties.

	float floorXUV = game->GetSpritesheetData()->GetScaledUVScale(13).x;
	float floorYUV = game->GetSpritesheetData()->GetScaledUVScale(13).y;
	float floorXPos =  game->GetSpritesheetData()->GetScaledUVTranslation(13).x;
	float floorYPos =  game->GetSpritesheetData()->GetScaledUVTranslation(13).y;

    m_Props = new TileProperties[(int)TileType::NumTypes];
    m_Props[(int)TileType::Grass].m_pMesh = m_pMesh;
    m_Props[(int)TileType::Grass].m_pShader = m_pShader;
    m_Props[(int)TileType::Grass].m_TextureID = TextureID;
    m_Props[(int)TileType::Grass].Offset.x = floorXPos;
    m_Props[(int)TileType::Grass].Offset.y = floorYPos;
    m_Props[(int)TileType::Grass].Size.x = floorXUV;
    m_Props[(int)TileType::Grass].Size.y = floorYUV;
    m_Props[(int)TileType::Grass].m_IsWalkable = true;

    float wallXUV = game->GetSpritesheetData()->GetScaledUVScale(20).x;
	float wallYUV = game->GetSpritesheetData()->GetScaledUVScale(20).y;
	float wallXPos = game->GetSpritesheetData()->GetScaledUVTranslation(20).x;
	float wallYPos = game->GetSpritesheetData()->GetScaledUVTranslation(20).y;

    m_Props[(int)TileType::Wall].m_pMesh = m_pMesh;
    m_Props[(int)TileType::Wall].m_pShader = m_pShader;
    m_Props[(int)TileType::Wall].m_TextureID = TextureID;
    m_Props[(int)TileType::Wall].m_IsWalkable = false;
    m_Props[(int)TileType::Wall].m_TextureID = TextureID;
    m_Props[(int)TileType::Wall].Offset.x = wallXPos;
    m_Props[(int)TileType::Wall].Offset.y = wallYPos;
    m_Props[(int)TileType::Wall].Size.x = wallXUV;
    m_Props[(int)TileType::Wall].Size.y = wallYUV;

    m_Layout = new TileType[m_MapSize.x * m_MapSize.y];

    cJSON* jLayout = cJSON_GetObjectItem( jRoot, "layout" );
    int sizeY = cJSON_GetArraySize( jLayout );
    assert( sizeY == m_MapSize.y );

    for( int y=0; y<sizeY; y++ )
    {
        cJSON* jRow = cJSON_GetArrayItem( jLayout, y );
        int sizeX = cJSON_GetArraySize( jRow );
        assert( sizeX == m_MapSize.x );

        for( int x=0; x<sizeX; x++ )
        {
            TileType type = (TileType)cJSON_GetArrayItem( jRow, x )->valueint;

            int index = (m_MapSize.y-1 - y) * m_MapSize.x + x;
            m_Layout[index] = type;
        }
    }


    delete[] fileContents;
}

Tilemap::~Tilemap()
{
    for( int i=0; i<(int)TileType::NumTypes; i++ )
    {
        glDeleteTextures( 1, &m_Props[i].m_TextureID );
    }

    delete m_pMesh;
    delete m_pShader;

    delete[] m_Props;
    delete[] m_Layout;
}

void Tilemap::Draw(Camera* pCamera)
{
    GLuint program = m_pShader->GetProgram();
    for( int y=0; y<m_MapSize.y; y++ )
    {
        for( int x=0; x<m_MapSize.x; x++ )
        {
            int tileIndex = y * m_MapSize.x + x;
            TileType type = m_Layout[tileIndex];
            TileProperties* pProp = &m_Props[(int)type];

            vec2 pos( x * m_TileSize.x, y * m_TileSize.y );
            pos += m_TileSize / 2;

            glUseProgram(program);

            GLint uUV = glGetUniformLocation(program, "u_UVScale");
            if (uUV != -1)
            {
                glUniform2f(uUV, pProp->Size.x, pProp->Size.y);
            }

            GLint uUVTrans = glGetUniformLocation(program, "u_UVTranslation");
            if (uUVTrans != -1)
            {
                glUniform2f(uUVTrans, pProp->Offset.x, pProp->Offset.y);
            }

            pProp->m_pMesh->Draw( pCamera, pProp->m_pShader, pos, pProp->m_TextureID );
        }
    }
}

bool Tilemap::IsTileWalkable(vec2 worldPos)
{
    int tx = (int)(worldPos.x / m_TileSize.x);
    int ty = (int)(worldPos.y / m_TileSize.y);

    if( tx < 0 || tx >= m_MapSize.x ) return false;
    if( ty < 0 || ty >= m_MapSize.y ) return false;

    int tileIndex = ty * m_MapSize.x + tx;
    TileType type = m_Layout[tileIndex];
    return m_Props[(int)type].m_IsWalkable;
}

bool Tilemap::IsTileWalkablePathfinder(vec2 worldPos)
{
    int tx = (int)(worldPos.x);// / m_TileSize.x);
    int ty = (int)(worldPos.y);// / m_TileSize.y);

    if (tx < 0 || tx >= m_MapSize.x) return false;
    if (ty < 0 || ty >= m_MapSize.y) return false;

    int tileIndex = ty * m_MapSize.x + tx;
    TileType type = m_Layout[tileIndex];
    return m_Props[(int)type].m_IsWalkable;
}