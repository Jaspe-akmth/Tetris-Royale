#pragma once

#include "SFML/Network.hpp"
#include "game.hpp"
#include "gameConst.hpp"

/**
 * @class EndlessGame
 * @brief Represents an endless game mode, inheriting from the `Game` class.
 * 
 * This class provides functionality specific to the endless game mode.
 */
class EndlessGame : public Game {
    public:
        /**
         * @brief Constructs an EndlessGame object.
         */
        EndlessGame();

        /**
         * @brief Destructor for the EndlessGame class.
         */
        ~EndlessGame();
};