#include "WaveSpawner.h"
#include "Zombie.h"
#include "Character.h"
#include "AIController.h"
#include "GameObject.h"
#include "Game.h"
#include "State.h"
#include "Camera.h"
#include <cstdlib>
#include <cmath>

Wave::Wave(int zombies, float cooldown) : zombies(zombies), cooldown(cooldown) {};

WaveSpawner::WaveSpawner(GameObject& associated)
    : Component(associated), zombieCounter(0), waves(), zombieCooldownTimer(), currentWave(0)
{
    waves.push_back(Wave(5, 2.0f));
    waves.push_back(Wave(8, 1.5f));
    waves.push_back(Wave(12, 1.0f));
};

Vec2 WaveSpawner::RandomSpawnPosition(){
    int screenW, screenH;
    SDL_GetRendererOutputSize(Game::GetInstance().GetRenderer(), &screenW, &screenH);
    Vec2 center(Camera::pos.x + screenW / 2.0f, Camera::pos.y + screenH / 2.0f);

    float radius = std::sqrt((float)(screenW * screenW + screenH * screenH)) / 2.0f + 100.0f;
    float angle = (std::rand() / (float)RAND_MAX) * 2.0f * M_PI;

    return Vec2(center.x + radius * std::cos(angle),
                center.y + radius * std::sin(angle));
};

void WaveSpawner::Update(float dt){
    zombieCooldownTimer.Update(dt);

    if (currentWave >= (int)waves.size()) return;
    Wave& wave = waves[currentWave];

    if (zombieCounter < wave.zombies) {
        if (zombieCooldownTimer.Get() > wave.cooldown) {

            // 1 NPC por wave, junto com o primeiro zumbi
            if (zombieCounter == 0) {
                Vec2 npcPos = RandomSpawnPosition();

                GameObject* npcGO = new GameObject();
                npcGO->AddComponent(new Character(*npcGO, "resources/img/Player.png"));
                npcGO->AddComponent(new AIController(*npcGO));
                npcGO->box.x = npcPos.x - npcGO->box.w / 2;
                npcGO->box.y = npcPos.y - npcGO->box.h / 2;

                Game::GetInstance().GetState().AddObject(npcGO);
            }

            Vec2 zombiePos = RandomSpawnPosition();

            GameObject* zombieGO = new GameObject();
            zombieGO->AddComponent(new Zombie(*zombieGO));
            zombieGO->box.x = zombiePos.x - zombieGO->box.w / 2;
            zombieGO->box.y = zombiePos.y - zombieGO->box.h / 2;

            Game::GetInstance().GetState().AddObject(zombieGO);

            zombieCounter++;
            zombieCooldownTimer.Restart();
        }
    } else if (Zombie::count == 0) {
        currentWave++;
        zombieCounter = 0;
        zombieCooldownTimer.Restart();

        if (currentWave >= (int)waves.size()) {
            associated.RequestDelete();
        }
    }
};

void WaveSpawner::Render() {};