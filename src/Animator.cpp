#include "Animator.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Timer.h"

Animator::Animator(GameObject& associated)
    : Component(associated),
      frameStart(0), frameEnd(0), frameTime(0),
      currentFrame(0), timeElapsed(0), current("")
{}

void Animator::Update(float dt) {
    if (frameTime <= 0) return;

    timeElapsed += dt;

    if (timeElapsed > frameTime) {
        currentFrame++;
        timeElapsed -= frameTime;

        if (currentFrame > frameEnd) {
            currentFrame = frameStart;
        }

        SpriteRenderer* sr = associated.GetComponent<SpriteRenderer>();
        if (sr != nullptr) {
            sr->SetFrame(currentFrame, animations.at(current).flip);
        }
    }
}

void Animator::Render() {}

void Animator::SetAnimation(string name) {
    if (name == current) return;

    auto it = animations.find(name);
    if (it == animations.end()) return;

    current      = name;
    frameStart   = it->second.frameStart;
    frameEnd     = it->second.frameEnd;
    frameTime    = it->second.frameTime;
    currentFrame = frameStart;
    timeElapsed  = 0;

    SpriteRenderer* sr = associated.GetComponent<SpriteRenderer>();
    if (sr != nullptr) {
        sr->SetFrame(currentFrame, it->second.flip);
    }
}

void Animator::AddAnimation(string name, Animation anim) {
    auto it = animations.find(name);
    if (it == animations.end()) {
        animations.emplace(name, anim);
    }
}