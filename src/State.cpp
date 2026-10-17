#include "State.h"
#include "Game.h"
#include "Sprite.h"
#include "Zombie.h"
#include "TileMap.h"
#include "TileSet.h"
#include "InputManager.h"
#include "Camera.h"

State::State()
    :   music(),
        quitRequested(false) 

{
    LoadAssets();
};

State::~State(){
    objectArray.clear();
};

void State::LoadAssets() {

    GameObject* bg = new GameObject();
    SpriteRenderer* sr = new SpriteRenderer( // background
        *bg,
        "resources/img/Background.png"
    );
    bg->AddComponent(sr);
    sr->SetCameraFollower(true);
    AddObject(bg);

    GameObject* mapGO = new GameObject();
    TileSet* tileSet = new TileSet(
        64,
        64,
        "resources/img/Tileset.png"
    );

    mapGO->AddComponent(
        new TileMap(
            *mapGO,
            "resources/map/map.txt",
            tileSet
        )
    );
    mapGO->box.x = 0;
    mapGO->box.y = 0;

    AddObject(mapGO);

    music.Open("resources/audio/BGM.wav"); // definir na classe Music
    music.Play();
};

void State::Update(float dt) {
    if (InputManager::GetInstance().KeyPress(SDLK_SPACE))
    {
        std::cout << "SPACE detectado\n";
    }

    Camera::Update(dt);

    if (InputManager::GetInstance().QuitRequested() || 
        InputManager::GetInstance().KeyPress(SDLK_ESCAPE)) 
    {
        quitRequested = true;
    };

    if (InputManager::GetInstance().KeyPress(SDLK_SPACE))
    {

        GameObject* zombieGO = new GameObject();

        zombieGO->AddComponent(new Zombie(*zombieGO));

        zombieGO->box.x = InputManager::GetInstance().GetMouseX()
                            + static_cast<int>(Camera::pos.x);
        zombieGO->box.y = InputManager::GetInstance().GetMouseY()
                            + static_cast<int>(Camera::pos.y);

        AddObject(zombieGO);
    }

    for (int i=0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Update(dt);
    };

    for (int i=0; i < (int)objectArray.size(); i++) {
        if (objectArray[i]->IsDead()){
            objectArray.erase(objectArray.begin() + i);
            i--;
        };
    };
};

void State::Render() {
    for (int i=0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Render();
    };
};

void State::AddObject(GameObject* go) {
    objectArray.emplace_back(go);
}

bool State::QuitRequested() {
    return quitRequested;
}

