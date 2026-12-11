#include "Component.h"
#include "Vec2.h"
#include "Sound.h"
#include "Timer.h"
#include "Animator.h"
#include <vector>
#include <memory>

using namespace std;

class Gun : public Component {

    public: 

        Gun(GameObject& associated, weak_ptr<GameObject> character);
        void Update(float dt);
        void Render();
        void Shoot(Vec2 target);

    private:

        Sound shotSound;
        Sound reloadSound;
        int cooldownState;
        Timer cdTimer;
        weak_ptr<GameObject>character;
        float angle;
        Animator animator;

};