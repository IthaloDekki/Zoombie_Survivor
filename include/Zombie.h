#pragma once
#include "Component.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Sound.h"
#include "Timer.h"

class Zombie : public Component {
    public:
        Zombie(GameObject& associated);
        void Damage(int damage);
        void Update(float dt);
        void Render();
        void NotifyCollision(GameObject& other) override;
        ~Zombie();
        static int count;
        void Start() override;

    private:
        Sound deathSound;
        Sound hitSound;

        Animator animator;

        int hitpoints;
        Timer hitTimer;
        Timer deathTimer;
        bool hit;

};