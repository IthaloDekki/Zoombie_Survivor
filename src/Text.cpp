#include "Text.h"
#include "Camera.h"
#include "Game.h"
#include "GameObject.h"
#include "Resources.h"
#include <iostream>

Text::Text(GameObject& associated, const std::string& fontFile, int fontSize,
           TextStyle style, const std::string& text, SDL_Color color,
           float blinkInterval)
    : Component(associated),
      font(nullptr),
      texture(nullptr),
      text(text),
      style(style),
      fontFile(fontFile),
      fontSize(fontSize),
      color(color),
      blinkInterval(blinkInterval),
      elapsed(0),
      visible(true) {
    RemakeTexture();
}

Text::~Text() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
    }
}

void Text::Update(float dt) {
    if (blinkInterval <= 0) return;

    elapsed += dt;
    if (elapsed >= blinkInterval) {
        elapsed = 0;
        visible = !visible;
    }
}

void Text::Render() {
    if (texture == nullptr || !visible) return;

    SDL_Rect clipRect = {
        0, 0,
        static_cast<int>(associated.box.w),
        static_cast<int>(associated.box.h)
    };
    SDL_Rect dstRect = {
        static_cast<int>(associated.box.x - Camera::pos.x),
        static_cast<int>(associated.box.y - Camera::pos.y),
        clipRect.w,
        clipRect.h
    };

    SDL_RenderCopyEx(Game::GetInstance().GetRenderer(), texture, &clipRect,
                     &dstRect, associated.angleDeg, nullptr, SDL_FLIP_NONE);
}

void Text::SetText(const std::string& newText) {
    text = newText;
    RemakeTexture();
}

void Text::SetColor(SDL_Color newColor) {
    color = newColor;
    RemakeTexture();
}

void Text::SetStyle(TextStyle newStyle) {
    style = newStyle;
    RemakeTexture();
}

void Text::SetFontFile(const std::string& newFontFile) {
    fontFile = newFontFile;
    RemakeTexture();
}

void Text::SetFontSize(int newFontSize) {
    fontSize = newFontSize;
    RemakeTexture();
}

void Text::RemakeTexture() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    font = Resources::GetFont(fontFile, fontSize);
    if (font == nullptr || text.empty()) return;

    // Versoes UTF8 para que acentos e cedilha aparecam corretamente
    SDL_Surface* surface = nullptr;
    switch (style) {
        case SOLID:
            surface = TTF_RenderUTF8_Solid(font, text.c_str(), color);
            break;
        case SHADED:
            surface = TTF_RenderUTF8_Shaded(font, text.c_str(), color,
                                            SDL_Color{0, 0, 0, 255});
            break;
        case BLENDED:
            surface = TTF_RenderUTF8_Blended(font, text.c_str(), color);
            break;
    }

    if (surface == nullptr) {
        std::cerr << "Erro ao renderizar texto: " << TTF_GetError() << "\n";
        return;
    }

    texture = SDL_CreateTextureFromSurface(Game::GetInstance().GetRenderer(), surface);
    if (texture != nullptr) {
        associated.box.w = surface->w;
        associated.box.h = surface->h;
    }
    SDL_FreeSurface(surface);
}