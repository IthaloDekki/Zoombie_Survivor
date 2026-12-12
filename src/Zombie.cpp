#include "Zombie.h"
#include "GameObject.h"
#include "Animator.h"
#include "InputManager.h"
#include "Camera.h"
#include "Collider.h"
#include "Character.h"
#include <cmath>
#include <Bullet.h>


int Zombie::count = 0;

Zombie::Zombie(GameObject& associated)
    : Component(associated),  
    deathSound("resources/audio/Dead.wav"), 
    hitSound("resources/audio/Hit0.wav"), 
    animator(associated), 
    hitpoints(100), hitTimer(), deathTimer(), hit(false)
{
    SpriteRenderer* sr = new SpriteRenderer(associated, "resources/img/Enemy.png", 3, 2);
    associated.AddComponent(sr);

    count++;

    animator.AddAnimation("hit", Animation(4, 4, 0));
    animator.AddAnimation("walking", Animation(0, 3, 0.15f));
    animator.AddAnimation("dead", Animation(5, 5, 0));
    animator.AddAnimation("walkingLeft", Animation(0, 3, 0.15f, SDL_FLIP_HORIZONTAL));

    animator.SetAnimation("walking");
}

Zombie::~Zombie(){
    count--;
}

void Zombie::Damage(int damage) {
    if (hitpoints <= 0) {
        return;
    }

    hitpoints -= damage;

    
    
    if (hitpoints <= 0) {
        deathSound.Play(1);
        animator.SetAnimation("dead");
        deathTimer.Restart();

        Collider* col = associated.GetComponent<Collider>();
        if (col != nullptr) {
            associated.RemoveComponent(col);
        }
        return;        
    }
    
    hitSound.Play();
    hit=true; 
    hitTimer.Restart();
    animator.SetAnimation("hit");
}

void Zombie::Update(float dt) {
    animator.Update(dt);

    if (hitpoints <= 0){
        deathTimer.Update(dt);

        if (deathTimer.Get() >= 5.0f) {
            associated.RequestDelete();
        };

        return;
    };

    if (hit) {
        hitTimer.Update(dt);

        if (hitTimer.Get() >= 0.5f) {
            animator.SetAnimation("walking");
            hit = false;
        };
    };

    if (Character::player != nullptr) {
        Vec2 myCenter(associated.box.x + associated.box.w / 2,
                      associated.box.y + associated.box.h / 2);
        Vec2 dir = Character::player->GetPosition() - myCenter;
        float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        if (dist > 1.0f) {
            if (!hit) {
                animator.SetAnimation(dir.x < 0 ? "walkingLeft" : "walking");
            }
            associated.box.x += dir.x / dist * 80.0f * dt;
            associated.box.y += dir.y / dist * 80.0f * dt;
        }
    }

}

void Zombie::Render() {}

void Zombie::NotifyCollision(GameObject& other){
    Bullet* bullet = other.GetComponent<Bullet>();
    if (bullet != nullptr) {
        Damage(bullet->GetDamage());
    }
}

void Zombie::Start(){
    associated.AddComponent(new Collider(associated));
}
