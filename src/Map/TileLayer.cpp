#include "TileLayer.h"
#include "../Graphics/TextureManager.h"

TileLayer::TileLayer(int tilesize, int numrow, int numcol, TileMap tilemap, TilesetList tilesets)
{
    m_TileSize = tilesize;
    m_NumRows = numrow;
    m_NumCols = numcol;
    m_Tilemap = tilemap;
    m_Tilesets = tilesets;

    for(int i = 0; i < m_Tilesets.size(); i++)
    {
        TextureManager::GetInstance()->Load(m_Tilesets[i].Name, "assets/Dungeon_tileset/" + m_Tilesets[i].Source);
    }
}

void TileLayer::Render()
{
    for(int i = 0; i < m_NumRows; i++)
        for(int j = 0; j < m_NumCols; j++)
        {
            int tileID = m_Tilemap[i][j];

            // comme 0 est la transparence on veut directement aller dans le prochain iteration
            if(tileID == 0)
                continue;
            else
            {
                int tilesetIndex;
                // on veux s'assurer qu'on en a plus qu'un 
                if(m_Tilesets.size() >= 1)
                {

                    for(int k = 0; k < m_Tilesets.size(); k++)
                    {
                        // est-ce que le tileID est dans le tileset courant
                        if(tileID > m_Tilesets[k].FirstID && tileID < m_Tilesets[k].LastID)
                        {
                            // oui alors on peut translater le id
                            tileID = tileID + m_Tilesets[k].TileCount - m_Tilesets[k].LastID;
                            tilesetIndex = k;
                            break;
                        }
                        
                    }
                }

                Tileset ts = m_Tilesets[tilesetIndex];
                int tileRow = tileID/ts.NumCols;
                int tileCol = tileID - tileRow*ts.NumCols-1;

                // si le tileID est sur la dernier colonne
                if(tileID % ts.NumCols == 0)
                {
                    tileRow--;
                    tileCol = ts.NumCols -1;
                }

                TextureManager::GetInstance()->DrawTile(ts.Name, ts.TileSize, j*ts.TileSize, i*ts.TileSize, tileRow, tileCol, 3,3);
            }

            
            
        }
}

void TileLayer::Update()
{
}
