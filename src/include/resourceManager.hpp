#pragma once
#include <string>
#include <iostream>
#include <map>
#include <memory>
#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"

/**
 * @struct SoundResource
 * @brief Represents a sound resource containing a sound buffer and a sound object.
 */
struct SoundResource {
    sf::SoundBuffer buffer; /**< The sound buffer for storing audio data. */
    sf::Sound sound; /**< The sound object for playing the audio. */
};

/**
 * @class ResourceManager
 * @brief Manages resources such as fonts, textures, sounds, and music.
 * 
 * This class provides functionality for loading, accessing, and managing various resources
 * used in the application, such as fonts, textures, sounds, and music.
 */
class ResourceManager {
    private:
        std::map<std::string, sf::Font> fontMap; /**< A map of font resources. */
        std::map<std::string, SoundResource> soundMap; /**< A map of sound resources. */
        std::map<std::string, std::unique_ptr<sf::Music>> musicMap; /**< A map of music resources. */
        std::map<std::string, sf::Texture> textureMap; /**< A map of texture resources. */

        /**
         * @brief Private constructor for the singleton pattern.
         */
        ResourceManager();

    public:
        /**
         * @brief Destructor for the ResourceManager class.
         */
        ~ResourceManager();

        /**
         * @brief Gets the singleton instance of the ResourceManager.
         * 
         * @return A reference to the singleton instance.
         */
        static ResourceManager& getInstance();

        /**
         * @brief Gets a font resource by name.
         * 
         * @param nameOfFont The name of the font resource.
         * @return A reference to the requested font.
         */
        const sf::Font& getFont(const std::string& nameOfFont) const;

        /**
         * @brief Gets a texture resource by name.
         * 
         * @param nameOfTexture The name of the texture resource.
         * @return A reference to the requested texture.
         */
        const sf::Texture& getTexture(const std::string& nameOfTexture) const;

        /**
         * @brief Plays a sound resource by name.
         * 
         * @param soundName The name of the sound resource.
         */
        void playSound(const std::string& soundName);

        /**
         * @brief Plays a music resource by name.
         * 
         * @param musicName The name of the music resource.
         */
        void playMusic(const std::string& musicName);

        /**
         * @brief Stops all currently playing music.
         */
        void stopMusic();

        /**
         * @brief Stops a specific music resource by name.
         * 
         * @param musicName The name of the music resource to stop.
         */
        void stopMusic(const std::string& musicName);

        /**
         * @brief Loads a sound resource from a file.
         * 
         * @param name The name to associate with the sound resource.
         * @param file The file path of the sound resource.
         */
        void loadSound(const std::string& name, const std::string& file);

        /**
         * @brief Loads a font resource from a file.
         * 
         * @param name The name to associate with the font resource.
         * @param file The file path of the font resource.
         */
        void loadFont(const std::string& name, const std::string& file);

        /**
         * @brief Loads a texture resource from a file.
         * 
         * @param name The name to associate with the texture resource.
         * @param file The file path of the texture resource.
         */
        void loadTexture(const std::string& name, const std::string& file);

        /**
         * @brief Loads a music resource from a file.
         * 
         * @param name The name to associate with the music resource.
         * @param file The file path of the music resource.
         */
        void loadMusic(const std::string& name, const std::string& file);
};
