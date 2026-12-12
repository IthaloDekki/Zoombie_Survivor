#include "StageState.h"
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
#include <iostream>
#include <cmath>
#include "Collider.h"
#include "Collision.h"
#include "WaveSpawner.h"
#include "GameData.h"
#include "EndState.h"

StageState::StageState() : music() {
    std::cout << "State criado\n";
}

StageState::~StageState() {
    Camera::Unfollow();
    music.Stop(0);
    objectArray.clear();
}

void StageState::LoadAssets() {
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
    music.Open("resources/audio/BGM.wav");
    music.Play();

    GameObject* spawnerGO = new GameObject();
    spawnerGO->AddComponent(new WaveSpawner(*spawnerGO));
    AddObject(spawnerGO);
}

void StageState::Update(float dt) {
    Camera::Update(dt);

    InputManager& input = InputManager::GetInstance();
    if (input.QuitRequested())       quitRequested = true;
    if (input.KeyPress(SDLK_ESCAPE)) popRequested = true;

    UpdateArray(dt);

    // Colisões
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

    // Remove os mortos
    for (int i = 0; i < (int)objectArray.size(); i++) {
        if (objectArray[i]->IsDead()) {
            objectArray.erase(objectArray.begin() + i);
            i--;
        }
    }

    // Fim de jogo
    bool lost = Character::player == nullptr;

    bool wavesLeft = false;
    for (auto& obj : objectArray) {
        if (obj->GetComponent<WaveSpawner>() != nullptr) wavesLeft = true;
    }

    if (!popRequested && (lost || !wavesLeft)) {
        std::cout << "lost=" << lost << " wavesLeft=" << wavesLeft << std::endl;
        Camera::Unfollow();
        GameData::playerVictory = !lost;
        popRequested = true;
        Game::GetInstance().Push(new EndState());
    }
}

void StageState::Render() {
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

void StageState::Start() {
    std::cout << "StageState::Start chamado\n";
    LoadAssets();
    StartArray();
}

void StageState::Pause() {}

void StageState::Resume() {}