#include "../include/inputBox.hpp"

// Constructor: initializes the input box with provided config
InputBox::InputBox(InputBoxConfig config): focused(false){
    // Set up the rectangle shape of the input box
    shape.setPosition(config.position);
    shape.setSize(config.size);
    shape.setFillColor(config.color);

    // Set up the visible text (user input)
    text.setPosition(config.position.x, config.position.y);
    setString(config.string);
    text.setFont(*config.font);
    text.setFillColor(config.stringColor);

    // Confidential
    isConfidential = config.isConfidential;

    // Set up the placeholder text (shown when input is empty)
    placeholderText.setFont(*config.font);
    placeholderText.setFillColor(sf::Color(150, 150, 150)); // Light gray
    placeholderText.setString(config.placeholder);
    placeholderText.setPosition(config.position);
}

// Destructor (no dynamic memory to clean up)
InputBox::~InputBox(){}

// Draw the input box with either the placeholder or the user input text
void InputBox::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(shape, states);
    if (text.getString().isEmpty()) {
        target.draw(placeholderText, states); // Show placeholder if no input
    } else {
        target.draw(text, states); // Show input text otherwise
    }
}

// Check if a point (typically mouse position) is over the input box
bool InputBox::hovering(sf::Vector2f mousePos) const{
    return shape.getGlobalBounds().contains(mousePos);
}

// Handle mouse click (focus/unfocus) and text input events
void InputBox::handleEvent(const sf::Event& event){
    switch(event.type){
        case sf::Event::MouseButtonPressed: {
            sf::Vector2f mousePosition = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
            if(hovering(mousePosition)){
                setIsFocused(true);  // Focus if clicked inside
            } else {
                setIsFocused(false); // Unfocus if clicked outside
            }
            break;
        }
        case sf::Event::TextEntered:
            if (getFocused()){
                if (event.text.unicode == '\b') {
                    removeLastChar(); // Handle backspace
                } else {
                    addChar(static_cast<char>(event.text.unicode)); // Add typed character
                }
            }
            break;
        default:
            break;
    }
}

// Add a printable character to the input string
void InputBox::addChar(char charToAdd){
    if(std::isprint(static_cast<unsigned char>(charToAdd))){
        currentInput += charToAdd;
        setString(currentInput);
    }
}

// Remove the last character from the input string
void InputBox::removeLastChar() {
    if(!currentInput.empty()){
        currentInput.pop_back();
        setString(currentInput);
    }
}

// Clear the input field
void InputBox::clear() {
    currentInput.clear();
    setString("");
}

// Set the font size for both input and placeholder text
void InputBox::setFontSize(int fontSize) {
    text.setCharacterSize(fontSize);
    placeholderText.setCharacterSize(fontSize);
}

void InputBox::setColor(const sf::Color& color) {
    shape.setFillColor(color);
}

// Return the actual input string (not masked)
std::string InputBox::getString() const{
    return currentInput;
}

// Check whether this input box is currently focused
bool InputBox::getFocused() const{
    return focused;
}

// Set the visible string (masked if confidential)
void InputBox::setString(std::string newString){
    if(!isConfidential){
        text.setString(newString);
    } else {
        text.setString(std::string(newString.length(), '*')); // Mask input with asterisks
    }
}

// Update the focus state and change the background color accordingly
void InputBox::setIsFocused(bool newFocused){
    focused = newFocused;

    if(newFocused)
        shape.setFillColor(sf::Color(152, 251, 152)); // Light green when focused
    else
        shape.setFillColor(sf::Color::White); // White when unfocused
}

// Set whether the input box should hide the typed characters
void InputBox::setIsConfidential(bool value) {
    isConfidential = value;
}
