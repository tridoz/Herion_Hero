//
// Created by david on 21/11/2025.
//

#include <utility>

#include "../hpp/Button.hpp"
#include "HerionDataStructureException.hpp"
#include "HerionFileException.hpp"

Button::Button() {
    this->state = State::UNACTIVE;
}

auto Button::GetInteractionRect() -> SDL_FRect* {
    return &interaction_rect;
}

auto Button::SetInteractionRect(const SDL_FRect& rect) -> void {
    this->interaction_rect = rect;
}

auto Button::SetOnClick(std::function<void()> action) -> void {
    this->OnClick = std::move(action);
}

auto Button::SetOnClickReturn(std::function<std::string()> action) -> void {
    this->OnClickReturn = std::move(action);
}

auto Button::Click() const -> void {

    if (OnClick) {
        OnClick();
    }
}

auto Button::ClickReturn() const -> std::string {
    if (OnClickReturn) {
        return OnClickReturn();
    }
    return {};
}

auto Button::SetRenderables(std::vector<Renderable*> r) -> void {
    this->renderable = std::move(r);
}

auto Button::addRenderables(State state, std::vector<Renderable*> r) -> void {
    this->renderables[state] = std::move(r);
}

auto Button::Draw(SDL_Renderer* renderer) const -> void {

    switch (this->state) {
    case State::UNACTIVE:
        for (Renderable* r : renderable) {
            SDL_SetTextureColorMod(r->GetTexture()->GetTexture(), 255, 255, 255);
            SDL_SetTextureBlendMode(r->GetTexture()->GetTexture(), SDL_BLENDMODE_BLEND);
            SDL_RenderTexture(renderer, r->GetTexture()->GetTexture(), nullptr, r->GetRect());
        }
        break;

    case State::FOCUSED:
        for (Renderable* r : renderable) {
            SDL_SetTextureColorMod(r->GetTexture()->GetTexture(), 255, 0, 255);
            SDL_SetTextureBlendMode(r->GetTexture()->GetTexture(), SDL_BLENDMODE_BLEND);
            SDL_RenderTexture(renderer, r->GetTexture()->GetTexture(), nullptr, r->GetRect());
        }
        break;
    }

    // for (int i = 0; i < this->renderables.at(this->state).size(); i++) {

    //     if (!renderables.contains(this->state)) {
    //         THROW_DATASTRUCTURE_NULL("renderables.at(this->state)");
    //     }

    //     if (!renderables.at(this->state)[i]) {
    //         THROW_DATASTRUCTURE_NULL("renderables.at(this->state)[i]");
    //     }

    //     if (!renderables.at(this->state)[i]->GetTexture()) {
    //         THROW_DATASTRUCTURE_NULL("renderables.at(this->state)[i]->GetTexture()");
    //     }

    //     if (!renderables.at(this->state)[i]->GetTexture()->GetTexture()) {
    //         THROW_DATASTRUCTURE_NULL("renderables.at(this->state)[i]->GetTexture()->GetTexture()");
    //     }

    //     if (!renderables.at(this->state)[i]->GetRect()) {
    //         THROW_DATASTRUCTURE_NULL("renderables.at(this->state)[i]->GetRect()");
    //     }

    //     SDL_SetTextureBlendMode(renderables.at(this->state)[i]->GetTexture()->GetTexture(), SDL_BLENDMODE_BLEND);

    //     SDL_RenderTexture(
    //         renderer,
    //         renderables.at(this->state)[i]->GetTexture()->GetTexture(),
    //         nullptr,
    //         renderables.at(this->state)[i]->GetRect()
    //     );
    // }
}

auto Button::DrawWithOffset(SDL_Renderer* renderer, const float offset_y, const float offset_x) const -> void {

    switch (this->state) {
    case State::UNACTIVE:
        for (Renderable* r : renderable) {
            SDL_SetTextureColorMod(r->GetTexture()->GetTexture(), 255, 255, 255);
            SDL_SetTextureBlendMode(r->GetTexture()->GetTexture(), SDL_BLENDMODE_BLEND);
            SDL_RenderTexture(renderer, r->GetTexture()->GetTexture(), nullptr, r->GetRect());
        }
        break;

    case State::FOCUSED:
        for (Renderable* r : renderable) {
            SDL_SetTextureColorMod(r->GetTexture()->GetTexture(), 255, 0, 255);
            SDL_SetTextureBlendMode(r->GetTexture()->GetTexture(), SDL_BLENDMODE_BLEND);

            SDL_FRect rect = *r->GetRect();
            rect.x += offset_x;
            rect.y += offset_y;

            SDL_RenderTexture(renderer, r->GetTexture()->GetTexture(), nullptr, &rect);
        }
        break;
    }

    // for (int i = 0; i < this->renderable.size(); i++) {

    //     if (!this->renderable[i]) {
    //         THROW_DATASTRUCTURE_NULL("this->renderable[i]");
    //     }

    //     Texture* texture = this->renderable[i]->GetTexture();
    //     SDL_FRect rect = *this->renderable[i]->GetRect();

    //     if (!texture) {
    //         THROW_DATASTRUCTURE_NULL("this->renderable[i]->GetTexture()");
    //     }

    //     if (!texture->GetTexture()) {
    //         THROW_DATASTRUCTURE_NULL("this->renderable[i]->GetTexture()->GetTexture()");
    //     }

    //     rect.x += offset_x;
    //     rect.y += offset_y;

    //     if (rect.y >= 0 && rect.y <= 300) {
    //         SDL_SetTextureBlendMode(texture->GetTexture(), SDL_BLENDMODE_BLEND);
    //         SDL_RenderTexture(renderer, texture->GetTexture(), nullptr, &rect);
    //     }
    // }
}

auto Button::SetText(const std::string& text_to_set) -> void {
    this->text = text_to_set;
}

auto Button::GetText() const -> std::string {
    return text;
}

auto Button::GetRects() -> std::vector<SDL_FRect> {
    std::vector<SDL_FRect> rects;
    rects.reserve(renderable.size());

    for (auto ren : renderable) {
        rects.emplace_back(*ren->GetRect());
    }

    return rects;
}
