#pragma once
#include "Component.h"
#include "Timer.h"
#include "Vec2.h"
#include <vector>

class Wave {
    public:
        Wave(int zombies, float cooldown);
        int zombies;
        float cooldown;
};

class WaveSpawner : public Component {
    public:
        WaveSpawner(GameObject& associated);
        void Update(float dt) override;
        void Render() override;

    private:
        int zombieCounter;
        std::vector<Wave> waves;
        Timer zombieCooldownTimer;
        int currentWave;
        Vec2 RandomSpawnPosition();
};