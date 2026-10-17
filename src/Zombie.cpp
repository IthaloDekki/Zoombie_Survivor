#include "Zombie.h"
#include "GameObject.h"
#include "Animator.h"
#include "InputManager.h"
#include "Camera.h"

Zombie::Zombie(GameObject& associated)
    : Component(associated),  
    deathSound("resources/audio/Dead.wav"), 
    hitSound("resources/audio/Hit0.wav"), 
    animator(associated), 
    hitpoints(100), hitTimer(), deathTimer(), hit(false)
{
    SpriteRenderer* sr = new SpriteRenderer(associated, "resources/img/Enemy.png", 3, 2);
    associated.AddComponent(sr);

    animator.AddAnimation("hit", Animation(4, 4, 0));
    animator.AddAnimation("walking", Animation(0, 3, 10));
    animator.AddAnimation("dead", Animation(5, 5, 0));

    animator.SetAnimation("walking");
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
        return;        
    }
    
    hitSound.Play();
    hit=true; // arrumar animação de hit, fica pra sempre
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

        if (hitTimer.Get() >= 5.0f) {
            animator.SetAnimation("walking");
            hit = false;
        };
    };

    if (InputManager::GetInstance().MousePress(SDL_BUTTON_LEFT))
    {
        
        int mouseX = InputManager::GetInstance().GetMouseX() 
                        + static_cast<int>(Camera::pos.x);
        int mouseY = InputManager::GetInstance().GetMouseY()
                        + static_cast<int>(Camera::pos.y);

        if (mouseX >= associated.box.x &&
            mouseX <= associated.box.x + associated.box.w &&
            mouseY >= associated.box.y &&
            mouseY <= associated.box.y + associated.box.h)
        {
            Damage(10);
        }
    }

}

void Zombie::Render() {}