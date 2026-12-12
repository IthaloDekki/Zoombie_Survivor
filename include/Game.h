#pragma once
#include <SDL2/SDL.h>
#include <iostream>
#include <stack>
#include <memory>
#include "State.h"

using namespace std;

class Game
{
    string title;
    int width;
    int height;

    private:
        static Game* instance;
        SDL_Window* window;
        SDL_Renderer* renderer;
        State* storedState;
        std::stack<std::unique_ptr<State>> stateStack;

        int frameStart;
        float dt;
        void CalculateDeltaTime();

        Game(string title, int width, int height);

    public:
        ~Game();
        void Run();
        SDL_Renderer* GetRenderer();
        State& GetCurrentState();
        void Push(State* state);
        static Game& GetInstance();
        float GetDeltaTime();
};