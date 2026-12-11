#pragma once
#include "Component.h"
#include "Timer.h"
#include "Vec2.h"

class AIController : public Component {
    public:
        AIController(GameObject& associated);
        ~AIController();
        void Update(float dt) override;
        void Render() override;

    private:
        enum AIState { MOVING, RESTING };

        static int npcCounter;
        AIState state;
        Timer restTimer;
        Vec2 destination;
};