//
// Created by trida on 12/10/25.
//

#include "../hpp/Text.hpp"

Text::Text() = default;

auto Text::Draw(SDL_Renderer* renderer) const -> void {

    for (int i = 0; i < this->renderable.size(); i++) {

        if (!this->renderable[i]) {
            THROW_DATASTRUCTURE_NULL("this->renderable[i]");
        }

        if (!this->renderable[i]->GetTexture()) {
            THROW_DATASTRUCTURE_NULL("this->renderable[i]->GetTexture()");
        }

        if (!this->renderable[i]->GetTexture()->GetTexture()) {
            THROW_DATASTRUCTURE_NULL("this->renderable[i]->GetTexture()->GetTexture()");
        }

        if (!this->renderable[i]->GetRect()) {
            THROW_DATASTRUCTURE_NULL("this->renderable[i]->GetRect()");
        }

        SDL_SetTextureBlendMode(renderable[i]->GetTexture()->GetTexture(), SDL_BLENDMODE_BLEND);
        SDL_SetTextureColorMod(renderable[i]->GetTexture()->GetTexture(), 255, 255, 255);
        SDL_RenderTexture(renderer, renderable[i]->GetTexture()->GetTexture(), nullptr, renderable[i]->GetRect());
    }
}

auto Text::SetRenderables(std::vector<Renderable*> r) -> void {
    this->renderable = std::move(r);
}

auto Text::DrawWithOffset(SDL_Renderer* renderer, const float offset_y, const float offset_x) const -> void {

    for (auto i : this->renderable) {

        if (!i) {
            THROW_DATASTRUCTURE_NULL("this->renderable");
        }

        Texture* texture = i->GetTexture();
        SDL_FRect rect = *i->GetRect();

        if (!texture) {
            THROW_DATASTRUCTURE_NULL("i->GetTexture()");
        }

        if (!texture->GetTexture()) {
            THROW_DATASTRUCTURE_NULL("texture->GetTexture()");
        }

        rect.x += offset_x;
        rect.y += offset_y;

        if (rect.y >= 0 && rect.y <= 600) {
            SDL_SetTextureBlendMode(texture->GetTexture(), SDL_BLENDMODE_BLEND);
            SDL_RenderTexture(renderer, texture->GetTexture(), nullptr, &rect);
        }
    }
}
