#include "PlayerController.h"
#include "Character.h"
#include "GameObject.h"
#include "InputManager.h"
#include "Camera.h"
#include <SDL2/SDL.h>

PlayerController::PlayerController(GameObject& associated)
    :   Component(associated)
{};

void PlayerController::Start(){};
void PlayerController::Render(){};

void PlayerController::Update(float dt){
    InputManager& input = InputManager::GetInstance();

    Character* character = associated.GetComponent<Character>();
    if (character == nullptr) return;

    float dx = 0, dy = 0;
    if (input.IsKeyDown(SDLK_w)) dy -= 1;
    if (input.IsKeyDown(SDLK_s)) dy += 1;
    if (input.IsKeyDown(SDLK_a)) dx -= 1;
    if (input.IsKeyDown(SDLK_d)) dx += 1;

    if (dx != 0 || dy != 0) {
        character->Issue(Character::Command(Character::Command::MOVE, dx, dy));
    }

    if (input.MousePress(SDL_BUTTON_LEFT)) {
        float mx = input.GetMouseX() + Camera::pos.x;
        float my = input.GetMouseY() + Camera::pos.y;
        character->Issue(Character::Command(Character::Command::SHOOT, mx, my));
    }
};