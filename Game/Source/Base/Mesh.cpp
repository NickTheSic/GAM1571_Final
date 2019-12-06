#include "GamePCH.h"

#include "Base/Mesh.h"
#include "Base/VertexFormat.h"
#include "GameObjects/Ball.h"
#include "GameObjects/Camera.h"
#include "GameObjects/GameObject.h"

using namespace fw;

Mesh::Mesh()
: m_BoundingBox( vec2(0,0), vec2(0,0) )
{
    m_VBO = 0;

    m_PrimitiveType = -1;
    m_NumVerts = 0;
}
    
Mesh::~Mesh()
{
    glDeleteBuffers( 1, &m_VBO );
}

void Mesh::Init(VertexFormat* pVerts, unsigned int numVerts, GLenum primitiveType)
{
    // Gen and fill buffer with our attributes.
    glGenBuffers( 1, &m_VBO );
    glBindBuffer( GL_ARRAY_BUFFER, m_VBO );
    glBufferData( GL_ARRAY_BUFFER, sizeof(VertexFormat) * numVerts, pVerts, GL_STATIC_DRAW );
    glBindBuffer( GL_ARRAY_BUFFER, 0 );

    m_NumVerts = numVerts;
    m_PrimitiveType = primitiveType;
}

void Mesh::Draw(Camera* pCamera, ShaderProgram* pShader, vec2 pos, GLuint textureID)
{
    assert( m_PrimitiveType != -1 );
    assert( m_NumVerts != 0 );

    // Setup attributes.
    glBindBuffer( GL_ARRAY_BUFFER, m_VBO );

    GLint locPosition = glGetAttribLocation( pShader->GetProgram(), "a_Position" );
    if( locPosition != -1 )
    {
        glVertexAttribPointer( locPosition, 2, GL_FLOAT, GL_FALSE, 20, (void*)0 );
        glEnableVertexAttribArray( locPosition );
    }

    GLint locColor = glGetAttribLocation( pShader->GetProgram(), "a_Color" );
    if( locColor != -1 )
    {
        glVertexAttribPointer( locColor, 4, GL_UNSIGNED_BYTE, GL_TRUE, 20, (void*)8 );
        glEnableVertexAttribArray( locColor );
    }

    GLint locUV = glGetAttribLocation( pShader->GetProgram(), "a_UV" );
    if( locUV != -1 )
    {
        glVertexAttribPointer( locUV, 2, GL_FLOAT, GL_FALSE, 20, (void*)12 );
        glEnableVertexAttribArray( locUV );
    }

    // Enable shader and setup uniforms.
    glUseProgram( pShader->GetProgram() );

    GLint uObjectTranslation = glGetUniformLocation( pShader->GetProgram(), "u_ObjectTranslation" );
    if( uObjectTranslation != -1 )
    {
        glUniform2f( uObjectTranslation, pos.x, pos.y );
    }

    GLint uCameraTranslation = glGetUniformLocation( pShader->GetProgram(), "u_CameraTranslation" );
    if( uCameraTranslation != -1 )
    {
        glUniform2f( uCameraTranslation, -pCamera->GetPosition().x, -pCamera->GetPosition().y );
    }

    GLint uProjectionScale = glGetUniformLocation( pShader->GetProgram(), "u_ProjectionScale" );
    if( uProjectionScale != -1 )
    {
        glUniform2f( uProjectionScale, pCamera->GetProjectionScale().x, pCamera->GetProjectionScale().y );
    }

    // Setup the texture.
    int textureUnit = 0;
    glActiveTexture( GL_TEXTURE0 + textureUnit );
    glBindTexture( GL_TEXTURE_2D, textureID );
    GLint uTexture = glGetUniformLocation( pShader->GetProgram(), "u_Texture" );
    if( uTexture != -1 )
    {
        glUniform1i( uTexture, textureUnit );
    }

    // Draw.
    glDrawArrays( m_PrimitiveType, 0, m_NumVerts );
}

void Mesh::GenerateTriangle()
{
    // ATM this can only be called once, so we assert if it's called again with a VBO already allocated.
    assert( m_VBO == 0 );

    // Vertex position info for a triangle.
    VertexFormat vertices[] = {
        VertexFormat(  0.0f,  4.0f, 0, 255, 0, 255, 0, 0 ),
        VertexFormat( -2.0f, -4.0f, 0, 128, 0, 255, 0, 0 ),
        VertexFormat(  2.0f, -4.0f, 0, 128, 0, 255, 0, 0 ),
    };

    Init( vertices, 3, GL_TRIANGLES );

    m_BoundingBox.Set( vec2(-2,-4), vec2(2,4) );
}

void Mesh::GenerateSquare(float sizex, float sizey)
{
    // ATM this can only be called once, so we assert if it's called again with a VBO already allocated.
    assert(m_VBO == 0);

    // Vertex position info for a building.
// VertexFormat vertices[] = {
//     // Top
//     VertexFormat(0.0f, 0.0f, 255, 0, 0, 255, 0, 0),
//     VertexFormat(0.0f, sizey, 255, 0, 0, 255, 0, 1),
//     VertexFormat(sizex, 0.0f, 255, 0, 0, 255, 1, 0),
//     VertexFormat(0.0f, sizey, 255, 0, 0, 255, 0, 1),
//     VertexFormat(sizex, 0.0f, 255, 0, 0, 255, 1, 0),
//     VertexFormat(sizex, sizey, 255, 0, 0, 255, 1, 1),
// };
//
    float hsizex = sizex / 2;
    float hsizey = sizey / 2;

    VertexFormat vertices[] = {
        // Top
        VertexFormat(-hsizex, -hsizey, 255, 0, 0, 255, 0, 0),
        VertexFormat(-hsizex, hsizey, 255, 0, 0, 255, 0, 1),
        VertexFormat(hsizex,  -hsizey, 255, 0, 0, 255, 1, 0),
        VertexFormat(hsizex, hsizey, 255, 0, 0, 255, 1, 1),
    };


    Init(vertices, 4, GL_TRIANGLE_STRIP);

    m_BoundingBox.Set(vec2(-hsizex, -hsizey), vec2(hsizex, hsizey));
}

void Mesh::GenerateCircle()
{
    // ATM this can only be called once, so we assert if it's called again with a VBO already allocated.
    assert( m_VBO == 0 );

    // Vertex position info for a circle.
    int numSegments = 30;
    float radius = 3.6f;

    VertexFormat* vertices = new VertexFormat[numSegments];
    for( int i=0; i<numSegments; i++ )
    {
        float angleDiff = 2 * PI / numSegments;
        float x = cosf( angleDiff * i ) * radius;
        float y = sinf( angleDiff * i ) * radius;

        vertices[i] = VertexFormat( x, y, 255, 255, 255, 255, x/7.2f+0.5f, y/7.2f+0.5f );
    }

    Init( vertices, numSegments, GL_TRIANGLE_FAN );

    delete[] vertices;

    m_BoundingBox.Set( vec2(-3.6f, -3.6f), vec2(3.6f, 3.6f) );
}
