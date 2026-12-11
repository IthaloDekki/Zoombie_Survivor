#include "Sprite.h"
#include "Game.h"
#include "Resources.h"
#include "Camera.h"

Sprite::Sprite()
    :   texture(nullptr), frameCountW(1), frameCountH(1),
        cameraFollower(false), cameraFactor(1.0f), flip(SDL_FLIP_NONE), scale(1, 1)
{};

Sprite::Sprite(string file, int frameCountW, int frameCountH)
    :  texture(nullptr), frameCountW(frameCountW), frameCountH(frameCountH),
        cameraFollower(false), cameraFactor(1.0f), flip(SDL_FLIP_NONE), scale(1, 1)
{
    Open(file);
};

Sprite::~Sprite() {
};

void Sprite::SetFrame(int frame){
    int frameWidth = width / frameCountW;
    int frameHeight = height / frameCountH;

    int col = frame % frameCountW;
    int row = frame / frameCountW ;
    
    int x = col * frameWidth;
    int y = row * frameHeight;

    if (x + frameWidth <= width && y + frameHeight <= height) {
        SetClip(x, y, frameWidth, frameHeight);
    }
};

void Sprite::SetFrameCount(int frameCountW, int frameCountH){
    this->frameCountW = frameCountW;
    this->frameCountH = frameCountH;
};

void Sprite::Open(string file) {
    texture = Resources::GetImage(file);

    if (texture == nullptr)
    {
        throw std::runtime_error(IMG_GetError());
    }

    if (SDL_QueryTexture(
            texture,
            nullptr,
            nullptr,
            &width,
            &height) != 0)
    {
        throw std::runtime_error(SDL_GetError());
    }

    SetClip(0, 0, width, height);

};

void Sprite::SetClip(int x, int y, int w, int h) {
    clipRect.x = x;
    clipRect.y = y;
    clipRect.w = w;
    clipRect.h = h;
};

void Sprite::Render(int x, int y, int w, int h, float angle) {

    SDL_Rect dstrect = {
        x,
        y,
        static_cast<int>(clipRect.w * scale.x),
        static_cast<int>(clipRect.h * scale.y)
    };

    if (!cameraFollower)
    {
        dstrect.x -= static_cast<int>(Camera::pos.x * cameraFactor);
        dstrect.y -= static_cast<int>(Camera::pos.y * cameraFactor);
    }

    int result = SDL_RenderCopyEx(Game::GetInstance().GetRenderer(),
                                  texture, &clipRect, &dstrect,
                                  angle, nullptr, flip);
    if (result != 0) {
        throw std::runtime_error(SDL_GetError());
    }
};

int Sprite::GetWidth()  { return (width  / frameCountW) * scale.x; }

int Sprite::GetHeight() { return (height / frameCountH) * scale.y; }


bool Sprite::IsOpen() {
    if (texture != nullptr) {
        return true;
    }else {
        return false;
    }
};

void Sprite::SetCameraFollower(bool cameraFollower){
    this->cameraFollower = cameraFollower;
};

void Sprite::SetCameraFactor(float factor){
    cameraFactor = factor;
};

void Sprite::SetScale(float scaleX, float scaleY) {
    if (scaleX != 0) scale.x = scaleX; 
    if (scaleY != 0) scale.y = scaleY;
}

Vec2 Sprite::GetScale() { return scale; }
void Sprite::SetFlip(SDL_RendererFlip f) { flip = f; }
