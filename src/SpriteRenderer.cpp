#include "SpriteRenderer.h"
#include "GameObject.h"


SpriteRenderer::SpriteRenderer(GameObject& associated)
    : Component(associated), sprite()
{}

SpriteRenderer::SpriteRenderer(GameObject& associated, string file, int frameCountW, int frameCountH)
    : Component(associated), sprite(file, frameCountW, frameCountH)
{
    associated.box.w = sprite.GetWidth();
    associated.box.h = sprite.GetHeight();
    SetFrame(0);
}

void SpriteRenderer::Open(string file) {
    sprite.Open(file);
    associated.box.w = sprite.GetWidth();
    associated.box.h = sprite.GetHeight();
}

void SpriteRenderer::SetFrameCount(int frameCountW, int frameCountH) {
    sprite.SetFrameCount(frameCountW, frameCountH);
}

void SpriteRenderer::SetFrame(int frame, SDL_RendererFlip flip) {
    sprite.SetFrame(frame);
    sprite.SetFlip(flip);                 
}

void SpriteRenderer::SetScale(float scaleX, float scaleY) {   
    // guarda o centro antes da mudança
    float cx = associated.box.x + associated.box.w / 2.0f;
    float cy = associated.box.y + associated.box.h / 2.0f;

    sprite.SetScale(scaleX, scaleY);

    // box com o tamanho escalado
    associated.box.w = sprite.GetWidth();
    associated.box.h = sprite.GetHeight();

    // devolve o centro ao lugar de antes
    associated.box.x = cx - associated.box.w / 2.0f;
    associated.box.y = cy - associated.box.h / 2.0f;
}

void SpriteRenderer::Update(float dt) {}

void SpriteRenderer::Render() {
    sprite.Render(
        associated.box.x,
        associated.box.y,
        associated.box.w,
        associated.box.h,
        associated.angleDeg               
    );
}

void SpriteRenderer::SetCameraFollower(bool cameraFollower)
{
    sprite.SetCameraFollower(cameraFollower);
}