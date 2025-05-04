#include "../include/gameGuiScreen.hpp"
#include <iostream>

GameGuiScreen::GameGuiScreen(sf::RenderWindow& target,const sf::RenderStates states) 
    : /*gameServer->gameServer),*/ target(target), states(states), idPlayer(-1), nbPlayer(0), isPlayer(true) {}

GameGuiScreen::~GameGuiScreen() {
    gameServer->disconnect();
}
//overload Draw pour faire: target.draw(grid,states)
void GameGuiScreen::drawGrid(sf::RenderTarget& target, sf::RenderStates states, const Grid& grid,sf::Vector2f origin){

    sf::RectangleShape rect(sf::Vector2f(CELL_SIZE - 2, CELL_SIZE - 2));

    // Réduire la taille des carrés en ajustant les dimensions
    float reducedCellSize = CELL_SIZE * 0.8f; // Réduction à 80% de la taille originale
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

void GameGuiScreen::drawGrids(std::vector<Grid> grids){
    sf::Vector2f playerOrigin(200, 50);
    sf::Vector2f adversOrigin(2200, 400);
    float adversScale = 0.4f; // Échelle des grilles adverses
    int maxGrillesPerRow = 4;
    float adversSpacing = 600.f; // Espacement horizontal des grilles adverses
    float rowSpacing = 1200.f; // Espacement ligne grilles adverses

    for (size_t i = 0; i < grids.size(); ++i) {
        if (i == idPlayer) {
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
    //test pas beau rajouté peut etre des images
    applyBonusInvertedControls(*window, playerOrigin, 's'); // Exemple d'utilisation de la fonction
    


}

void GameGuiScreen::drawHUD(sf::RenderTarget& target, sf::RenderStates states, std::vector<int> scores, std::vector<int> combos) {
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

void GameGuiScreen::drawGameOver() {
    window->clear(sf::Color::Black);

    sf::Text gameOverText("Game Over", font, 80);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(window->getSize().x / 2.f - gameOverText.getLocalBounds().width / 2.f, window->getSize().y / 2.f - gameOverText.getLocalBounds().height / 2.f);

    window->draw(gameOverText);
    window->display();

    sf::sleep(sf::seconds(3));
}

sf::Color GameGuiScreen::getColor(const std::string& color) {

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

void GameGuiScreen::sendInputToServer(char input) {
    sf::Packet packet;
    packet << "Give input" << input;
    gameServer->send(packet);

    if (gameServer->receive(packet) == sf::Socket::Done) {
        StatusInternetCode status;
        packet >> status;
        if (status == StatusInternetCode::END_OF_GAME) {
            drawGameOver();
            gameServer->disconnect();
            window->close();
            return;
        }
    }
}

void GameGuiScreen::startGame() {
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
    std::cout << "chronoText position: " << chronoText.getPosition().x << ", " << chronoText.getPosition().y << std::endl;
    if (!backgroundMusic.openFromFile("./res/sounds/tetris-theme-korobeiniki-rearranged-arr-for-strings-185592.wav")) {
        std::cerr << "Erreur de chargement de la musique" << std::endl;
    } else {
        std::cout << "Musique chargée avec succès1" << std::endl;
        backgroundMusic.setLoop(true); // Joue en boucle
        std::cout << "Musique chargée avec succès" << std::endl;
        backgroundMusic.play();

    }
    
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
                else if (event.key.code == sf::Keyboard::W) input = 'w' ;
                else if (event.key.code == sf::Keyboard::Up) input = 'w';
                else if (event.key.code == sf::Keyboard::Down) input = 's';
                else if (event.key.code == sf::Keyboard::Left) input = 'a';
                else if (event.key.code == sf::Keyboard::Right) input = 'd';
                else if (event.key.code == sf::Keyboard::Escape) window->close();
                else if (event.key.code == sf::Keyboard::X) input = 'x';
                else if (event.key.code == sf::Keyboard::C) input = 'c';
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
        gameServer->send(packet);

        std::vector<Grid> grids;
        std::vector<int> combos, scores;

        StatusInternetCode status;
        if (gameServer->receive(packet) == sf::Socket::Done) {
            packet >> status;
            if (status == StatusInternetCode::SUCCESS_OK) {
                packet >> grids >> combos >> scores;
                drawGrids(grids);
                //applyBonusLightning(grids[0], *window);
                drawHUD(*window, states, scores, combos);
            }
            else if(status == StatusInternetCode::END_OF_GAME) {
                drawGameOver();
                gameServer->disconnect();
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
void GameGuiScreen::applyBonusInvertedControls(sf::RenderWindow& window, sf::Vector2f playerOrigin, char pressedKey) {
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

    sf::Text invertedText("Inverted Controls!", font, 20);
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
void GameGuiScreen::drawRedTriangle(sf::RenderWindow& window, sf::Vector2f position, const std::string& direction) {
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

void GameGuiScreen::applyBonusLightning(Grid& grid, sf::RenderWindow& window) {
    sf::VertexArray lightning(sf::LinesStrip);

    // --- Son de tonnerre ---
    static sf::SoundBuffer buffer;
    static sf::Sound sound;
    static bool loaded = false;
    if (!loaded) {
        if (!buffer.loadFromFile("./res/sounds/thunder-245174.wav")) {
            std::cerr << "Erreur lors du chargement du son lightning.wav" << std::endl;
        } else {
            sound.setBuffer(buffer);
            loaded = true;
        }
    }
    if (loaded) sound.play();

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
void GameGuiScreen::applyMalusPushLines(Grid& grid, sf::RenderWindow& window) {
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
void GameGuiScreen::render(bool& isWindowOpen, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) {
    if (isWindowOpen) {
        /*renderWindow.clear();
        renderWindow.display();
        renderWindow.clear();
        displayStatusPanel(currentBonus, currentMalus, effectDuration);
        renderWindow.display();*/
    }
}
void GameGuiScreen::displayStatusPanel(sf::RenderWindow& renderWindow, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) {
    sf::Font textFont;
    if (!textFont.loadFromFile("./res/fonts/PressStart2P-Regular.ttf")) {
        std::cerr << "Erreur police texte" << std::endl;
        return;
    }

    static sf::Texture brainTexture, skullTexture, timerTexture, statusTexture;
    static bool texturesLoaded = false;
    if (!texturesLoaded) {
        if (!brainTexture.loadFromFile("./res/icons/icons8-brain-48.png")) std::cerr << "Erreur brain.png" << std::endl;
        if (!skullTexture.loadFromFile("./res/icons/icons8-skull-26.png")) std::cerr << "Erreur skull.png" << std::endl;
        if (!timerTexture.loadFromFile("./res/icons/icons8-stopwatch-48.png")) std::cerr << "Erreur timer.png" << std::endl;
        if (!statusTexture.loadFromFile("./res/icons/icons8-notebook-48.png")) std::cerr << "Erreur status.png" << std::endl;
        texturesLoaded = true;
    }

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
    

    auto drawLine = [&](sf::Texture& iconTex, const std::string& text, sf::Color color, unsigned int charSize) {
        sf::Sprite icon(iconTex);
        if (&iconTex == &skullTexture) {
            icon.setScale(1.2f, 1.2f); // Augmente la taille du crâne (par exemple, 120%)
        } else {
            icon.setScale(0.6f, 0.6f); // Taille par défaut pour les autres icônes
        }
    
        float verticalOffset = -10.0f; // Décalage vers le haut (ajustez cette valeur selon vos besoins)
        icon.setPosition(panelX + marginLeft, yOffset + verticalOffset);
        renderWindow.draw(icon);

        sf::Text label(text, textFont, charSize);  
        label.setFillColor(color);

        float iconH = icon.getGlobalBounds().height;
        float textH = label.getLocalBounds().height;
        float textY = yOffset + (iconH - textH) / 2 - 4;
        label.setPosition(panelX + marginLeft + 40, textY);
        renderWindow.draw(label);

        yOffset += lineHeight;
    };

    // Ligne titre
    drawLine(statusTexture, "Status Panel", sf::Color::White, 14);
    if (!currentBonus.empty()) drawLine(brainTexture, "Bonus: " + currentBonus, sf::Color::Green, 10);
    if (!currentMalus.empty()) drawLine(skullTexture, "Malus: " + currentMalus, sf::Color::Red, 10);
    if (effectDuration > 0) drawLine(timerTexture, "Duration: " + std::to_string(effectDuration) + "s", sf::Color::Cyan, 10);
}
