#include "Gun.h"
#include "SpriteRenderer.h"
#include "GameObject.h"
#include "Game.h"
#include "Bullet.h"
#include "Character.h"
#include <cmath>
#include <string>

static const float GUN_DISTANCE = 40.0f;   // distância da arma ao centro do corpo
static const float TIME_SHOT    = 0.3f;    // estado 1: entre atirar e recarregar
static const float TIME_RELOAD  = 0.5f;    // estado 2: recarregando
static const float TIME_READY   = 0.2f;    // estado 3: recarregada, ainda não pronta
static const int   PELLETS = 3;      // número de projéteis (use ímpar)
static const float SPREAD  = 0.12f;  // abertura entre eles, em radianos (~7°)

Gun::Gun(GameObject& associated, weak_ptr<GameObject> character)
    : Component(associated),
      shotSound("resources/audio/Range.wav"),
      reloadSound("resources/audio/PumpAction.mp3"),
      cooldownState(0),
      cdTimer(),
      character(character),
      angle(0),
      animator(associated)
{
    SpriteRenderer* sr = new SpriteRenderer(associated, "resources/img/Gun.png", 3, 2);
    associated.AddComponent(sr);

    animator.AddAnimation("idle",          Animation(0, 0, 0));
    animator.AddAnimation("idleFlip",      Animation(0, 0, 0, SDL_FLIP_VERTICAL));
    animator.AddAnimation("reloading",     Animation(1, 5, 10));
    animator.AddAnimation("reloadingFlip", Animation(1, 5, 10, SDL_FLIP_VERTICAL));

    animator.SetAnimation("idle");
};

void Gun::Update(float dt) {
    shared_ptr<GameObject> charGo = character.lock();
    if (!charGo) {
        std::cout << "Gun perdeu o personagem\n";
        associated.RequestDelete();
        return;

    }

    // Posição: à frente do corpo, na direção do ângulo
    float bodyX = charGo->box.x + charGo->box.w / 2;
    float bodyY = charGo->box.y + charGo->box.h / 2;

    associated.box.x = bodyX + std::cos(angle) * GUN_DISTANCE - associated.box.w / 2;
    associated.box.y = bodyY + std::sin(angle) * GUN_DISTANCE - associated.box.h / 2;

    // Rotação (item 1). Se o Gun.png apontar para cima, some 90.
    associated.angleDeg = angle * 180.0 / M_PI;

    // Espelhamento (item 3): apontando para a esquerda, a arma ficaria de cabeça para baixo
    std::string suffix = (std::cos(angle) < 0) ? "Flip" : "";

    // Máquina de estados do pump action
    cdTimer.Update(dt);

    if (cooldownState == 1 && cdTimer.Get() >= TIME_SHOT) {
        reloadSound.Play();
        cooldownState = 2;
        cdTimer.Restart();
    }
    else if (cooldownState == 2 && cdTimer.Get() >= TIME_RELOAD) {
        cooldownState = 3;
        cdTimer.Restart();
    }
    else if (cooldownState == 3 && cdTimer.Get() >= TIME_READY) {
        cooldownState = 0;
    }

    // A animação segue o estado: "reloading" só no estado 2
    if (cooldownState == 2) animator.SetAnimation("reloading" + suffix);
    else                    animator.SetAnimation("idle" + suffix);

    animator.Update(dt);
}

void Gun::Render() {};

void Gun::Shoot(Vec2 target) {
    std::shared_ptr<GameObject> charGO = character.lock();
    if (cooldownState != 0 || !charGO) return;

    Vec2 charCenter(charGO->box.x + charGO->box.w / 2.0f,
                    charGO->box.y + charGO->box.h / 2.0f);
    angle = std::atan2(target.y - charCenter.y, target.x - charCenter.x);

    shotSound.Play(1);
    cooldownState = 1;
    cdTimer.Restart();

    Vec2 gunCenter(charCenter.x + GUN_DISTANCE * std::cos(angle),
                   charCenter.y + GUN_DISTANCE * std::sin(angle));
    float muzzleDist = associated.box.w / 2.0f;
    Vec2 muzzlePos(gunCenter.x + muzzleDist * std::cos(angle),
                   gunCenter.y + muzzleDist * std::sin(angle));

        Character* shooter = charGO->GetComponent<Character>();
    bool targetsPlayer = (shooter != Character::player);

    for (int i = 0; i < PELLETS; i++) {
        float pelletAngle = angle + (i - PELLETS / 2) * SPREAD;

        GameObject* bulletGO = new GameObject();
        Bullet* bullet = new Bullet(*bulletGO, pelletAngle, 700.0f, 15, 1000.0f, targetsPlayer);
        bulletGO->AddComponent(bullet);

        bulletGO->box.x = muzzlePos.x - bulletGO->box.w / 2.0f;
        bulletGO->box.y = muzzlePos.y - bulletGO->box.h / 2.0f;
        bulletGO->angleDeg = pelletAngle * 180.0 / M_PI;

        Game::GetInstance().GetCurrentState().AddObject(bulletGO);
    }

}