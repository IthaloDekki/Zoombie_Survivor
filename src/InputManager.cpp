#define LEFT_ARROW_KEY SDLK_LEFT
#define RIGHT_ARROW_KEY SDLK_RIGHT
#define UP_ARROW_KEY SDLK_UP
#define DOWN_ARROW_KEY SDLK_DOWN
#define ESCAPE_KEY SDLK_ESCAPE
#define LEFT_MOUSE_BUTTON SDL_BUTTON_LEFT

#include "InputManager.h"
#include <SDL2/SDL_mouse.h>
#include <SDL2/SDL_events.h>

InputManager& InputManager::GetInstance(){
    static InputManager inputManager;
    return inputManager;
};

InputManager::~InputManager() {
}

InputManager::InputManager()
    :   quitRequested(false),
        updateCounter(0),
        mouseX(0),
        mouseY(0)
{
    for (int i = 0; i < 6; i++){
        mouseState[i] = false;
        mouseUpdate[i] = 0;
    };
};

void InputManager::Update(){

    updateCounter++;
    SDL_GetMouseState(&mouseX, &mouseY);
    quitRequested = false;

    SDL_Event event;

    while(SDL_PollEvent(&event)){
        switch (event.type){
            case SDL_QUIT:
                quitRequested = true;
                break;
            case SDL_KEYDOWN:
            {
                if (event.key.repeat == 0) {
                    int key = event.key.keysym.sym;

                    keyState[key] = true;
                    keyUpdate[key] = updateCounter;
                };
                break;
            }
            case SDL_KEYUP:
            {
                int key = event.key.keysym.sym;

                keyState[key] = false;
                keyUpdate[key] = updateCounter;

                break;
            }
            case SDL_MOUSEBUTTONDOWN:
                mouseState[event.button.button] = true;
                mouseUpdate[event.button.button] = updateCounter;
                break;
            case SDL_MOUSEBUTTONUP:
                mouseState[event.button.button] = false;
                mouseUpdate[event.button.button] = updateCounter;
                break;
        };
    };
};

bool InputManager::KeyPress(int key){
    return keyState[key] && keyUpdate[key] == updateCounter;
};

bool InputManager::KeyRelease(int key){
    return !keyState[key] && keyUpdate[key] == updateCounter;
};

bool InputManager::IsKeyDown(int key){
    return keyState[key];
};

bool InputManager::MousePress(int button){
    return mouseState[button] && mouseUpdate[button] == updateCounter;
};

bool InputManager::MouseRelease(int button){
    return !mouseState[button] && mouseUpdate[button] == updateCounter;
};

bool InputManager::IsMouseDown(int button){
    return mouseState[button];
};



int InputManager::GetMouseX(){
    return mouseX;
};

int InputManager::GetMouseY(){
    return mouseY;
};

bool InputManager::QuitRequested(){
    return quitRequested;
};