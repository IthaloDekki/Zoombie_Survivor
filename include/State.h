#pragma once
#include "Music.h"
#include "GameObject.h"
#include <vector>
#include <memory>
using namespace std;

class State 
{
    public:
        State();
        ~State();
        bool QuitRequested();
        void LoadAssets();
        void Update(float dt);
        void Render();
        
        void Start();
        weak_ptr<GameObject> AddObject(GameObject* go);
        weak_ptr<GameObject> GetObjectPtr(GameObject* go);

    private:
        Music music;
        bool quitRequested;
        bool started;
        std::vector<std::shared_ptr<GameObject>> objectArray;

};
