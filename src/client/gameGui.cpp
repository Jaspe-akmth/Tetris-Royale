#include "../include/gameGui.hpp"
#include <iostream>

GameGui::GameGui(sf::TcpSocket& gameServer, sf::RenderTarget& target, sf::TcpSocket& serverDB, std::string& currentUsername, sf::TcpSocket& serverGameController, sf::RenderStates states, int idPlayer,TypeGameId gameType)
    : gameServer(gameServer), target(target), serverDB(serverDB), currentUsername(currentUsername), serverGameController(serverGameController), states(states), idPlayer(idPlayer),gameType(gameType){}

GameGui::~GameGui() {
    //gameServer.disconnect();
}

//overload Draw pour faire: target.draw(grid,states)
void GameGui::drawGrid(sf::RenderTarget& target, sf::RenderStates states, const Grid& grid,sf::Vector2f origin){
    sf::RectangleShape rect(sf::Vector2f(CELL_SIZE - 2, CELL_SIZE - 2));
    for (int y = 0; y < grid.getHeight(); ++y) {
        for (int x = 0; x < grid.getWidth(); ++x) {
            const Cell& cell = grid[y][x];
            rect.setPosition(origin.x + x * CELL_SIZE, origin.y + y * CELL_SIZE);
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
        if (static_cast<int>(i) == idPlayer) {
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
            if (isSelectingTarget && static_cast<int>(i) == targetedEnemyId) {
                if (blinkClock.getElapsedTime().asMilliseconds() % 1000 < 500) {
                    sf::RectangleShape outline(
                        sf::Vector2f(CELL_SIZE * grids[i].getWidth(), CELL_SIZE * grids[i].getHeight())
                    );
                    outline.setFillColor(sf::Color::Transparent);
                    outline.setOutlineColor(sf::Color::Red);
                    outline.setOutlineThickness(6.f);
                    outline.setPosition(0, 0);
                    window->draw(outline, transformedStates);
                }
            }
            
            
            
            }
        }
    }
    //test pas beau rajouté peut etre des images
    applyBonusInvertedControls(*window, playerOrigin, 's'); // Exemple d'utilisation de la fonction
}

void GameGui::drawHUD(std::vector<int> scores, std::vector<int> combos) {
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



void GameGui::drawWinner() {
    window->clear(sf::Color::Black);

    sf::Text gameOverText("Winner", font, 80);
    gameOverText.setFillColor(sf::Color::Green);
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

int GameGui::handleVictory() {
    sf::Packet packet;
    int winningPlayerId = -1;
    packet << "Request winner";
    gameServer.send(packet);

    if (gameServer.receive(packet) == sf::Socket::Done) {
        std::string response;
        std::string winnerName;

        packet >> response >> winningPlayerId >> winnerName;

        std::cout << "Received winner ID: " << winningPlayerId << ", Name: " << winnerName << std::endl;
    } else {
        std::cout << "Failed to receive winner data from server." << std::endl;
    }
    return winningPlayerId;
}

void GameGui::sendInputToServer(char input, bool& gameFinished) {
    
    sf::Packet packet;
    packet << "Give input" << static_cast<int>(input);
    gameServer.send(packet);
    packet.clear();

    StatusInternetCode status;
    if (gameServer.receive(packet) == sf::Socket::Done) {
        packet >> status;

        if (status == StatusInternetCode::END_OF_GAME) {
            if(handleVictory() != idPlayer){
                drawGameOver();
            }
            gameServer.disconnect();
            gameFinished = true;
        }
    }
    packet.clear();
}
void GameGui::startGame() {
    std::cout << "Starting game..." << std::endl;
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

    std::cout << "chronoText position: " << chronoText.getPosition().x << ", " << chronoText.getPosition().y << std::endl;
    
    ResourceManager::getInstance().playMusic("in-game");

    bool gameFinished = false;
    while (window->isOpen()&& !gameFinished) {
        sf::Event event;
        
        if (window->pollEvent(event)) {
            if (event.type == sf::Event::Closed){
                //TODO ToChek
                gameServer.disconnect();    
                serverDB.disconnect();
                serverGameController.disconnect();
                window->close();
            }
            else if (event.type == sf::Event::KeyPressed) {
                
                char input = '\0';
                if (event.key.code == sf::Keyboard::Z) input = 'z';
                else if (event.key.code == sf::Keyboard::J) input = 'j';
                else if (event.key.code == sf::Keyboard::K) input = 'k';
                else if (event.key.code == sf::Keyboard::W) input = 'w' ;
                else if (event.key.code == sf::Keyboard::Up) input = 'w';
                else if (event.key.code == sf::Keyboard::Down) input = 's';
                else if (event.key.code == sf::Keyboard::Left){ input = 'a';
                    std::cout << "Left key pressed" << std::endl;}
                else if (event.key.code == sf::Keyboard::Right) input = 'd';
                else if (event.key.code == sf::Keyboard::Escape) window->close();
                else if (event.key.code == sf::Keyboard::X) input = 'x';
                else if (event.key.code == sf::Keyboard::C) input = 'c';
                else if (event.key.code == sf::Keyboard::S) input = 's';
                else if (event.key.code == sf::Keyboard::A) input = 'a';
                else if (event.key.code == sf::Keyboard::Q) input = 'q';
                else if (event.key.code == sf::Keyboard::D) input = 'd';
                else if (event.key.code == sf::Keyboard::Space) input = ' ';
                else if (event.key.code == sf::Keyboard::Num1) {
                    
                    startTargetSelection();
                }
                else if (event.key.code == sf::Keyboard::Num2) {
                   
                    startTargetSelection();
                }
                else if (event.key.code == sf::Keyboard::Num3) {
                    sf::Packet packet;
                    packet << "Execute Power" << targetedEnemyId << Power::INCR_SPEED;
                    gameServer.send(packet);
                }
                else if (event.key.code == sf::Keyboard::Num4) {
                    sf::Packet packet;
                    packet << "Execute Power" << targetedEnemyId << Power::LIGHTNING;
                    gameServer.send(packet);
                }
                else if (event.key.code == sf::Keyboard::Num5) {
                    sf::Packet packet;
                    packet << "Execute Power" << targetedEnemyId << Power::FLASH;
                    gameServer.send(packet);
                }
                else if (event.key.code == sf::Keyboard::Num6) {
                    sf::Packet packet;
                    packet << "Execute Power" << idPlayer << Power::TRANSFORM_PIECES;
                    gameServer.send(packet);
                }
                else if (event.key.code == sf::Keyboard::Num7) {
                    sf::Packet packet;
                    packet << "Execute Power" << idPlayer << Power::DECR_SPEED;
                    gameServer.send(packet);
                }
                
                // else if (event.key.code == sf::Keyboard::N) {
                //     startTargetSelection();
                // }
                
              
                // if (isTargetSelectionActive()) {
                //     if (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::D) {
                //         selectNextTarget(grids.size()); // Avancer la cible
                //     } else if (event.key.code == sf::Keyboard::Left || event.key.code == sf::Keyboard::A) {
                //         // Tu peux aussi ajouter une méthode selectPreviousTarget si besoin
                //     } else if (event.key.code == sf::Keyboard::Return) {
                //         // Appliquer ton malus ici par exemple :
                //         applyBonusLightning(grids[targetedEnemyId], *window);
                //         stopTargetSelection(); // Sortir du mode
                //     }
                
                //     continue; // 
                // }
                
                if (input != '\0'){
                    sendInputToServer(input, gameFinished);
                }
            }
        }
        //check if i am the winner
        if(handleVictory() == idPlayer && gameType != TypeGameId::Endless){
            drawWinner();
            gameFinished = true;
        }

        //chute pieces
        if (dropPieceClock.getElapsedTime() >= dropPieceInterval) {
            sendInputToServer('s', gameFinished);
            dropPieceClock.restart();
        }

        //to avoid to push_back a lot of things into vectors
        grids.clear();
        combos.clear();
        scores.clear();

        window->clear(sf::Color::Black);
        // Récupérer l'état du jeu
        sf::Packet packet;
        packet << "Get Game";
        gameServer.send(packet);
        packet.clear();
        // std::vector<Grid> grids;
        // std::vector<int> combos, scores;

        StatusInternetCode status;
        if (gameServer.receive(packet) == sf::Socket::Done) {
            packet >> status;
            //std::cout << "je suis dans startGame et mon status internet code est:" << static_cast<int>(status)<<std::endl;
            if (status == StatusInternetCode::SUCCESS_OK) {
                packet >> grids >> combos >> scores;
                // std::cout<< "nombre de grilles:" << grids.size()<<std::endl;
                // std::cout<<"le combo est de: " << combos[0] << std::endl;
                // std::cout<<"le score est de: " << scores[0] << std::endl;
                drawGrids(grids);
                //applyBonusLightning(grids[0], *window);
                drawHUD(scores, combos);
            }
            // else if(status == StatusInternetCode::END_OF_GAME) {
            //     drawGameOver();
            //     gameServer.disconnect();
            //     return;
            // }
        }
        packet.clear();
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


    sf::Text invertedText("Inverted Controls!", ResourceManager::getInstance().getFont("Inversion"), 20);
    invertedText.setFillColor(sf::Color::Red);
    invertedText.setPosition(basePosition.x + 450, basePosition.y - 50);

    // Création des flèches
    sf::RectangleShape arrowUp(sf::Vector2f(arrowSize, arrowSize * 3));
    sf::RectangleShape arrowDown(sf::Vector2f(arrowSize, arrowSize * 3));
    sf::RectangleShape arrowLeft(sf::Vector2f(arrowSize * 3, arrowSize));
    sf::RectangleShape arrowRight(sf::Vector2f(arrowSize * 3, arrowSize));

    // Positionnement des flèches
    arrowUp.setPosition(basePosition.x + 400, basePosition.y + 20);
    arrowDown.setPosition(basePosition.x + 400, basePosition.y + 80);
    arrowLeft.setPosition(basePosition.x + 370, basePosition.y + 50);
    arrowRight.setPosition(basePosition.x + 430, basePosition.y + 50);

    // Couleur par défaut
    arrowUp.setFillColor(sf::Color::White);
    arrowDown.setFillColor(sf::Color::White);
    arrowLeft.setFillColor(sf::Color::White);
    arrowRight.setFillColor(sf::Color::White);

    // Déterminer la touche opposée et la mettre en rouge
    std::string direction = "up"; // Par défaut, triangle pointant vers le haut
    if (pressedKey == 'w') {
        arrowDown.setFillColor(sf::Color::Red); // Haut -> Bas
        direction = "down";
    } else if (pressedKey == 's') {
        arrowUp.setFillColor(sf::Color::Red); // Bas -> Haut
        direction = "up";
    } else if (pressedKey == 'a') {
        arrowRight.setFillColor(sf::Color::Red); // Gauche -> Droite
        direction = "right";
    } else if (pressedKey == 'd') {
        arrowLeft.setFillColor(sf::Color::Red); // Droite -> Gauche
        direction = "left";
    }
    // Dessiner le triangle dans la direction correspondante
    drawRedTriangle(window, basePosition + sf::Vector2f(0, 0), direction);
    displayStatusPanel(window, "", "", 0); // Afficher le texte d'inversion des contrôles
     // Appliquer l'effet de foudre   
}

void GameGui::drawRedTriangle(sf::RenderWindow& window, sf::Vector2f position, const std::string& direction) {
    // Création d'un tableau de sommets pour un triangle
    position.x = window.getSize().x - 100; 
    sf::VertexArray triangle(sf::Triangles, 3);

    if (direction == "up") {
        // Triangle pointant vers le haut
        triangle[0].position = position;                          // Sommet en haut
        triangle[1].position = position + sf::Vector2f(-50, 100); // Bas gauche
        triangle[2].position = position + sf::Vector2f(50, 100);  // Bas droite
    } else if (direction == "left") {
        // Triangle pointant vers la gauche
        triangle[0].position = position;                          // Sommet à gauche
        triangle[1].position = position + sf::Vector2f(100, -50); // Haut droite
        triangle[2].position = position + sf::Vector2f(100, 50);  // Bas droite
    } else if (direction == "right") {
        // Triangle pointant vers la droite
        triangle[0].position = position;                          // Sommet à droite
        triangle[1].position = position + sf::Vector2f(-100, -50); // Haut gauche
        triangle[2].position = position + sf::Vector2f(-100, 50);  // Bas gauche
    } else {
        // Par défaut, triangle pointant vers le bas
        triangle[0].position = position;                          // Sommet en bas
        triangle[1].position = position + sf::Vector2f(-50, -100); // Haut gauche
        triangle[2].position = position + sf::Vector2f(50, -100);  // Haut droite
    }

    // Définir la couleur rouge pour chaque sommet
    triangle[0].color = sf::Color::Red;
    triangle[1].color = sf::Color::Red;
    triangle[2].color = sf::Color::Red;

    // Dessiner le triangle
    window.draw(triangle);
}

void GameGui::applyBonusLightning(Grid& grid, sf::RenderWindow& window) {
    sf::VertexArray lightning(sf::LinesStrip);

    ResourceManager::getInstance().playSound("thunder"); 

    // --- Génération de l'effet de foudre ---
    int width = grid.getWidth();
    int height = grid.getHeight();
    int currentX = rand() % width;

    for (int y = 0; y < height; ++y) {
        sf::Vertex point(sf::Vector2f(currentX * 20, y * 20), sf::Color::Yellow);
        lightning.append(point);
        currentX += (rand() % 3) - 1;
        currentX = std::max(0, std::min(currentX, width - 1));
    }

    window.draw(lightning);
    window.display(); // Affiche l'éclair

    // --- Effet de flash blanc rapide ---
    sf::RectangleShape flash(sf::Vector2f(window.getSize()));
    flash.setFillColor(sf::Color(255, 255, 255, 150)); // Flash semi-transparent blanc
    window.draw(flash);
    window.display();
    sf::sleep(sf::milliseconds(80)); // Durée du flash

    // Facultatif : attendre légèrement avant la suite
    sf::sleep(sf::milliseconds(150));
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

void GameGui::displayStatusPanel(sf::RenderWindow& renderWindow, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) {
    float panelWidth = 300;  // tu peux aussi tester 340 ici
    float panelX = renderWindow.getSize().x - panelWidth - 50;  // ✅ décalage de 50px vers la gauche
    float marginLeft = 20;
    float yOffset = 20;
    float lineHeight = 45;

    // Nombre de lignes affichées
    int lines = 1;
    if (!currentBonus.empty()) lines++;
    if (!currentMalus.empty()) lines++;
    if (effectDuration > 0) lines++;
    float panelHeight = lines * lineHeight + 20;

    // Fond du panneau
    sf::RectangleShape panel(sf::Vector2f(panelWidth, panelHeight));
    panel.setFillColor(sf::Color(50, 50, 50, 200));
    panel.setPosition(panelX, 0);
    renderWindow.draw(panel);
    

    auto drawLine = [&](const sf::Texture& iconTex, const std::string& text, sf::Color color, unsigned int charSize) {
        sf::Sprite icon(iconTex);
        if (&iconTex == &ResourceManager::getInstance().getTexture("skull")) {
            icon.setScale(1.2f, 1.2f); // Augmente la taille du crâne (par exemple, 120%)
        } else {
            icon.setScale(0.6f, 0.6f); // Taille par défaut pour les autres icônes
        }
    
        float verticalOffset = -10.0f; // Décalage vers le haut (ajustez cette valeur selon vos besoins)
        icon.setPosition(panelX + marginLeft, yOffset + verticalOffset);
        renderWindow.draw(icon);

        sf::Text label(text, ResourceManager::getInstance().getFont("statusPanel"), charSize);  
        label.setFillColor(color);

        float iconH = icon.getGlobalBounds().height;
        float textH = label.getLocalBounds().height;
        float textY = yOffset + (iconH - textH) / 2 - 4;
        label.setPosition(panelX + marginLeft + 40, textY);
        renderWindow.draw(label);

        yOffset += lineHeight;
    };

    // Ligne titre
    drawLine(ResourceManager::getInstance().getTexture("status"), "Status Panel", sf::Color::White, 14);
    if (!currentBonus.empty()) 
        drawLine(ResourceManager::getInstance().getTexture("brain"), "Bonus: " + currentBonus, sf::Color::Green, 10);
    if (!currentMalus.empty()) 
        drawLine(ResourceManager::getInstance().getTexture("skull"), "Malus: " + currentMalus, sf::Color::Red, 10);
    if (effectDuration > 0) 
        drawLine(ResourceManager::getInstance().getTexture("timer"), "Duration: " + std::to_string(effectDuration) + "s", sf::Color::Cyan, 10);
}
void GameGui::startTargetSelection() {
    isSelectingTarget = true;
    blinkClock.restart();
    targetedEnemyId = (idPlayer + 1) % nbPlayer; // commence par le prochain joueur
    if (targetedEnemyId == idPlayer) targetedEnemyId = (targetedEnemyId + 1) % nbPlayer;
}

void GameGui::stopTargetSelection() {
    isSelectingTarget = false;
    targetedEnemyId = -1;
}

bool GameGui::isTargetSelectionActive() const {
    return isSelectingTarget;
}

void GameGui::selectNextTarget(int totalPlayers) {
    if (!isSelectingTarget) return;
    do {
        targetedEnemyId = (targetedEnemyId + 1) % totalPlayers;
    } while (targetedEnemyId == idPlayer); // skip self
}
