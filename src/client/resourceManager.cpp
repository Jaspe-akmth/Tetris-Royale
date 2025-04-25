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
