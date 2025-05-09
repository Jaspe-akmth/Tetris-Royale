#pragma once
#include <SFML/Graphics.hpp>
#include "button.hpp"
#include "resourceManager.hpp"
#include <string>

struct IconButtonConfig {
    ButtonConfig baseConfig;
    std::string iconPath = "";
    sf::Vector2f iconScale = {1.f, 1.f};
};

class IconButton : public Button {
public:
    IconButton(const IconButtonConfig& config);
    ~IconButton() = default;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void setIconPosition();

    void setPosition(const sf::Vector2f& newPosition) override;

private:
    sf::Texture iconTexture;
    sf::Sprite iconSprite;
};
