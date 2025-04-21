#pragma once
#include <string>
#include <iostream>
#include <map>
#include "SFML/Graphics.hpp"
// #include "SFML/Audio.hpp"


class ResourceManager{
    private:
        std::map<std::string, sf::Font> fontMap;
        ResourceManager();
    public:
        ~ResourceManager();

        static ResourceManager& getInstance();

        const sf::Font& getFont(const std::string& nameOfFont) const;
};
