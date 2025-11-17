#include <stdio.h>
#include <tmxlite/Map.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/TileLayer.hpp>
#include <tmxlite/Tileset.hpp>
#include <GL/glew.h>
#include <iostream>

struct TileLayerData
{
    std::vector<GLfloat> vertices;
    std::vector<GLuint>  indices;
};

// center-origin, using your -width/2 .. width/2, etc.
inline TileLayerData BuildTileLayerData(const tmx::TileLayer& layer, tmx::Vector2u mapSizeTiles,
                                        tmx::Vector2u tileSizePx,const tmx::Tileset& tileset)
{
    TileLayerData out;

    const auto& tiles = layer.getTiles();
    tmx::Vector2u layerSizeTiles = layer.getSize();

    if (!tiles.empty() &&
        tiles.size() != layerSizeTiles.x * layerSizeTiles.y)
    {
        std::cout << "WARNING: tileLayer size mismatch. "
            << "layerSizeTiles=" << layerSizeTiles.x << "x" << layerSizeTiles.y
            << " tiles.size()=" << tiles.size() << "\n";
    }

    unsigned int firstGID = tileset.getFirstGID();
    tmx::Vector2u tsSizePx = tileset.getImageSize(); // tileset image size in pixels (w,h)    

    unsigned int tilesPerRow = tileset.getColumnCount();
    if (tilesPerRow == 0)
        tilesPerRow = tsSizePx.x / tileSizePx.x;

    // center map around (0,0)
    /*
    float mapW = static_cast<float>(mapSize.x * tileSize.x);
    float mapH = static_cast<float>(mapSize.y * tileSize.y);

    float offsetX = -mapW * 0.5f;
    float offsetY = -mapH * 0.5f;
    */
    std::size_t tileCount =
        static_cast<std::size_t>(layerSizeTiles.x) *
        static_cast<std::size_t>(layerSizeTiles.y);


    out.vertices.reserve(tileCount * 4u * 8u);   // 4 vertices * 8 floats
    out.indices.reserve(tileCount * 6u);        // 2 triangles

    for (unsigned int y = 0; y < layerSizeTiles.y; ++y)
    {
        for (unsigned int x = 0; x < layerSizeTiles.x; ++x)
        {
            const auto& tile = tiles[y * layerSizeTiles.x + x];
            unsigned int gid = tile.ID;

            if (gid == 0) continue; // empty cell

            unsigned int localID = gid - firstGID;

            unsigned int tileX = localID % tilesPerRow;
            unsigned int tileY = localID / tilesPerRow;

            float w = static_cast<float>(tileSizePx.x);
            float h = static_cast<float>(tileSizePx.y);
            float wx = static_cast<float>(x) * w;
            float wy = static_cast<float>(y) * h;
            

            // texture coordinates in [0,1]
            float u0 = (tileX * w) / static_cast<float>(tsSizePx.x);
            float v0 = (tileY * h) / static_cast<float>(tsSizePx.y);
            float u1 = ((tileX + 1) * w) / static_cast<float>(tsSizePx.x);
            float v1 = ((tileY + 1) * h) / static_cast<float>(tsSizePx.y);

            // NOTE: because you do stbi_set_flip_vertically_on_load(true),
            // you MAY need to swap v0 and v1 if tiles appear upside-down:
            // std::swap(v0, v1);

            // base index for this tile (how many vertices already in buffer)
            GLuint baseIndex = static_cast<GLuint>(out.vertices.size() / 8);

            //V0
            out.vertices.push_back(wx);
            out.vertices.push_back(wy);
            out.vertices.push_back(0.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(u0);
            out.vertices.push_back(v0);

            //V1
            out.vertices.push_back(wx + w);
            out.vertices.push_back(wy);
            out.vertices.push_back(0.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(u1);
            out.vertices.push_back(v0);

            //V2
            out.vertices.push_back(wx + w);
            out.vertices.push_back(wy + h);
            out.vertices.push_back(0.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(u1);
            out.vertices.push_back(v1);

            //V3
            out.vertices.push_back(wx);
            out.vertices.push_back(wy + h);
            out.vertices.push_back(0.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(1.0f);
            out.vertices.push_back(u0); 
            out.vertices.push_back(v1); 

            //Indices
            out.indices.push_back(baseIndex + 0);   
            out.indices.push_back(baseIndex + 1);   
            out.indices.push_back(baseIndex + 2);   

            out.indices.push_back(baseIndex + 0);   
            out.indices.push_back(baseIndex + 2);   
            out.indices.push_back(baseIndex + 3);   
        }
    }

    return out;
}
