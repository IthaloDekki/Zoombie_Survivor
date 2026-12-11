#include "AIController.h"
#include "Character.h"
#include "GameObject.h"
#include <cmath>

static const float REST_COOLDOWN = 2.0f;    
static const float SHOOT_RANGE   = 150.0f;  
int AIController::npcCounter = 0;

AIController::AIController(GameObject& associated)
    : Component(associated), state(RESTING), restTimer(), destination(0, 0)
{
    npcCounter++;
};

AIController::~AIController(){
    npcCounter--;
};

void AIController::Update(float dt){
    Character* self = associated.GetComponent<Character>();

    
    if (self == nullptr || Character::player == nullptr) return;

    if (state == RESTING) {
        restTimer.Update(dt);

        if (restTimer.Get() > REST_COOLDOWN) {
            destination = Character::player->GetPosition();
            state = MOVING;
        }
    }
    else { // MOVING
        Vec2 myCenter(associated.box.x + associated.box.w / 2,
                      associated.box.y + associated.box.h / 2);
        Vec2 dir = destination - myCenter;
        float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        if (dist > SHOOT_RANGE) {
            self->Issue(Character::Command(Character::Command::MOVE, dir.x, dir.y));
        }
        else {
            Vec2 target = Character::player->GetPosition();
            self->Issue(Character::Command(Character::Command::SHOOT, target.x, target.y));
            restTimer.Restart();
            state = RESTING;
        }
    }
};

void AIController::Render() {};