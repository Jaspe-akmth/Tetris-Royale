#pragma once
#include <string>
#include <iostream>
#include <map>
#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"

struct SoundResource{
    sf::SoundBuffer buffer;
    sf::Sound sound;

    bool loadFromFile(const std::string& filename){
        if (!buffer.loadFromFile(filename)) {
            std::cerr << "Failed to load sound: " << filename << std::endl;
            return false;
        }
        sound.setBuffer(buffer);
        return true;
    }

    void play(){
        sound.play();
    }
};

class ResourceManager{
    private:
        std::map<std::string, sf::Font> fontMap;
        std::map<std::string, SoundResource> soundMap;
        //TODO Music map
        
        ResourceManager();
    public:
        ~ResourceManager();

        static ResourceManager& getInstance();

        const sf::Font& getFont(const std::string& nameOfFont) const;
        void playSound(const std::string& soundName);
};
