#include "../include/resourceManager.hpp"

ResourceManager::ResourceManager(){
    std::string dir;
    //Font Loading
    dir = "res/fonts/";
    loadFont("default", dir + "Wallpoet-Regular.ttf");
    loadFont("Inversion", dir + "Codystar-Regular.ttf");
    loadFont("statusPanel", dir + "PressStart2P-Regular.ttf");

    //Texture Loading
    dir = "res/icons/";
    loadTexture("notFound", dir + "icons8-404-60.png");
    loadTexture("brain", dir + "icons8-brain-48.png");
    loadTexture("skull", dir + "icons8-skull-26.png");
    loadTexture("timer", dir + "icons8-stopwatch-48.png");
    loadTexture("status", dir + "icons8-notebook-48.png");

    //Sound Loading
    dir = "res/sounds/";
    loadSound("right", dir + "right.wav");
    loadSound("wrong", dir + "wrong.wav");
    loadSound("thunder", dir + "thunder-245174.wav");

    //Music Loading
    dir = "res/musics/";
    loadMusic("menu", dir + "menu-intro.wav");
    musicMap["menu"]->setLoop(true);
    loadMusic("in-game", dir + "tetris-theme-korobeiniki.wav");
    musicMap["in-game"]->setLoop(true);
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

const sf::Texture& ResourceManager::getTexture(const std::string& nameOfTexture) const{
    if(textureMap.find(nameOfTexture) != textureMap.end())
        return textureMap.at(nameOfTexture);
    else
        return textureMap.at("NotFound");
}

void ResourceManager::playSound(const std::string& soundName){
    if(soundMap.find(soundName) != soundMap.end())
        soundMap[soundName].sound.play();
    else
        soundMap["wrong"].sound.play();
}


void ResourceManager::playMusic(const std::string& musicName){
    if(musicMap.find(musicName) != musicMap.end())
        musicMap[musicName]->play();
}

void ResourceManager::stopMusic(){
    for(auto& [_, music]:musicMap)
        music->stop();
}

void ResourceManager::stopMusic(const std::string& musicName){
    if(musicMap.find(musicName) != musicMap.end())
        musicMap[musicName]->stop();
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

void ResourceManager::loadMusic(const std::string& name, const std::string& file){
    std::unique_ptr<sf::Music> music = std::make_unique<sf::Music>();

    if(!music->openFromFile(file))
        std::cerr << "Error loading music:\n" << file << std::endl;
    else {
        musicMap[name] = std::move(music);
        std::cout << "Music sucessfully loaded:\n" << file << std::endl;
    }
}

void ResourceManager::loadTexture(const std::string& name, const std::string& file){
    sf::Texture texture;
    if (!texture.loadFromFile(file)) 
        std::cerr << "Error loading texture:\n" << file << std::endl;
    else{
        textureMap[name] = std::move(texture);
        std::cout << "Texture sucessfully loaded:\n" << file << std::endl;
    }
}
