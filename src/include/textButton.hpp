#pragma once
#include <SFML/Graphics.hpp>
#include "button.hpp"
#include "resourceManager.hpp"
#include <string>
#include <thread>
#include <chrono>

enum class Alignment{
    Left,
    Center
};

struct TextButtonConfig{
    ButtonConfig baseConfig;
    std::string string = "TEXT BUTTON";
    const sf::Font* font = &ResourceManager::getInstance().getFont("default");
    sf::Color stringColor = sf::Color::Black;
    Alignment alignment = Alignment::Center;
};

class TextButton: public Button{
    public:
        TextButton(const TextButtonConfig& config);
        ~TextButton();

        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
        void updateStringPosition(); 


        //Getter
        std::string getString() const;
        sf::Color getStringColor() const;
        Alignment getAlignment() const;

        //Setter
        void setString(const std::string& newString);
        void setStringColor(const sf::Color& newColor);
        void setPosition(const sf::Vector2f& newPosition) override;
        void setAlignment(const Alignment& newAlignment);
        static void showTemporaryMessage(sf::RenderWindow& window, const std::string& message, const sf::Font& font, sf::Color color = sf::Color::White, int durationMs = 1500);


private:
        sf::Text text;
        Alignment alignment;
};

