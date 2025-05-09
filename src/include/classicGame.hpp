#pragma once
#include "game.hpp"
#include <SFML/Network.hpp>
#include <typeinfo>

/**
 * @class ClassicGame
 * @brief Represents a classic game mode, inheriting from the base `Game` class.
 * 
 * This class implements the functionality specific to the classic game mode.
 */
class ClassicGame: public Game {
    public:
        /**
         * @brief Executes a specific power in the classic game mode.
         * 
         * This function overrides the base class method to provide the implementation
         * for executing a power based on its type in the classic game.
         * 
         * @param type The type of power to execute.
         */
        void executePower(Power type) override;
};
