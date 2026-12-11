#include "TileMap.h"
#include "Camera.h"
#include <fstream>
#include <vector>

using namespace std;

TileMap::TileMap(GameObject& associated, string file, TileSet* tileSet) : Component(associated) {
    cameraFactors = {0.5f, 1.0f};
    Load(file);
    SetTileSet(tileSet);

};

void TileMap::Load(string file){
    ifstream mapFile(file);

    if (!mapFile.is_open()) {
        throw std::runtime_error("Erro ao abrir o mapa: " + file);
    };

    char separator1, separator2, separator3;

    if (!(mapFile >> mapWidth >> separator1
                >> mapHeight >> separator2
                >> mapDepth >> separator3)
        || separator1 != ','
        || separator2 != ','
        || separator3 != ',') {
        throw std::runtime_error("Erro ao ler dimensoes do mapa");
    }

    tileMatrix.resize(mapWidth * mapHeight * mapDepth);

    for (int z = 0; z < mapDepth; z++)
    {
        for (int y = 0; y < mapHeight; y++)
        {
            for (int x = 0; x < mapWidth; x++)
            {
                int index = x + y * mapWidth + z * mapWidth * mapHeight;

                if (!(mapFile >> tileMatrix[index])) {
                    throw std::runtime_error("Erro ao ler tile do mapa");
                }

                if (mapFile.peek() == ',') {
                    mapFile.get();
                }
            }
        }
    }

    mapFile.close();
}

void TileMap::SetTileSet(TileSet* tileSet){
    this->tileSet.reset(tileSet);
};

void TileMap::Update(float dt)
{
}


int& TileMap::At(int x, int y, int z) {
    if (x < 0 || x >= mapWidth ||
        y < 0 || y >= mapHeight ||
        z < 0 || z >= mapDepth)
    {
        throw std::out_of_range("Posicao invalida no TileMap");
    };
    return tileMatrix[
        x + y * mapWidth + z * mapWidth * mapHeight
    ];
};

void TileMap::RenderLayer(int layer){
    for (int y = 0; y < mapHeight; y++){
        for (int x = 0; x < mapWidth; x++){
            int tile = At(x, y, layer);

            if (tile >= 0) {
                float posX = associated.box.x +
                             x * tileSet->GetTileWidth();

                float posY = associated.box.y +
                             y * tileSet->GetTileHeight();

                tileSet->RenderTile(tile, posX, posY);
            };
        }
    }

};

void TileMap::Render(){
    for (int layer = 0; layer < mapDepth; layer++)
    {
        tileSet->SetCameraFactor(cameraFactors[layer]);
        RenderLayer(layer);
    };
};

int TileMap::GetWidth(){
    return mapWidth;    
};
int TileMap::GetHeight(){
    return mapHeight;
};
int TileMap::GetDepth(){
    return mapDepth;
};