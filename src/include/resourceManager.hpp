#pragma once
#include <string>
#include <iostream>
#include <map>
#include <memory>
#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"

struct SoundResource{
    sf::SoundBuffer buffer;
    sf::Sound sound;
};

class ResourceManager{
    private:
        std::map<std::string, sf::Font> fontMap;
        std::map<std::string, SoundResource> soundMap;
        std::map<std::string, std::unique_ptr<sf::Music>> musicMap;
        std::map<std::string, sf::Texture> textureMap;

        ResourceManager();
    public:
        ~ResourceManager();

        static ResourceManager& getInstance();

        const sf::Font& getFont(const std::string& nameOfFont) const;
        const sf::Texture& getTexture(const std::string& nameOfTexture) const;
        void playSound(const std::string& soundName);
        void playMusic(const std::string& musicName);
        void stopMusic();
        void stopMusic(const std::string& musicName);

        void loadSound(const std::string& name, const std::string& file);
        void loadFont(const std::string& name, const std::string& file);
        void loadTexture(const std::string& name, const std::string& file);
        void loadMusic(const std::string& name, const std::string& file);
};
