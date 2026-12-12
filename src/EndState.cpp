#include "EndState.h"
#include "Camera.h"
#include "Game.h"
#include "GameData.h"
#include "GameObject.h"
#include "InputManager.h"
#include "SpriteRenderer.h"
#include "Text.h"
#include "TitleState.h"

EndState::EndState() {}

EndState::~EndState() {
    backgroundMusic.Stop(0);
    objectArray.clear();
}

void EndState::LoadAssets() {
    Camera::pos.x = 0;
    Camera::pos.y = 0;

    bool won = GameData::playerVictory;

    GameObject* bg = new GameObject();
    SpriteRenderer* sr = new SpriteRenderer(
        *bg, won ? "resources/img/Win.png" : "resources/img/Lose.png");
    bg->AddComponent(sr);
    sr->SetCameraFollower(true);
    AddObject(bg);

    backgroundMusic.Open(won ? "resources/audio/endStateWin.ogg"
                             : "resources/audio/endStateLose.ogg");

    GameObject* textGO = new GameObject();
    textGO->AddComponent(new Text(*textGO, "resources/font/neodgm.ttf", 32,
        Text::BLENDED, "Pressione ESPAÇO para jogar de novo ou ESC para sair",
        SDL_Color{255, 255, 255, 255}));

    int w, h;
    SDL_GetRendererOutputSize(Game::GetInstance().GetRenderer(), &w, &h);
    textGO->box.x = (w - textGO->box.w) / 2;
    textGO->box.y = h - 80;
    AddObject(textGO);
}

void EndState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested() || input.KeyPress(SDLK_ESCAPE)) {
        quitRequested = true;
    }

    if (input.KeyPress(SDLK_SPACE)) {
        popRequested = true;
        Game::GetInstance().Push(new TitleState());
    }

    UpdateArray(dt);
}

void EndState::Render() {
    RenderArray();
}

void EndState::Start() {
    LoadAssets();
    StartArray();
    backgroundMusic.Play();
}

void EndState::Pause() {}
void EndState::Resume() {}