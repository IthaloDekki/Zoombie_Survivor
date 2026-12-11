#include "Collider.h"
#include "GameObject.h"
#include <cmath>

#ifdef DEBUG
#include "Camera.h"
#include "Game.h"
#include "SDL_include.h"   // ou o include de SDL que o resto do projeto usa
#endif

Collider::Collider(GameObject& associated, Vec2 scale, Vec2 offset)
    : Component(associated), scale(scale), offset(offset)
{};

void Collider::Update(float dt){
    box = associated.box;
    box.w *= scale.x;
    box.h *= scale.y;

    Vec2 center = associated.box.GetCenter();
    Vec2 rotatedOffset = offset.Rotate(associated.angleDeg * M_PI / 180.0f);

    box.x = center.x + rotatedOffset.x - box.w / 2;
    box.y = center.y + rotatedOffset.y - box.h / 2;
};

void Collider::Render() {
#ifdef DEBUG
    float angle = associated.angleDeg * M_PI / 180.0f;
    Vec2 center = box.GetCenter();
    SDL_Point points[5];

    Vec2 point = (Vec2(box.x, box.y) - center).Rotate(angle) + center - Camera::pos;
    points[0] = {(int)point.x, (int)point.y};
    points[4] = {(int)point.x, (int)point.y};

    point = (Vec2(box.x + box.w, box.y) - center).Rotate(angle) + center - Camera::pos;
    points[1] = {(int)point.x, (int)point.y};

    point = (Vec2(box.x + box.w, box.y + box.h) - center).Rotate(angle) + center - Camera::pos;
    points[2] = {(int)point.x, (int)point.y};

    point = (Vec2(box.x, box.y + box.h) - center).Rotate(angle) + center - Camera::pos;
    points[3] = {(int)point.x, (int)point.y};

    SDL_SetRenderDrawColor(Game::GetInstance().GetRenderer(), 255, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderDrawLines(Game::GetInstance().GetRenderer(), points, 5);
#endif
}

void Collider::SetScale(Vec2 scale){ this->scale = scale; };
void Collider::SetOffset(Vec2 offset){ this->offset = offset; };