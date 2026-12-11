#include "Character.h"
#include "SpriteRenderer.h"
#include "Animation.h"
#include "GameObject.h"
#include "Gun.h"
#include "State.h"
#include "Game.h"
#include <cmath>


Character::Character(GameObject& associated, string sprite)
    : Component(associated), speed(0.0f, 0.0f), linearSpeed(200), hp(100),
      deathTimer(), animator(associated), facingLeft(false)
{
    SpriteRenderer* sr = new SpriteRenderer(associated, sprite, 3, 4);   // 4 linhas
    associated.AddComponent(sr);

    animator.AddAnimation("idle",        Animation(9, 9, 0));
    animator.AddAnimation("idleLeft",    Animation(9, 9, 0, SDL_FLIP_HORIZONTAL));
    animator.AddAnimation("walking",     Animation(0, 8, 0.1f));
    animator.AddAnimation("walkingLeft", Animation(0, 8, 0.1f, SDL_FLIP_HORIZONTAL));
    animator.AddAnimation("dead",        Animation(10, 10, 0));

    animator.SetAnimation("idle");
};

Character::~Character(){
    if (player == this) {
        player = nullptr;
    };
};


void Character::Start(){
    std::cout << "Character::Start chamado\n";
    State& state = Game::GetInstance().GetState();

    weak_ptr<GameObject> self = state.GetObjectPtr(&associated);

    GameObject*  gunGo = new GameObject();
    gunGo->AddComponent(new Gun(*gunGo, self));

    gun = state.AddObject(gunGo);

};


void Character::Update(float dt) {
    speed = Vec2(0, 0);   

    
    while (!taskQueue.empty()) {
        Command task = taskQueue.front();
        taskQueue.pop();

        if (hp <= 0) continue;   

        if (task.type == Command::MOVE) {
            float len = std::sqrt(task.pos.x * task.pos.x + task.pos.y * task.pos.y);
            if (len > 0) {
                speed = Vec2(task.pos.x / len * linearSpeed,
                             task.pos.y / len * linearSpeed);
            }
        }
        else if (task.type == Command::SHOOT) {
            if (auto gunGo = gun.lock()) {
                Gun* g = gunGo->GetComponent<Gun>();
                if (g != nullptr) {
                    g->Shoot(task.pos);
                }
            }
        }
    }


    associated.box.x += speed.x * dt;
    associated.box.y += speed.y * dt;


    if (hp > 0) {
        bool moving = (speed.x != 0 || speed.y != 0);

        if (speed.x < 0) facingLeft = true;
        else if (speed.x > 0) facingLeft = false;

        if (moving) animator.SetAnimation(facingLeft ? "walkingLeft" : "walking");
        else        animator.SetAnimation(facingLeft ? "idleLeft"    : "idle");
    } else {
        animator.SetAnimation("dead");

        deathTimer.Update(dt);
        if (deathTimer.Get() > 2.0f) {   
            associated.RequestDelete();
        }
    }

    animator.Update(dt);
}

void Character::Render() {};

void Character::Issue(Command task) {
    taskQueue.push(task);
};

Character* Character::player = nullptr;

Character::Command::Command(CommandType type, float x, float y)
    : type(type), pos(x, y)
{};