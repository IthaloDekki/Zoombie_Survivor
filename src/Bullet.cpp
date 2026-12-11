#include "Bullet.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Vec2.h"
#include "Collider.h"
#include "Character.h"
#include "Zombie.h"
#include <cmath>

using namespace std;
Bullet::Bullet(GameObject& associated, float angle, float speed, int damage,float maxDistance, bool targetsPlayer)
    :   Component(associated)
{
    SpriteRenderer* sr = new SpriteRenderer(
        associated,
        "resources/img/Bullet.png"
    );

    associated.AddComponent(sr);
    sr->SetScale(0.5f, 0.5f);

    this->speed = Vec2(cos(angle) * speed, sin(angle) * speed);

    this->distanceLeft = maxDistance;
    this->damage = damage;
    this->targetsPlayer = targetsPlayer;
};

void Bullet::Update(float dt){
    float distance = sqrt(speed.x * speed.x + speed.y * speed.y) * dt;

    associated.box.x += speed.x * dt;
    associated.box.y += speed.y * dt;

    distanceLeft -= distance;
    if (distanceLeft <= 0) {
        associated.RequestDelete();
    }
};

void Bullet::Render() {}

int Bullet::GetDamage() {
    return damage;
}

void Bullet::NotifyCollision(GameObject& other){
    Character* ch = other.GetComponent<Character>();
    if (ch != nullptr) {
        bool hitIsPlayer = (ch == Character::player);
        if (hitIsPlayer == targetsPlayer) {
            associated.RequestDelete();
        }
        return;
    }
    if (other.GetComponent<Zombie>() != nullptr) {
        associated.RequestDelete();
    }
};

void Bullet::Start(){
    associated.AddComponent(new Collider(associated));
}