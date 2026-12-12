#pragma once
#include "Component.h"
#include "Animator.h"
#include "Vec2.h"
#include "Timer.h"
#include <string>
#include "Sound.h"
#include <vector>
#include <memory>
#include <queue>

using namespace std;

class Character: public Component{
    public: 

        class Command {
            public:
                enum CommandType { MOVE, SHOOT};
                Command(CommandType type, float x, float y);

                CommandType type;
                Vec2 pos;
        };
        Character(GameObject& associated, string sprite);
        ~Character();

        void Start();
        void Update(float dt);
        void Render();

        void Issue(Command task);
        static Character* player;
        void NotifyCollision(GameObject& other) override;
        Vec2 GetPosition();
        void ScaleSpeed(float factor) { linearSpeed *= factor; }
    
    private:

        weak_ptr<GameObject> gun;
        queue<Command> taskQueue;
        Vec2 speed;
        float linearSpeed;
        int hp;
        Timer deathTimer;
        Animator animator;
        bool facingLeft;
        void TakeDamage(int damage);
        Timer damageCooldown;
        Sound hitSound;
        Sound deathSound;

};