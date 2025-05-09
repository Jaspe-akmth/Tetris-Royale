#pragma once
#include "classicGame.hpp"

/**
 * @class DuelGame
 * @brief Represents a duel game mode, inheriting from the `ClassicGame` class.
 * 
 * This class provides functionality specific to the duel game mode.
 */
class DuelGame : public ClassicGame {
    public:
        /**
         * @brief Constructs a DuelGame object.
         */
        DuelGame();

        /**
         * @brief Destructor for the DuelGame class.
         */
        ~DuelGame();
};
