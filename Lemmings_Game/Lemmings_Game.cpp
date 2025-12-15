#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

const float LEMMING_SPEED = 8.0f;
const int MAX_LIVES = 3;

struct Trap {
    sf::Sprite sprite;
    bool active;
};

class Lemming {
public:
    sf::Sprite sprite;
    int lives;

    Lemming(sf::Texture& tex) {
        sprite.setTexture(tex);
        sprite.setScale(0.18f, 0.18f);
        sprite.setPosition(50, 500);
        lives = MAX_LIVES;
    }

    void move(sf::Vector2f delta) {
        sprite.move(delta);
    }
};

class Button {
public:
    sf::RectangleShape shape;
    sf::Text text;

    Button(sf::Vector2f size, sf::Vector2f pos, sf::Font& font, const std::string& label) {
        shape.setSize(size);
        shape.setFillColor(sf::Color(220, 220, 220));
        shape.setPosition(pos);

        text.setFont(font);
        text.setString(label);
        text.setCharacterSize(20);
        text.setFillColor(sf::Color::Black);
        text.setPosition(pos.x + 10, pos.y + 5);
    }

    bool isClicked(sf::Vector2f mp) {
        return shape.getGlobalBounds().contains(mp);
    }
};

int main() {
    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Lemmings Game");

    sf::Font font;
    font.loadFromFile("Orbitron-VariableFont_wght.ttf");

    sf::Texture bgTexture, lemmingTexture, trapTexture, doorTexture;
    bgTexture.loadFromFile("Background.png");
    lemmingTexture.loadFromFile("Lemming.png");
    trapTexture.loadFromFile("Traps.png");

    // ******** NEW DOOR TEXTURE *********
    doorTexture.loadFromFile("Door.png");
    sf::Sprite exitDoor(doorTexture);
    exitDoor.setScale(0.25f, 0.25f);
    exitDoor.setPosition(720, 480);
    // ***********************************

    sf::Sprite background(bgTexture);
    background.setScale(
        float(WINDOW_WIDTH) / bgTexture.getSize().x,
        float(WINDOW_HEIGHT) / bgTexture.getSize().y
    );

    Lemming lemming(lemmingTexture);

    Button startBtn(sf::Vector2f(120, 45), sf::Vector2f(30, 20), font, "START");

    Button leftBtn(sf::Vector2f(45, 45), sf::Vector2f(300, 20), font, "L");
    Button rightBtn(sf::Vector2f(45, 45), sf::Vector2f(350, 20), font, "R");
    Button upBtn(sf::Vector2f(45, 45), sf::Vector2f(400, 20), font, "U");
    Button downBtn(sf::Vector2f(45, 45), sf::Vector2f(450, 20), font, "D");

    // *******************************
    // INITIAL TRAP LIST
    // *******************************
    std::vector<sf::Vector2f> trapPositions = {
        {200, 500},
        {380, 420},
        {560, 500}
    };

    std::vector<Trap> traps;

    for (auto& pos : trapPositions) {
        Trap t;
        t.sprite.setTexture(trapTexture);
        t.sprite.setScale(0.15f, 0.15f);
        t.sprite.setPosition(pos);
        t.active = true;
        traps.push_back(t);
    }

    bool gameStarted = false;
    bool gameEnded = false;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mp = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                if (startBtn.isClicked(mp)) {
                    gameStarted = true;
                    gameEnded = false;
                    lemming.lives = MAX_LIVES;
                    lemming.sprite.setPosition(50, 500);

                    // *****************************
                    // RESET ALL TRAPS FULLY
                    // *****************************
                    for (int i = 0; i < traps.size(); i++) {
                        traps[i].active = true;
                        traps[i].sprite.setPosition(trapPositions[i]);
                    }
                }

                if (upBtn.isClicked(mp)) lemming.move(sf::Vector2f(0, -LEMMING_SPEED));
                if (downBtn.isClicked(mp)) lemming.move(sf::Vector2f(0, LEMMING_SPEED));
                if (leftBtn.isClicked(mp)) lemming.move(sf::Vector2f(-LEMMING_SPEED, 0));
                if (rightBtn.isClicked(mp)) lemming.move(sf::Vector2f(LEMMING_SPEED, 0));
            }
        }

        if (gameStarted) {
            for (auto& t : traps) {
                if (t.active && lemming.sprite.getGlobalBounds().intersects(t.sprite.getGlobalBounds())) {
                    t.active = false;
                    lemming.lives--;
                    lemming.sprite.setPosition(50, 500);

                    // ********** FIXED ***********
                    // ALWAYS RESTORE ALL TRAPS
                    for (int i = 0; i < traps.size(); i++) {
                        traps[i].active = true;
                        traps[i].sprite.setPosition(trapPositions[i]);
                    }
                    // ******************************

                    if (lemming.lives <= 0) gameEnded = true;
                }
            }
        }

        if (lemming.sprite.getGlobalBounds().intersects(exitDoor.getGlobalBounds())) {
            gameEnded = true;
            gameStarted = false;
        }

        window.clear();
        window.draw(background);

        if (gameStarted && !gameEnded) {
            window.draw(lemming.sprite);
            for (auto& t : traps)
                if (t.active) window.draw(t.sprite);

            window.draw(exitDoor);
        }

        // UI Buttons
        window.draw(startBtn.shape); window.draw(startBtn.text);
        window.draw(leftBtn.shape); window.draw(leftBtn.text);
        window.draw(rightBtn.shape); window.draw(rightBtn.text);
        window.draw(upBtn.shape); window.draw(upBtn.text);
        window.draw(downBtn.shape); window.draw(downBtn.text);

        // Lives label
        sf::Text lives;
        lives.setFont(font);
        lives.setString("Lives: " + std::to_string(lemming.lives));
        lives.setCharacterSize(24);
        lives.setFillColor(sf::Color::White);
        lives.setPosition(650, 20);
        window.draw(lives);

        if (gameEnded) {
            sf::Text over;
            over.setFont(font);
            over.setString("GAME OVER");
            over.setCharacterSize(50);
            over.setFillColor(sf::Color::Red);
            over.setPosition(250, 250);
            window.draw(over);
        }

        window.display();
    }

    return 0;
}