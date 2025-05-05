#include "../include/resourceManager.hpp"

ResourceManager::ResourceManager(){
    //Font Loading
    loadFont("default", "res/fonts/Wallpoet-Regular.ttf");
    loadFont("Inversion", "res/fonts/Codystar-Regular.ttf");
    loadFont("statusPanel", "res/fonts/PressStart2P-Regular.ttf");

    //Texture Loading

    //Sound Loading
    loadSound("right", "res/sounds/right.wav");
    loadSound("wrong", "res/sounds/wrong.wav");
    loadSound("thunder", "res/sounds/thunder-245174.wav");

    //Music Loading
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
    if(soundMap.find(soundName) != soundMap.end())
        soundMap[soundName].sound.play();
    else
        soundMap["wrong"].sound.play();
}

void ResourceManager::loadSound(const std::string& name, const std::string& file){
    SoundResource sound;
    if (!sound.buffer.loadFromFile(file)){
        std::cerr << "Error loading sound:\n" << file << std::endl;
    } 
    else {
        soundMap[name] = std::move(sound);
        soundMap[name].sound.setBuffer(soundMap[name].buffer);
        std::cout << "Sound successfully loaded:\n" << file << std::endl;
    }
}

void ResourceManager::loadFont(const std::string& name, const std::string& file){
    sf::Font font;
    if (!font.loadFromFile(file)){
        std::cerr << "Error loading font:\n" << file << std::endl;
    } 
    else {
        fontMap[name] = std::move(font);
        std::cout << "Font sucessfully loaded:\n" << file << std::endl;
    }
}
