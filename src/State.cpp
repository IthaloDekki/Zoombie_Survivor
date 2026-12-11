#include "State.h"
#include "Game.h"
#include "Sprite.h"
#include "Zombie.h"
#include "TileMap.h"
#include "TileSet.h"
#include "InputManager.h"
#include "Camera.h"
#include "Character.h"
#include "PlayerController.h"
#include <algorithm>
#include "Collider.h"
#include "Collision.h"
#include "WaveSpawner.h"

State::State()
    :   music(),
        quitRequested(false),
        started(false)

{
    std::cout << "State criado\n";
};

State::~State(){
    objectArray.clear();
};

void State::LoadAssets() {
    std::cout << "LoadAssets chamado\n";

    GameObject* bg = new GameObject();
    SpriteRenderer* sr = new SpriteRenderer( // background
        *bg,
        "resources/img/Background.png"
    );
    bg->AddComponent(sr);
    bg->z = -2;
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
    mapGO->z = -1;
    mapGO->box.x = 0;
    mapGO->box.y = 0;

    AddObject(mapGO);

    
    GameObject* ch = new GameObject();
    Character* character = new Character(*ch, "resources/img/Player.png");
    ch->AddComponent(character);
    ch->AddComponent(new PlayerController(*ch));
    
    ch->box.x = 1280 - ch->box.w / 2;
    ch->box.y = 1280 - ch->box.h / 2;
    
    Character::player = character;
    AddObject(ch);

    
    Camera::Follow(ch);
    music.Open("resources/audio/BGM.wav"); // definir na classe Music
    music.Play();
    
    GameObject* spawnerGO = new GameObject();
    spawnerGO->AddComponent(new WaveSpawner(*spawnerGO));
    AddObject(spawnerGO);
};

void State::Update(float dt) {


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

    for (int i = 0; i < (int)objectArray.size(); i++) {
        Collider* colA = objectArray[i]->GetComponent<Collider>();
        if (colA == nullptr) continue;

        for (int j = i + 1; j < (int)objectArray.size(); j++) {
            Collider* colB = objectArray[j]->GetComponent<Collider>();
            if (colB == nullptr) continue;

            float angleA = objectArray[i]->angleDeg * M_PI / 180.0f;
            float angleB = objectArray[j]->angleDeg * M_PI / 180.0f;

            if (Collision::IsColliding(colA->box, colB->box, angleA, angleB)) {
                objectArray[i]->NotifyCollision(*objectArray[j]);
                objectArray[j]->NotifyCollision(*objectArray[i]);
            }
        }
    }

    for (int i=0; i < (int)objectArray.size(); i++) {
        if (objectArray[i]->IsDead()){
            objectArray.erase(objectArray.begin() + i);
            i--;
        };
    };
};

void State::Render() {
    std::vector<GameObject*> order;
    order.reserve(objectArray.size());
    for (unsigned i = 0; i < objectArray.size(); i++) {
        order.push_back(objectArray[i].get());
    }

    std::stable_sort(order.begin(), order.end(),
        [](GameObject* a, GameObject* b) {
            if (a->z != b->z) return a->z < b->z;               // camada primeiro
            return a->box.y + a->box.h < b->box.y + b->box.h;   // depois o pé
        });

    for (unsigned i = 0; i < order.size(); i++) {
        order[i]->Render();
    }
}

weak_ptr<GameObject> State::AddObject(GameObject* go) {
    shared_ptr<GameObject> sharedGo(go);

    objectArray.push_back(sharedGo);

    if (started){
        go->Start();
    };

    return weak_ptr<GameObject> (sharedGo);
};

bool State::QuitRequested() {
    return quitRequested;
};

void State::Start(){
    std::cout << "State::Start chamado\n";
    LoadAssets();

    for(unsigned i=0; i < objectArray.size(); i++){
        objectArray[i]->Start();
    };

    started=true;
};

weak_ptr<GameObject> State::GetObjectPtr(GameObject* go) {
    for (unsigned i=0; i < objectArray.size(); i++) {
        if (objectArray[i].get() == go) {
            return weak_ptr<GameObject>(objectArray[i]);
        };
    };

    return weak_ptr<GameObject>();
};
