#include "../include/gameGui.hpp"
#include <iostream>

GameGui::GameGui(sf::TcpSocket& gameServer, sf::RenderTarget& target,sf::RenderStates states) 
    : gameServer(gameServer), target(target), states(states), idPlayer(-1), nbPlayer(0), isPlayer(true) {}

GameGui::~GameGui() {
    gameServer.disconnect();
}
//overload Draw pour faire: target.draw(grid,states)
void GameGui::drawGrid(sf::RenderTarget& target, sf::RenderStates states, const Grid& grid, sf::Vector2f origin) {

    // Réduire la taille des carrés en ajustant les dimensions
    float reducedCellSize = cellSize * 0.8f; // Réduction à 80% de la taille originale
    sf::RectangleShape rect(sf::Vector2f(reducedCellSize - 2, reducedCellSize - 2));
    for (int y = 0; y < grid.getHeight(); ++y) {
        for (int x = 0; x < grid.getWidth(); ++x) {
            const Cell& cell = grid[y][x];
            rect.setPosition(origin.x + x * reducedCellSize, origin.y + y * reducedCellSize);
            if (!cell.getIsPiece()) {
                rect.setFillColor(sf::Color::Black);
            } else {
                rect.setFillColor(getColor(cell.getColor()));
            }
            rect.setOutlineThickness(1);

            rect.setOutlineColor(sf::Color(50, 50, 50));

            target.draw(rect, states);
        }
    }
}

void GameGui::drawGrids(std::vector<Grid> grids){
    sf::Vector2f playerOrigin(200, 50);
    sf::Vector2f adversOrigin(2200, 400);
    float adversScale = 0.4f; // Échelle des grilles adverses
    int maxGrillesPerRow = 4;
    float adversSpacing = 600.f; // Espacement horizontal des grilles adverses
    float rowSpacing = 1200.f; // Espacement ligne grilles adverses

    for (size_t i = 0; i < grids.size(); ++i) {
        if (i == 0) {
            // Grille du joueur
            drawGrid(*window, states, grids[i], playerOrigin);
        } else {
            // Grilles adverses
            if (grids.size() == 2){
                drawGrid(*window, states, grids[i], playerOrigin + sf::Vector2f(1000, 0));
            }
            else{
            sf::Transform transform;
            transform.scale(adversScale, adversScale);

            int row = (i - 1) / maxGrillesPerRow;
            int col = (i - 1) % maxGrillesPerRow;
            sf::Vector2f adversPos = adversOrigin + sf::Vector2f(col * adversSpacing, row * rowSpacing);

            transform.translate(adversPos);
            sf::RenderStates transformedStates = states;
            transformedStates.transform *= transform;

            drawGrid(*window, transformedStates, grids[i], sf::Vector2f(0, 0));
            }
        }
    }
    applyBonusInvertedControls(*window, playerOrigin, 'w'); // Exemple d'utilisation de la fonction
    


}

void GameGui::drawHUD(sf::RenderTarget& target, sf::RenderStates states, std::vector<int> scores, std::vector<int> combos) {
    for (size_t i = 0; i < scores.size(); ++i) {
        sf::Text scoreText("Score: " + std::to_string(scores[i]), font, 20);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition(10, 100 + i * 50);
        window->draw(scoreText);

        sf::Text comboText("Combo: " + std::to_string(combos[i]), font, 20);
        comboText.setFillColor(sf::Color::Cyan);
        comboText.setPosition(10, 120 + i * 50);
        window->draw(comboText);
    }
}

void GameGui::drawGameOver() {
    window->clear(sf::Color::Black);

    sf::Text gameOverText("Game Over", font, 80);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(window->getSize().x / 2.f - gameOverText.getLocalBounds().width / 2.f, window->getSize().y / 2.f - gameOverText.getLocalBounds().height / 2.f);

    window->draw(gameOverText);
    window->display();

    sf::sleep(sf::seconds(3));
}

sf::Color GameGui::getColor(const std::string& color) {

    static std::unordered_map<std::string, sf::Color> colorMap = {
        {"red", sf::Color::Red},
        {"green", sf::Color::Green},
        {"yellow", sf::Color::Yellow},
        {"blue", sf::Color::Blue},
        {"magenta", sf::Color::Magenta},
        {"cyan", sf::Color::Cyan},
        {"white", sf::Color::White},
        {"orange", sf::Color(255, 165, 0)},
        {"black", sf::Color::Black},
    };

    return colorMap[color];
}

void GameGui::sendInputToServer(char input) {
    sf::Packet packet;
    packet << "Give input" << input;
    gameServer.send(packet);

    if (gameServer.receive(packet) == sf::Socket::Done) {
        StatusInternetCode status;
        packet >> status;
        if (status == StatusInternetCode::END_OF_GAME) {
            drawGameOver();
            gameServer.disconnect();
            window->close();
            return;
        }
    }
}

void GameGui::startGame() {
    std::cout<<"Starting game..."<<std::endl;
    sf::Text title("Game", font, 50);
    title.setFillColor(sf::Color::White);
    title.setPosition(target.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);

    if (!window) {
        std::cerr << "Invalid RenderTarget. Not a RenderWindow." << std::endl;
        return;
    }
    sf::Clock dropPieceClock;
    sf::Time dropPieceInterval = sf::seconds(1);

    sf::Clock clock;
    sf::Text chronoText;
    chronoText.setFont(font);
    chronoText.setCharacterSize(30);
    chronoText.setFillColor(sf::Color::White);
    chronoText.setPosition(10, 10);

    while (window->isOpen()) {
        sf::Event event;
        if (window->pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window->close();
            else if (event.type == sf::Event::KeyPressed) {
                char input = '\0';
                if (event.key.code == sf::Keyboard::Z) input = 'z';
                else if (event.key.code == sf::Keyboard::J) input = 'j';
                else if (event.key.code == sf::Keyboard::K) input = 'k';
                else if (event.key.code == sf::Keyboard::W) input = 'w';
                else if (event.key.code == sf::Keyboard::S) input = 's';
                else if (event.key.code == sf::Keyboard::A) input = 'a';
                else if (event.key.code == sf::Keyboard::Q) input = 'q';
                else if (event.key.code == sf::Keyboard::D) input = 'd';
                else if (event.key.code == sf::Keyboard::Space) input = ' ';
                
                if (input != '\0'){
                    sendInputToServer(input);
                }
            }
        }

        //chute pieces
        if (dropPieceClock.getElapsedTime() >= dropPieceInterval) {
            sendInputToServer('s');
            dropPieceClock.restart();
        }

        window->clear(sf::Color::Black);
        // Récupérer l'état du jeu
        sf::Packet packet;
        packet << "Get Game";
        gameServer.send(packet);

        std::vector<Grid> grids;
        std::vector<int> combos, scores;

        StatusInternetCode status;
        if (gameServer.receive(packet) == sf::Socket::Done) {
            packet >> status;
            if (status == StatusInternetCode::SUCCESS_OK) {
                packet >> grids >> combos >> scores;
                drawGrids(grids);
                drawHUD(*window, states, scores, combos);
            }
            else if(status == StatusInternetCode::END_OF_GAME) {
                drawGameOver();
                gameServer.disconnect();
                return;
            }
        }

        sf::Time elapsed = clock.getElapsedTime();
        int seconds = static_cast<int>(elapsed.asSeconds());
        int minutes = seconds / 60;
        seconds %= 60;
        chronoText.setString("Time: " + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds));

        // Afficher titre et chrono
        window->draw(title);
        window->draw(chronoText);

        window->display();
        sf::sleep(sf::milliseconds(10)); 
    }
}
void GameGui::applyBonusInvertedControls(sf::RenderWindow& window, sf::Vector2f playerOrigin, char pressedKey) {
    // Taille réduite pour les flèches
    float arrowSize = 20.0f;

    // Calcul de la position en bas à gauche de la grille du joueur
    sf::Vector2f basePosition = playerOrigin + sf::Vector2f(-50, 400); // Ajustez les valeurs selon votre grille

    // Texte pour indiquer les contrôles inversés
    sf::Font font;
    if (!font.loadFromFile("./res/fonts/Codystar-Regular.ttf")) {
        std::cerr << "Erreur lors du chargement de la police" << std::endl;
        return;
    }
    
    sf::Text invertedText("Inverted Controls!", font, 200);
    invertedText.setFillColor(sf::Color::Red);
    invertedText.setPosition(basePosition.x, basePosition.y - 50);

    // Création des flèches
    sf::RectangleShape arrowUp(sf::Vector2f(arrowSize, arrowSize * 3));
    sf::RectangleShape arrowDown(sf::Vector2f(arrowSize, arrowSize * 3));
    sf::RectangleShape arrowLeft(sf::Vector2f(arrowSize * 3, arrowSize));
    sf::RectangleShape arrowRight(sf::Vector2f(arrowSize * 3, arrowSize));

    // Positionnement des flèches
    arrowUp.setPosition(basePosition.x + 400, basePosition.y + 20);    // Décalage vers la droite
    arrowDown.setPosition(basePosition.x + 400, basePosition.y + 80); // Décalage vers la droite
    arrowLeft.setPosition(basePosition.x + 370, basePosition.y + 50); // Décalage vers la droite
    arrowRight.setPosition(basePosition.x + 430, basePosition.y + 50); // Décalage vers la droite

    // Couleur par défaut
    arrowUp.setFillColor(sf::Color::White);
    arrowDown.setFillColor(sf::Color::White);
    arrowLeft.setFillColor(sf::Color::White);
    arrowRight.setFillColor(sf::Color::White);

    // Déterminer la touche opposée et la mettre en rouge
    if (pressedKey == 'w') arrowDown.setFillColor(sf::Color::Red);       // Haut -> Bas
    else if (pressedKey == 's') arrowUp.setFillColor(sf::Color::Red);    // Bas -> Haut
    else if (pressedKey == 'a') arrowRight.setFillColor(sf::Color::Red); // Gauche -> Droite
    else if (pressedKey == 'd') arrowLeft.setFillColor(sf::Color::Red);  // Droite -> Gauche

    // Dessiner les éléments
    window.draw(invertedText);
    window.draw(arrowUp);
    window.draw(arrowDown);
    window.draw(arrowLeft);
    window.draw(arrowRight);
}
void GameGui::applyBonusLightning(Grid& grid, sf::RenderWindow& window) {
    sf::VertexArray lightning(sf::LinesStrip);

    //trouver le son du tonerre
    // Charger le son
    //sf::SoundBuffer buffer;
    // if (!buffer.loadFromFile("path/to/lightning_sound.wav")) {
    //     std::cerr << "Erreur lors du chargement du son" << std::endl;
    //     return;
    // }
    //sf::Sound sound;
    // sound.setBuffer(buffer);

    // // Jouer le son
    // sound.play();


    // Generate lightning effect across the entire grid
    int width = grid.getWidth();
    int height = grid.getHeight();
    int currentX = rand() % width; // Start at a random position

    for (int y = 0; y < height; ++y) {
        
        sf::Vertex point(sf::Vector2f(currentX * 20, y * 20), sf::Color::Yellow);
        lightning.append(point);

        currentX += (rand() % 3) - 1;
        currentX = std::max(0, std::min(currentX, width - 1));
    }

    window.draw(lightning);

   
}
void GameGui::applyMalusPushLines(Grid& grid, sf::RenderWindow& window) {
    int width = grid.getWidth();
    int height = grid.getHeight();

    // Secousse légère de la grille
    for (int shake = 0; shake < 5; ++shake) {
        sf::View view = window.getView();
        if (shake % 2 == 0) {
            view.move(5, 0); // Mouvement horizontal vers la droite
        } else {
            view.move(-5, 0); // Mouvement horizontal vers la gauche
        }
        window.setView(view);
        window.display();
        sf::sleep(sf::milliseconds(50));
    }
    window.setView(window.getDefaultView()); // Réinitialiser la vue

   
    for (int step = 0; step < height; ++step) {
        
        for (int y = height - 1; y > 0; --y) {
            for (int x = 0; x < width; ++x) {
                grid.getGrid()[y][x] = grid.getGrid()[y - 1][x];
            }
        }

       
        int hole = rand() % width;
        for (int x = 0; x < width; ++x) {
            if (x == hole) {
                grid.getGrid()[0][x].setIsPiece(false);
            } else {
                grid.getGrid()[0][x].setIsPiece(true);
                grid.getGrid()[0][x].setColor("gray");
            }
        }

        //updateBoardGui({grid}, {}, {});
        window.display();
        sf::sleep(sf::milliseconds(100));
    }

    
    for (int i = 0; i < 20; ++i) {
        sf::CircleShape smoke(10);
        smoke.setFillColor(sf::Color(128, 128, 128, 128)); // Couleur grise semi-transparente
        //smoke.setPosition(rand() % WIDTHWINDOW, HEIGHTWINDOW - (rand() % 50));
        window.draw(smoke);
        window.display();
        sf::sleep(sf::milliseconds(50));
    }
}
void GameGui::render(bool& isWindowOpen, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) {
    if (isWindowOpen) {
        /*renderWindow.clear();
        renderWindow.display();
        renderWindow.clear();
        displayStatusPanel(currentBonus, currentMalus, effectDuration);
        renderWindow.display();*/
    }
}
void GameGui::displayStatusPanel(const std::string& currentBonus, const std::string& currentMalus, int effectDuration) {
    //sf::RectangleShape statusPanel(sf::Vector2f(300, HEIGHTWINDOW));
    //statusPanel.setFillColor(sf::Color(50, 50, 50, 200)); // Semi-transparent dark background
    //statusPanel.setPosition(WIDTHWINDOW - 300, 0);

    //sf::Text title("Status Panel", font, 24);
    //title.setFillColor(sf::Color::White);
    //title.setPosition(WIDTHWINDOW - 280, 20);

    //renderWindow.draw(statusPanel);
    //renderWindow.draw(title);

    //int yOffset = 60;

    
    /*if (!currentBonus.empty()) {
        sf::Text bonusText("🧠 Bonus: " + currentBonus, font, 20);
        bonusText.setFillColor(sf::Color::Green);
        bonusText.setPosition(WIDTHWINDOW - 280, yOffset);
        renderWindow.draw(bonusText);
        yOffset += 30;
    }

    
    if (!currentMalus.empty()) {
        sf::Text malusText("💀 Malus: " + currentMalus, font, 20);
        malusText.setFillColor(sf::Color::Red);
        malusText.setPosition(WIDTHWINDOW - 280, yOffset);
        renderWindow.draw(malusText);
        yOffset += 30;
    }


    if (effectDuration > 0) {
        sf::Text durationText("⏱️ Duration: " + std::to_string(effectDuration) + "s", font, 20);
        durationText.setFillColor(sf::Color::Cyan);
        durationText.setPosition(WIDTHWINDOW - 280, yOffset);
        renderWindow.draw(durationText);
    }*/
}

