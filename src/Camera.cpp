#include "Camera.h"
#include "Game.h"
#include "InputManager.h"

Vec2 Camera::pos;
Vec2 Camera::speed;
GameObject* Camera::focus = nullptr;

void Camera::Follow(GameObject* newFocus){
    focus = newFocus;
};

void Camera::Unfollow(){
    focus = nullptr;
};

void Camera::Update(float dt){

    if (InputManager::GetInstance().IsKeyDown(SDLK_RIGHT))
    {
        std::cout << "Seta direita detectada\n";
    }
    if (focus != nullptr) {

        int screenWidth;
        int screenHeight;

        SDL_GetRendererOutputSize(
            Game::GetInstance().GetRenderer(),
            &screenWidth,
            &screenHeight
        );

        pos.x = focus->box.x + focus->box.w / 2.0f
                - screenWidth / 2.0f;

        pos.y = focus->box.y + focus->box.h / 2.0f
                - screenHeight / 2.0f;
    }else {
        speed.x = 0;
        speed.y = 0;

        InputManager& input = InputManager::GetInstance();

        if (input.IsKeyDown(SDLK_LEFT))
            speed.x = -200;

        if (input.IsKeyDown(SDLK_RIGHT))
            speed.x = 200;

        if (input.IsKeyDown(SDLK_UP))
            speed.y = -200;

        if (input.IsKeyDown(SDLK_DOWN))
            speed.y = 200;

        pos.x += speed.x * dt;
        pos.y += speed.y * dt;
    };
};