#include "GamePCH.h"
#include <assert.h>
#include <float.h>
#include <math.h>

#include "Tilemap.h"
#include "Pathfinder.h"

Pathfinder::Pathfinder(Tilemap* pTilemap, ivec2 MapSize)
{
    m_pTilemap = pTilemap;

    m_NumNodes = MapSize.x * MapSize.y;

    m_Nodes = new PathNode[m_NumNodes];
    m_OpenNodes = new int[m_NumNodes];

    m_MapWidth = MapSize.x;
    m_MapHeight = MapSize.y;

    Reset();
}

Pathfinder::~Pathfinder()
{
    delete[] m_Nodes;
    delete[] m_OpenNodes;
}

void Pathfinder::Reset()
{
    m_NumOpen = 0;

    for( int i=0; i<m_NumNodes; i++ )
    {
        m_Nodes[i].parentNodeIndex = -1;
        m_Nodes[i].status = PathNode::Unchecked;
        m_Nodes[i].f = 0;
        m_Nodes[i].g = FLT_MAX; // Set G to be highest cost possible, so any comparison will be better.
        m_Nodes[i].h = -1; // -1 indicates the heuristic hasn't been calculated yet.
    }
}

bool Pathfinder::FindPath(int sx, int sy, int ex, int ey)
{
    // Reset the pathfinder.
    Reset();

    // Get the starting tile index and the destination tile index.
    int startTileIndex = sy * m_MapWidth + sx;
    int endTileIndex = ey * m_MapWidth + ex;

    // Set starting node cost to zero, then add it to the open list to start the process.
    m_Nodes[startTileIndex].g = 0;
    m_Nodes[startTileIndex].h = CalculateH( startTileIndex, endTileIndex );
    m_Nodes[startTileIndex].f = m_Nodes[startTileIndex].g + m_Nodes[startTileIndex].h;
    AddToOpen( startTileIndex );

    while( true )
    {
        // Find the lowest F and remove it from the open list.
        int nodeIndex = FindNodeIndexWithLowestFInOpen();
        RemoveFromOpen( nodeIndex );

        // If we found the end node, we're done. Return.
        if( nodeIndex == endTileIndex )
            return true;

        // Mark the node as closed.
        m_Nodes[nodeIndex].status = PathNode::Closed;

        // Add neighbours to open list.
        AddNeighboursToOpenList( nodeIndex, endTileIndex );

        // If we're out of nodes to check, then we're done without finding the end node.
        if( m_NumOpen == 0 )
            return false;
    }

    // This shouldn't happen, we should either find the destination or run out of nodes in the open list.
    assert( false );
    return false;
}

int Pathfinder::GetPath(int* path, int maxdistance, int ex, int ey)
{
    int nodeIndex = CalculateNodeIndex( ex, ey );

    int length = 0;
    while( true )
    {
        if( path != nullptr && length >= maxdistance )
            return -1; // Path didn't fit in size.

        if( path != nullptr ) // If no path array is passed in, just get the length.
            path[length] = nodeIndex;
        length++;

        nodeIndex = m_Nodes[nodeIndex].parentNodeIndex;

        if( nodeIndex == -1 )
            return length;
    }

    // There should be no way to get here.
    assert( false );
    return -1;
}

void Pathfinder::AddToOpen(int nodeindex)
{
    assert( m_Nodes[nodeindex].status != PathNode::Closed );

    // If the node isn't already open, then add it to the list.
    if( m_Nodes[nodeindex].status != PathNode::Open )
    {
        m_OpenNodes[m_NumOpen] = nodeindex;
        m_NumOpen++;
        m_Nodes[nodeindex].status = PathNode::Open;
    }
}

void Pathfinder::RemoveFromOpen(int nodeindex)
{
    // Remove the node from the open list, since we don't care about order, replace the node we're removing with the last node in list.
    for( int i=0; i<m_NumOpen; i++ )
    {
        if( m_OpenNodes[i] == nodeindex )
        {
            m_NumOpen--;
            m_OpenNodes[i] = m_OpenNodes[m_NumOpen];
            return;
        }
    }
}

int Pathfinder::FindNodeIndexWithLowestFInOpen()
{
    float lowestF = FLT_MAX;
    int lowestIndex = -1;

    // Loop through the nodes in the open list, then find and return the node with the lowest F score.
    for( int i=0; i<m_NumOpen; i++ )
    {
        int nodeIndex = m_OpenNodes[i];

        if( m_Nodes[nodeIndex].f < lowestF )
        {
            lowestF = m_Nodes[nodeIndex].f;
            lowestIndex = nodeIndex;
        }
    }

    return lowestIndex;
}

int Pathfinder::CalculateNodeIndex(int tx, int ty)
{
    assert( tx >= 0 && tx < m_MapWidth &&
            ty >= 0 && ty < m_MapHeight );

    // Calculate the node index based on the tiles x/y.
    return ty * m_MapWidth + tx;
}

int Pathfinder::CheckIfNodeIsClearAndReturnNodeIndex(int tx, int ty)
{
    // If the node is out of bounds, return -1 (an invalid tile index).
    if( tx < 0 || tx >= m_MapWidth || ty < 0 || ty >= m_MapHeight )
        return -1;

    int nodeIndex = ty * m_MapWidth + tx;

    // If the node is already closed, return -1 (an invalid tile index).
    if( m_Nodes[nodeIndex].status == PathNode::Closed )
        return -1;
        
    // If the node can't be walked on, return -1 (an invalid tile index).
    if( m_pTilemap->IsTileWalkablePathfinder( vec2(tx, ty) ) == false )
        return -1;

    // Return a valid tile index.
    return nodeIndex;
}

void Pathfinder::AddNeighboursToOpenList(int nodeIndex, int endNodeIndex)
{
    // Calculate the tile x/y based on the nodeIndex.
    int tx = nodeIndex % m_MapWidth;
    int ty = nodeIndex / m_MapWidth;

    // Fill an array with the four neighbour tile indices. (use CheckIfNodeIsClearAndReturnNodeIndex() for each to see if it's valid).
    int nodestoadd[4];
    nodestoadd[0] = CheckIfNodeIsClearAndReturnNodeIndex( tx  , ty+1 );
    nodestoadd[1] = CheckIfNodeIsClearAndReturnNodeIndex( tx+1, ty   );
    nodestoadd[2] = CheckIfNodeIsClearAndReturnNodeIndex( tx  , ty-1 );
    nodestoadd[3] = CheckIfNodeIsClearAndReturnNodeIndex( tx-1, ty   );

    // Loop through the array.
    for( int i=0; i<4; i++ )
    {
        // Check if the node to add has a valid node index.
        if( nodestoadd[i] != -1 )
        {
            int neighbourNodeIndex = nodestoadd[i];

            int cost = 1; // Assume a travel cost of 1 for each tile.

            // Add the node to the open list.
            AddToOpen( neighbourNodeIndex );
            
            // Calculate a new G cost.
            float newG = m_Nodes[nodeIndex].g + cost;

            // If the new cost is less than the previous cost, then overwrite the values.
            if( newG < m_Nodes[neighbourNodeIndex].g )
            {
                // Set the parent node.
                m_Nodes[neighbourNodeIndex].parentNodeIndex = nodeIndex;

                // Set the new cost to travel to that node.
                m_Nodes[neighbourNodeIndex].g = newG;

                // If we haven't already calculated the heuristic, calculate it.
                m_Nodes[neighbourNodeIndex].h = CalculateH( neighbourNodeIndex, endNodeIndex );

                // Calculate the final value.
                m_Nodes[neighbourNodeIndex].f = m_Nodes[neighbourNodeIndex].g + m_Nodes[neighbourNodeIndex].h;
            }
        }
    }
}

float Pathfinder::CalculateH(int nodeIndex1, int nodeIndex2)
{
    int x1 = nodeIndex1 % m_MapWidth;
    int y1 = nodeIndex1 / m_MapWidth;

    int x2 = nodeIndex2 % m_MapWidth;
    int y2 = nodeIndex2 / m_MapWidth;

    // Calculate the h score using the Manhatten distance (absolute diff in x + absolute diff in y).
    return abs(x1 - x2) + abs(y1 - y2);
}
