#include "../include/resourceManager.hpp"

ResourceManager::ResourceManager(){
    sf::Font font;

    if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")){
        std::cerr << "Error loading font!" << std::endl;
    } 
    else {
        fontMap["default"] = std::move(font);
    }

    //We can reuse font for loading other font;

    SoundResource rightSound;
    rightSound.loadFromFile("src/resources/sounds/right.wav");
    soundMap["right"] = rightSound;

    SoundResource wrongSound;
    wrongSound.loadFromFile("src/resources/sounds/wrong.wav");
    soundMap["wrong"] = wrongSound;
}

ResourceManager::~ResourceManager(){}

ResourceManager& ResourceManager::getInstance(){
    static ResourceManager instance;
    return instance;
}

const sf::Font& ResourceManager::getFont(const std::string& nameOfFont) const{
    if(fontMap.find(nameOfFont) != fontMap.end())
        return fontMap.at(nameOfFont);
    else
        return fontMap.at("default"); 
}

void ResourceManager::playSound(const std::string& soundName){
    soundMap[soundName].play();
}
