//coorect
#include "../include/menuManager.hpp"
#include <cstring>
#include <sstream>
#include <SFML/Graphics.hpp>  // Si tu utilises aussi des éléments graphiques de SFML
#include <typeinfo>
#include <chrono>
#include "../include/endlessGame.hpp"
#include "../include/menuManager.hpp"
#include "../include/displayer.hpp"
#include "../include/chatManager.hpp"
#include "../include/serverConst.hpp"


#define spaceBetweenNameMenu 12

void trim_trailing_whitespace(std::string& str) {
    // Find the last character that is not a whitespace
    size_t endpos = str.find_last_not_of(" \t\n\r\f\v");

    // If there is any non-whitespace character
    if (endpos != std::string::npos) {
        str = str.substr(0, endpos + 1);  // Remove the trailing whitespaces
    } else {
        str.clear();  // If the string contains only whitespace, clear it
    }
}

MenuManager::MenuManager(WINDOW* win) : menuWindow(win) {}

void MenuManager::addMenu(Menu* menu) {
    menus.push_back(menu);
}

void MenuManager::initializeMenus() {
    if (menus.empty()) return;

    post_menu(menus[0]->menu);

    wrefresh(menus[0]->subwindow);
    wrefresh(menuWindow);
}

void MenuManager::displayMenuNames() {
    int x = 2;
    for (size_t i = 0; i < menus.size(); ++i) {
        bool highlight = (i == current_menu_index);
        menus[i]->displayMenuName(x, highlight);

        x += spaceBetweenNameMenu;
    }
    wrefresh(menuWindow);
}

void MenuManager::switchMenu(int number) {
    unpost_menu(menus[current_menu_index]->menu);
    wclear(menus[current_menu_index]->subwindow);
    wrefresh(menus[current_menu_index]->subwindow);

    current_menu_index = (current_menu_index + number) % menus.size();

    post_menu(menus[current_menu_index]->menu);
    wrefresh(menus[current_menu_index]->subwindow);
}

void MenuManager::handleNavigation(int ch) {
    switch (ch) {
        case KEY_RIGHT:
            switchMenu(1);
            break;
        case KEY_LEFT:
            switchMenu(-1);
            break;
        case KEY_DOWN:
            menu_driver(menus[current_menu_index]->menu, REQ_DOWN_ITEM);
            break;
        case KEY_UP:
            menu_driver(menus[current_menu_index]->menu, REQ_UP_ITEM);
            break;
        case '\n':
            menus[current_menu_index]->executeCallback();
            break;
        case ERR:
            switchMenu(0);
            break;
    }
    wrefresh(menuWindow);
    displayMenuNames();
}

const std::vector<Menu*>& MenuManager::getMenus() const {
    return menus;
}

int MenuManager::getNumberPlayer(){
    int numberOfPlayers;
    // Window for picking number of players
    WINDOW* playersWin = newwin(10, 40, 5, 5);
    box(playersWin, 0, 0);
    mvwprintw(playersWin, 1, 1, "Pick Number of Players (1-9): ");
    wrefresh(playersWin);

    // Input for number of players
    echo();
    wscanw(playersWin, "%d", &numberOfPlayers);
    noecho();

    // Validate number of players
    if (numberOfPlayers < 1 || numberOfPlayers > 9) {
        mvwprintw(playersWin, 3, 1, "Invalid input. Defaulting to 1 player.");
        numberOfPlayers = 1;
    }
    else {
        mvwprintw(playersWin, 3, 1, "Selected %d player(s).", numberOfPlayers);
    }

    wrefresh(playersWin);
    wgetch(playersWin);
    delwin(playersWin);
    return numberOfPlayers;
}

std::string MenuManager::getTypeGame(){
    int selectedMode;
    WINDOW* playersWin = newwin(10, 40, 5, 5);
    box(playersWin, 0, 0);

    // Window for picking the game mode
    mvwprintw(playersWin, 1, 1, "Pick Game Mode:");
    mvwprintw(playersWin, 2, 3, "1 - Endless");
    mvwprintw(playersWin, 3, 3, "2 - Duel");
    mvwprintw(playersWin, 4, 3, "3 - Classic");
    mvwprintw(playersWin, 5, 3, "4 - Royal");
    mvwprintw(playersWin, 6, 1, "Enter your choice: ");
    wrefresh(playersWin);

    // Input for game mode
    echo();
    wscanw(playersWin, "%d", &selectedMode);
    noecho();

    // Validate game mode selection
    std::string mode;
    switch (selectedMode) {
        case 1:
            mode = "Endless";
            break;
        case 2:
            mode = "Duel";
            break;
        case 3:
            mode = "Classic";
            break;
        case 4:
            mode = "Royal";
            break;
        default:
            mvwprintw(playersWin, 8, 1, "Invalid mode. Defaulting to Endless.");
            mode = "Endless";
            break;
    }
    wrefresh(playersWin);
    wgetch(playersWin);
    delwin(playersWin);
    return mode;
}

std::pair<std::string, std::string> MenuManager::accountForm() {
    std::string username, password;
    FIELD* fields[3];
    FORM* form;


    for (int i = 0; i < 2; ++i) {
        fields[i] = new_field(1, 32, 6 + 4 * i, 18, 0, 0);
        set_field_buffer(fields[i], 0, "");
        set_field_back(fields[i], A_UNDERLINE);
        field_opts_on(fields[i], O_EDIT);
    }
    fields[2] = NULL;

    form = new_form(fields);
    WINDOW* formWin = derwin(stdscr, 14, 50, 0, 0);
    set_form_win(form, stdscr);
    set_form_sub(form, formWin);

    post_form(form);
    mvwprintw(formWin, 4, 18, "Username :");
    mvwprintw(formWin, 8, 18, "Password :");
    wmove(formWin, 6, 18);
    wrefresh(formWin);

    int ch;
    bool isSubmitted = false;
    set_current_field(form, fields[0]);

    while (!isSubmitted && (ch = getch()) != KEY_F(1)) {
        switch (ch) {
            case KEY_DOWN:
                if (strlen(field_buffer(current_field(form), 0)) > 1) {
                    form_driver(form, REQ_NEXT_FIELD);
                    form_driver(form, REQ_END_LINE);
                }
                break;
            case '\t':
                form_driver(form, REQ_NEXT_FIELD);
                form_driver(form, REQ_END_LINE);
                break;
            case KEY_UP:
                if (strlen(field_buffer(current_field(form), 0)) > 1) {
                    form_driver(form, REQ_PREV_FIELD);
                    form_driver(form, REQ_END_LINE);
                }
                break;
            case KEY_BTAB:
                form_driver(form, REQ_PREV_FIELD);
                form_driver(form, REQ_END_LINE);
                break;
            case KEY_LEFT:
                form_driver(form, REQ_PREV_CHAR);
                break;
            case KEY_RIGHT:
                form_driver(form, REQ_NEXT_CHAR);
                break;
            case KEY_BACKSPACE:
                form_driver(form, REQ_DEL_PREV);
                break;

            case '\n':
                form_driver(form, REQ_NEXT_FIELD);
                form_driver(form, REQ_PREV_FIELD);

                username = field_buffer(fields[0], 0);
                password = field_buffer(fields[1], 0);
                trim_trailing_whitespace(username);
                trim_trailing_whitespace(password);

                if (username.empty() || password.empty()) {
                    mvwprintw(formWin, 12, 18, "Fields cannot be empty!");
                    wrefresh(formWin);
                } else {
                    isSubmitted = true;
                }
                break;
            default:
                form_driver(form, ch);
                break;
        }
    }

    unpost_form(form);
    free_form(form);
    for (int i = 0; i < 2; i++) free_field(fields[i]);
    clear();
    switchMenu(0);

    return {username, password};
}


std::string MenuManager::manageFriendsForm() {

    std::string username;
    std::vector<FIELD*> fields;

    fields.push_back(new_field(1, 32, 6, 18, 0, 0));
    set_field_buffer(fields[0], 0, "");
    set_field_back(fields[0], A_UNDERLINE);
    field_opts_on(fields[0], O_EDIT);
    fields.push_back(NULL);

    FORM* form = new_form(fields.data());
    set_form_win(form, stdscr);
    WINDOW* formSubWind = derwin(stdscr, 14, 50, 0, 0);
    set_form_sub(form, formSubWind);

    post_form(form);
    mvwprintw(formSubWind, 4, 18, "Enter your friend's username :");
    wrefresh(stdscr);
    wrefresh(formSubWind);

    int ch;
    set_current_field(form, fields[0]);
    bool isSubmitted = false;

    while (!isSubmitted && (ch = getch()) != KEY_F(1)){
        switch (ch){
            case '\t':
            case KEY_DOWN: // Navigate to the next field
                if (strlen(field_buffer(current_field(form), 0)) > 1) {
                    form_driver(form, REQ_NEXT_FIELD);
                    form_driver(form, REQ_END_LINE);
                }
                break;
            case KEY_BTAB:
                form_driver(form, REQ_PREV_FIELD);
                form_driver(form, REQ_END_LINE);
                break;
            case KEY_UP: // Navigate to the previous field
                if (strlen(field_buffer(current_field(form), 0)) > 1) {
                    form_driver(form, REQ_PREV_FIELD);
                    form_driver(form, REQ_END_LINE);
                }
                break;
                break;
            case KEY_LEFT:
                form_driver(form, REQ_PREV_CHAR);
                break;
            case KEY_RIGHT:
                form_driver(form, REQ_NEXT_CHAR);
                break;
            case KEY_BACKSPACE:
                form_driver(form, REQ_DEL_PREV);
                break;
            case '\n':
                form_driver(form, REQ_NEXT_FIELD);
                form_driver(form, REQ_PREV_FIELD);

                username = field_buffer(fields[0], 0);
                trim_trailing_whitespace(username);

                if (username.empty()){
                    mvwprintw(formSubWind, 12, 18, "Username is empty");
                    wrefresh(formSubWind);
                } else {
                    isSubmitted = true;
                }
                break;
            default:
                form_driver(form, ch);
                break;
        }
    }

    unpost_form(form);
    free_form(form);
    for (int i = 0; i < 2; i++) free_field(fields[i]);
    clear();
    switchMenu(0);
    return username;
}


void MenuManager::displayFriendsList(std::vector<std::string> friendUsernames){

    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);

    // Create a fullscreen window
    WINDOW* friendsWin = newwin(maxY, maxX, 0, 0);
    box(friendsWin, 0, 0);

    mvwprintw(friendsWin, 1, (maxX / 2) - 7, "Friends List");
    wrefresh(friendsWin);

    // Display each friend's username
    int startY = 3;

    for (size_t i = 0; i < friendUsernames.size(); ++i){
        mvwprintw(friendsWin, startY + i, 5, "%zu. %s", i + 1, friendUsernames[i].c_str());
    }

    //"Back" button
    mvwprintw(friendsWin, maxY - 2, (maxX / 2) - 2, "[Back]");
    wrefresh(friendsWin);

    int ch;
    bool goBack = false;
    while (!goBack){
        ch = wgetch(friendsWin);
        switch (ch){
            case '\n': // Enter key to go back
            case 'q':  // 'q' key for quick exit
                goBack = true;
                break;
            default:
                break;
        }
    }

    werase(friendsWin);
    wrefresh(friendsWin);
    delwin(friendsWin);
    switchMenu(0);
}


void MenuManager::displayLeaderboard(const std::vector<std::pair<std::string, int>>& leaderboard){

    clear();
    printw("=== Leaderboard ===\n");
    for (const auto& entry : leaderboard)
    {
        printw("%s : %d\n", entry.first.c_str(), entry.second);
    }
    printw("\nPress any key to leave...");
    refresh();
    wgetch(stdscr);
    clear();
}

#include <ncurses.h>
#include <string>

std::string MenuManager::displayChatInput() {
    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);

    int width = 40;  // Largeur de la fenêtre de saisie
    int height = 5;  // Hauteur de la fenêtre
    int startY = (maxY - height) / 2;
    int startX = (maxX - width) / 2;

    WINDOW* inputWin = newwin(height, width, startY, startX);
    box(inputWin, 0, 0);
    mvwprintw(inputWin, 1, 2, "Enter your message: ");
    wrefresh(inputWin);

    char message[256]; // Stockage du message entré
    echo();            // Active l'affichage de la saisie utilisateur
    mvwgetnstr(inputWin, 2, 2, message, 255);
    noecho();          // Désactive l'affichage après la saisie

    std::string userMessage(message);

    // Nettoyage de la fenêtre
    werase(inputWin);
    wrefresh(inputWin);
    delwin(inputWin);

    wrefresh(menuWindow);

    return userMessage;
}

void MenuManager::displayPersistentMessage(const std::string& message) {
    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);

    int width = 40;  // Largeur de la fenêtre
    int height = 5;  // Hauteur de la fenêtre
    int startY = 1;  // En haut de l'écran
    int startX = maxX - width - 1;  // Collé à droite

    // Supprimer la fenêtre précédente si elle existe
    clearPersistentMessage();

    // Création de la nouvelle fenêtre
    persistentMessageWin = newwin(height, width, startY, startX);
    box(persistentMessageWin, 0, 0);

    // Affichage du message
    mvwprintw(persistentMessageWin, 2, 2, "%s", message.c_str());
    wrefresh(persistentMessageWin);
}


void MenuManager::clearPersistentMessage() {
    if (persistentMessageWin) {
        werase(persistentMessageWin);
        wrefresh(persistentMessageWin);
        delwin(persistentMessageWin);
        persistentMessageWin = nullptr;
    }
}



#include <iostream>
#include <sstream>
#include <thread>
#include <chrono>

void MenuManager::displaymessage(const std::vector<std::string>& chatMessages) {
    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);

    // Définir la largeur maximale de la fenêtre
    int width = std::min(60, maxX - 4);  // Limiter la largeur de la fenêtre
    int height = std::min(20, maxY - 2);  // Limiter la hauteur de la fenêtre

    int startY = 1;
    int startX = maxX - width - 20;

    // Créer la fenêtre pour afficher le message
    WINDOW* messageWin = newwin(height, width, startY, startX);
    box(messageWin, 0, 0);

    // Concaténer les messages
    std::string concatenatedMessages;
    for (const auto& msg : chatMessages) {
        concatenatedMessages += msg + "\n";  // Ajouter chaque message suivi d'un saut de ligne
    }

    // Afficher les messages concaténés
    size_t lineStart = 0;
    std::string line;
    while (lineStart < concatenatedMessages.size()) {
        line = concatenatedMessages.substr(lineStart, width - 4);  // Limiter la largeur de chaque ligne
        mvwprintw(messageWin, 2, 2, "%s", line.c_str());
        wrefresh(messageWin);

        napms(1000);  // Attendre 1 seconde avant d'afficher la ligne suivante
        lineStart += width - 4;  // Passer à la ligne suivante
    }

    napms(3000);  // Attendre un peu après le dernier message

    // Effacer la fenêtre après l'affichage
    werase(messageWin);
    wrefresh(messageWin);
    delwin(messageWin);
}


void MenuManager::startChatThread(sf::TcpSocket& serverDB, MenuManager& menuManager) {
    chatThread = std::thread([this, &serverDB, &menuManager]() {
        if (serverDB.connect("127.0.0.1", DB_SERVER_PORT) != sf::Socket::Done) {
            menuManager.displayMessage("[Erreur] Impossible de se reconnecter au serveur !");
            return;
        }


        sf::Packet packet;
        packet << "Get Chat";  // Envoi de la requête pour récupérer les messages
        if (serverDB.send(packet) != sf::Socket::Done) {
            menuManager.displayMessage("[Erreur] Échec de l'envoi du paquet.");
            serverDB.disconnect();
            return;
        }



        sf::Packet responsePacket;
        int attempts = 3;

        while (attempts-- > 0) {
            if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
                break;
            }
        }
        if (responsePacket.getDataSize() == 0) {
            menuManager.displayMessage("[Erreur] Aucun message reçu après 3 tentatives.");
            return;
        }

        std::vector<std::pair<std::string, std::string>> chatMessages;


        std::string sender, message;

        while (responsePacket >> sender >> message) {
                std::lock_guard<std::mutex> lock(chatMutex);
                chatMessages.push_back({sender, message});
                //menuManager.displayMessage("[Message Reçu] " + sender + ": " + message);

        }
        //menuManager.displayMessage("[DEBUG] Nombre de messages reçus: " + std::to_string(chatMessages.size()));

        std::string chatDisplay;
        if (!chatMessages.empty()) {
             for (const auto& msg : chatMessages) {
                 chatDisplay += msg.first + ": " + msg.second  + "\n";  // Formater les messages
             }
         } else {
             chatDisplay = "No new messages.";
         }


        menuManager.displayMessage(chatDisplay);
        std::this_thread::sleep_for(std::chrono::seconds(2));
        serverDB.disconnect();  // Déconnexion après avoir récupéré les messages


    });
}

void MenuManager::refreshChatWindow() {
    // Rafraîchir la fenêtre avec les nouveaux messages
    std::lock_guard<std::mutex> lock(chatMutex);
    for (const auto& message : chatMessages) {
        displayMessage(message);  // Afficher le message
    }
}

void MenuManager::stopChatThread() {
    chatThreadRunning = false;
    if (chatThread.joinable()) {
        chatThread.join();
    }
}


void MenuManager::displayMessage(std::string message) {
    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);

    // Définir la largeur et la hauteur maximales de la fenêtre
    int width = std::min(40, maxX - 4);  // Largeur maximale de la fenêtre
    int height = std::min(10, maxY - 2); // Hauteur maximale de la fenêtre

    int startY = 2;
    int startX = maxX - width - 2;  // Fenêtre bien à droite

    // Créer la fenêtre pour afficher le message
    WINDOW* messageWin = newwin(height, width, startY, startX);
    box(messageWin, 0, 0);
    wattron(messageWin, A_BOLD); // Texte en gras

    // Nombre d'espaces pour décaler TOUTES les lignes vers la droite
    int paddingSize = 6;

    // Décalage uniforme à droite
    int textStartX = 4 + paddingSize;  // Le texte commence plus loin

    // Fonction pour afficher les messages dans la fenêtre
    auto displayMessages = [&]() {
        // Diviser le message par le caractère '\n'
        std::istringstream stream(message);
        std::string line;

        int currentY = 2;  // La ligne actuelle pour l'affichage

        // Effacer la fenêtre à chaque rafraîchissement pour éviter l'accumulation de texte
        werase(messageWin);
        box(messageWin, 0, 0);  // Redessiner les bords de la fenêtre

        // Affichage des lignes séparées par '\n'
        while (std::getline(stream, line)) {
            // Si la ligne dépasse la largeur de la fenêtre, la couper
            while (line.length() > width - textStartX - 2) {
                std::string part = line.substr(0, width - textStartX - 2);
                mvwprintw(messageWin, currentY, textStartX, "%s", part.c_str());
                wrefresh(messageWin);
                napms(1000);  // Attente entre les lignes

                currentY++;  // Passer à la ligne suivante
                line = line.substr(part.length());  // Retirer la partie déjà affichée
            }

            // Afficher la ligne restante (ou complète si elle est plus courte)
            mvwprintw(messageWin, currentY, textStartX, "%s", line.c_str());
            wrefresh(messageWin);
            napms(1000);  // Attente entre les lignes

            currentY++;  // Passer à la ligne suivante
        }
    };

    // Initialiser l'affichage des messages
    displayMessages();

    // Rafraîchissement continu de la fenêtre avec de nouveaux messages
    while (true) {
        refreshChatWindow();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));


        // Attendre avant de rafraîchir la fenêtre pour un nouveau cycle
        napms(5000);  // Attente de 5 secondes avant de réactualiser la fenêtre

        // Mettre à jour les messages, ou récupérer de nouveaux messages
        // par exemple, récupérer de nouveaux messages de la base de données ou du serveur

        // Pour l'instant, on garde le même message, mais tu peux ici rajouter de la logique
        // pour actualiser le contenu du message (comme récupérer des messages du serveur)
        displayMessages();  // Réafficher les messages dans la fenêtre
    }

    // Effacer la fenêtre après l'affichage et la rendre permanente
    delwin(messageWin);  // Supprimer la fenêtre si nécessaire (facultatif)
    wrefresh(menuWindow);  // Rafraîchir la fenêtre principale
}







MenuManager::~MenuManager(){
    for (auto& menu : getMenus())
        delete menu;
}
