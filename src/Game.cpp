#include "Game.h"
#include "Resources.h"
#include "InputManager.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <cstdlib>
#include <ctime>
#include <SDL2/SDL_ttf.h>


Game* Game::instance = nullptr;

Game::Game(string title, int width, int height)
    :   
        storedState(nullptr),
        frameStart(0),
        dt(0.0f)
{
    if(instance != nullptr){
        throw std::runtime_error("Game instance already exists");
    };

    instance = this;

    srand(time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0)
    {
        throw std::runtime_error(SDL_GetError());
    }

    if (IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG | IMG_INIT_TIF) !=
        (IMG_INIT_JPG | IMG_INIT_PNG | IMG_INIT_TIF))
    {
        throw std::runtime_error(IMG_GetError());
    }

    if (Mix_Init(MIX_INIT_OGG) != MIX_INIT_OGG)
    {
        throw std::runtime_error(Mix_GetError());
    }

    if (Mix_OpenAudio(
            MIX_DEFAULT_FREQUENCY,
            MIX_DEFAULT_FORMAT,
            MIX_DEFAULT_CHANNELS,
            1024) != 0)
    {
        throw std::runtime_error(Mix_GetError());
    }

    if (TTF_Init() != 0) {
        SDL_Log("TTF_Init: %s", TTF_GetError());
        exit(1);
    }

    Mix_AllocateChannels(32);

    window = SDL_CreateWindow(
        title.c_str(),
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        0
    );

    if (window == nullptr)
    {
        throw std::runtime_error(SDL_GetError());
    }

    renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    if (renderer == nullptr)
    {
        throw std::runtime_error(SDL_GetError());
    }
};

Game::~Game(){
    if (storedState != nullptr) {
        delete storedState;
    }

    while (!stateStack.empty()) {
        stateStack.pop();
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    Mix_CloseAudio();
    Mix_Quit();
    IMG_Quit();
    TTF_Quit();
    SDL_Quit();
};
State& Game::GetCurrentState(){
    return *stateStack.top();
}

void Game::Push(State* state){
    storedState = state;
}

SDL_Renderer* Game::GetRenderer(){
    return renderer;
};

void Game::Run(){
    if (storedState == nullptr) {
        return;
    }

    stateStack.emplace(storedState);
    storedState = nullptr;
    stateStack.top()->Start();

    while (!stateStack.empty() && !stateStack.top()->QuitRequested()) {

        if (stateStack.top()->PopRequested()) {
            stateStack.pop();
            if (!stateStack.empty()) {
                stateStack.top()->Resume();
            }
        }

        if (storedState != nullptr) {
            if (!stateStack.empty()) {
                stateStack.top()->Pause();
            }
            stateStack.emplace(storedState);
            storedState = nullptr;
            stateStack.top()->Start();
        }

        if (stateStack.empty()) {
            break;
        }

        CalculateDeltaTime();
        InputManager::GetInstance().Update();
        stateStack.top()->Update(GetDeltaTime());
        stateStack.top()->Render();
        SDL_RenderPresent(renderer);
        SDL_Delay(33);
    }

    while (!stateStack.empty()) {
        stateStack.pop();
    }

    Resources::ClearImages();
    Resources::ClearMusics();
    Resources::ClearSounds();
    Resources::ClearFonts();
};

Game& Game::GetInstance(){
    if(instance != nullptr){
        return *instance;
    };

    instance = new Game("Zoombie", 1024, 600);

    return *instance;

};

void Game::CalculateDeltaTime(){
    Uint32 tick = SDL_GetTicks();

    dt = (tick - frameStart) / 1000.0f;

    frameStart = tick;
};

float Game::GetDeltaTime(){
    return dt;
};