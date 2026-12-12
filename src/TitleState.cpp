#include "TitleState.h"
#include "StageState.h"
#include "Game.h"
#include "InputManager.h"
#include "SpriteRenderer.h"
#include "Camera.h"
#include "Text.h"

TitleState::TitleState() {}

TitleState::~TitleState() {
    objectArray.clear();
}

void TitleState::LoadAssets() {
    
    GameObject* bg = new GameObject();
    SpriteRenderer* sr = new SpriteRenderer(*bg, "resources/img/Title.png");
    bg->AddComponent(sr);
    sr->SetCameraFollower(true);
    AddObject(bg);

    
    GameObject* textGO = new GameObject();
    textGO->AddComponent(new Text(*textGO, "resources/font/neodgm.ttf", 40,
        Text::BLENDED, "Pressione ESPAÇO para continuar",
        SDL_Color{255, 255, 255, 255}, 0.5f));

    int w, h;
    SDL_GetRendererOutputSize(Game::GetInstance().GetRenderer(), &w, &h);
    textGO->box.x = (w - textGO->box.w) / 2;
    textGO->box.y = h / 2;
    AddObject(textGO);
}

void TitleState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested() || input.KeyPress(SDLK_ESCAPE)) {
        quitRequested = true;
    }

    if (input.KeyPress(SDLK_SPACE)) {
        Game::GetInstance().Push(new StageState());
    }

    UpdateArray(dt);
}

void TitleState::Render() { RenderArray(); }

void TitleState::Start() {
    LoadAssets();
    StartArray();
}

void TitleState::Pause() {}

void TitleState::Resume() {
    Camera::pos.x = 0;
    Camera::pos.y = 0;
}