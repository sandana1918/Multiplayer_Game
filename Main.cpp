Main. cpp

#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <ctime>
#include "Player.h"

// Define screen boundaries
const float SCREEN_WIDTH = 800.0f;
const float SCREEN_HEIGHT = 600.0f;

// Function to check if a username already exists in the users file
bool usernameExists(const std::string& username) {
    std::ifstream file("users.txt");
    std::string line, fileUsername, filePassword;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        if (iss >> fileUsername >> filePassword) {
            if (fileUsername == username) {
                return true;
            }
        }
    }
    return false;
}

// Function to save new credentials to the users file
void saveCredentials(const std::string& username, const std::string& password) {
    std::ofstream file("users.txt", std::ios::app);  // Open in append mode
    if (file.is_open()) {
        file << username << " " << password << "\n";
        file.close();  // Close file to ensure data is written
    } else {
        std::cerr << "Failed to open users file for writing.\n";
    }
}

// Function to check login credentials in the users file
bool checkCredentials(const std::string& username, const std::string& password) {
    std::ifstream file("users.txt");
    if (!file.is_open()) {
        std::cerr << "Failed to open users file.\n";
        return false;
    }

    std::string line, fileUsername, filePassword;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        if (iss >> fileUsername >> filePassword) {
            if (fileUsername == username && filePassword == password) {
                return true;
            }
        }
    }

    return false;
}

// Login and registration screen
bool loginScreen(sf::RenderWindow& window) {
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Failed to load font.\n";
        return false;
    }

    sf::Text menuText("Press R to Register or L to Login", font, 20);
    menuText.setPosition(200, 100);
    sf::Text usernameLabel("Username:", font, 24);
    sf::Text passwordLabel("Password:", font, 24);
    sf::Text actionText("", font, 20);
    sf::Text errorMessage("", font, 20);

    usernameLabel.setPosition(200, 200);
    passwordLabel.setPosition(200, 300);
    actionText.setPosition(200, 400);
    errorMessage.setPosition(200, 450);
    errorMessage.setFillColor(sf::Color::Red);

    sf::String usernameInput, passwordInput;
    bool enteringPassword = false, isRegistration = false, actionComplete = false;
    sf::Text usernameText("", font, 24);
    usernameText.setPosition(350, 200);
    sf::Text passwordText("", font, 24);
    passwordText.setPosition(350, 300);

    while (window.isOpen() && !actionComplete) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return false;
            }

            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode == '\b') {  // Handle backspace
                    if (enteringPassword && !passwordInput.isEmpty()) passwordInput.erase(passwordInput.getSize() - 1, 1);
                    else if (!enteringPassword && !usernameInput.isEmpty()) usernameInput.erase(usernameInput.getSize() - 1, 1);
                } else if (event.text.unicode < 128) {  // Handle character input
                    if (enteringPassword) passwordInput += event.text.unicode;
                    else usernameInput += event.text.unicode;
                }
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Tab) {
                    enteringPassword = !enteringPassword;
                } else if (event.key.code == sf::Keyboard::R) {
                    isRegistration = true;
                    actionText.setString("Press Enter to Register");
                } else if (event.key.code == sf::Keyboard::L) {
                    isRegistration = false;
                    actionText.setString("Press Enter to Login");
                } else if (event.key.code == sf::Keyboard::Return) {
                    if (!usernameInput.isEmpty() && !passwordInput.isEmpty()) {
                        if (isRegistration) {
                            if (usernameExists(usernameInput)) errorMessage.setString("Username already exists.");
                            else {
                                saveCredentials(usernameInput, passwordInput);
                                errorMessage.setString("Registration successful!");
                                actionComplete = true;
                            }
                        } else {
                            if (checkCredentials(usernameInput, passwordInput)) {
                                errorMessage.setString("Login successful!");
                                actionComplete = true;
                            } else errorMessage.setString("Invalid username or password.");
                        }
                    } else errorMessage.setString("Username and password required.");
                }
            }
        }

        usernameText.setString(usernameInput);
        passwordText.setString(std::string(passwordInput.getSize(), '*'));

        window.clear();
        window.draw(menuText);
        window.draw(usernameLabel);
        window.draw(passwordLabel);
        window.draw(actionText);
        window.draw(usernameText);
        window.draw(passwordText);
        window.draw(errorMessage);
        window.display();
    }

    return true;
}

// Function to check collision between a player and a bullet
bool checkCollision(const Player& player, const sf::CircleShape& bullet) {
    return player.carBody.getGlobalBounds().intersects(bullet.getGlobalBounds());
}

// Function for AI-controlled movement and shooting
void computerMoveAndShoot(Player& computerPlayer) {
    static std::map<Player*, sf::Clock> moveClocks;
    static std::map<Player*, sf::Clock> shootClocks;
    static std::map<Player*, int> dxs;
    static std::map<Player*, int> dys;

    if (dxs.find(&computerPlayer) == dxs.end()) {
        dxs[&computerPlayer] = 1;
        dys[&computerPlayer] = 1;
        moveClocks[&computerPlayer];
        shootClocks[&computerPlayer];
    }

    float moveSpeed = 0.05f;

    if (moveClocks[&computerPlayer].getElapsedTime().asSeconds() > 1.0f) {
        dxs[&computerPlayer] = (rand() % 3 - 1);
        dys[&computerPlayer] = (rand() % 3 - 1);
        if (dxs[&computerPlayer] == 0 && dys[&computerPlayer] == 0) dxs[&computerPlayer] = 1;
        moveClocks[&computerPlayer].restart();
    }

    if (shootClocks[&computerPlayer].getElapsedTime().asSeconds() > 1.0f) {
        computerPlayer.shoot();
        shootClocks[&computerPlayer].restart();
    }

    computerPlayer.move(dxs[&computerPlayer] * moveSpeed, dys[&computerPlayer] * moveSpeed);

    sf::Vector2f pos = computerPlayer.carBody.getPosition();
    if (pos.x <= 0 || pos.x + computerPlayer.carBody.getSize().x >= SCREEN_WIDTH) dxs[&computerPlayer] = -dxs[&computerPlayer];
    if (pos.y <= 0 || pos.y + computerPlayer.carBody.getSize().y >= SCREEN_HEIGHT) dys[&computerPlayer] = -dys[&computerPlayer];
}
// Function to run Snake Game
void runSnakeGame() {
    const int GRID_SIZE = 20;
    const int GRID_WIDTH = 40;
    const int GRID_HEIGHT = 30;

    sf::RenderWindow window(sf::VideoMode(GRID_WIDTH * GRID_SIZE, GRID_HEIGHT * GRID_SIZE), "Snake Game");

    // Snake and food setup
    sf::CircleShape snakeSegment(GRID_SIZE / 2);  // Circle with radius GRID_SIZE / 2
    sf::CircleShape food(GRID_SIZE / 3);         // Smaller circle for food
    sf::CircleShape leftEye(2);                  // Small circle for the left eye
    sf::CircleShape rightEye(2);                 // Small circle for the right eye

    snakeSegment.setFillColor(sf::Color::Green);
    food.setFillColor(sf::Color::Red);
    leftEye.setFillColor(sf::Color::White);
    rightEye.setFillColor(sf::Color::White);

    // Load font for text
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Failed to load font.\n";
        return;
    }

    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10, 10);

    // Snake game variables
    std::vector<sf::Vector2i> snake;
    snake.push_back({GRID_WIDTH / 2, GRID_HEIGHT / 2});

    sf::Vector2i direction(1, 0);
    sf::Vector2i foodPosition(rand() % GRID_WIDTH, rand() % GRID_HEIGHT);

    sf::Clock clock;
    float moveDelay = 0.15f;
    bool isGameOver = false;
    int score = 0;

    // Reset game logic
    auto resetGame = [&]() {
        snake.clear();
        snake.push_back({GRID_WIDTH / 2, GRID_HEIGHT / 2});
        direction = {1, 0};
        foodPosition = {rand() % GRID_WIDTH, rand() % GRID_HEIGHT};
        moveDelay = 0.15f;
        isGameOver = false;
        score = 0;
    };

    // Render a background with gradient-like effect
    auto renderBackground = [&]() {
        sf::RectangleShape cell(sf::Vector2f(GRID_SIZE, GRID_SIZE));
        for (int x = 0; x < GRID_WIDTH; ++x) {
            for (int y = 0; y < GRID_HEIGHT; ++y) {
                if ((x + y) % 2 == 0) {
                    cell.setFillColor(sf::Color(50, 50, 50));  // Light blue
                } else {
                    cell.setFillColor(sf::Color(70, 70, 70));   // Darker blue
                }
                cell.setPosition(x * GRID_SIZE, y * GRID_SIZE);
                window.draw(cell);
            }
        }
    };

    while (window.isOpen()) {
        // Handle events
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
        }

        // Handle input
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && direction != sf::Vector2i(0, 1)) direction = {0, -1};
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && direction != sf::Vector2i(0, -1)) direction = {0, 1};
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) && direction != sf::Vector2i(1, 0)) direction = {-1, 0};
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) && direction != sf::Vector2i(-1, 0)) direction = {1, 0};

        // Game logic
        if (clock.getElapsedTime().asSeconds() >= moveDelay && !isGameOver) {
            clock.restart();
            for (int i = snake.size() - 1; i > 0; --i) snake[i] = snake[i - 1];
            snake[0] += direction;

            if (snake[0].x < 0 || snake[0].x >= GRID_WIDTH || snake[0].y < 0 || snake[0].y >= GRID_HEIGHT) isGameOver = true;
            for (size_t i = 1; i < snake.size(); ++i) if (snake[0] == snake[i]) isGameOver = true;

            if (snake[0] == foodPosition) {
                snake.push_back(snake.back());
                foodPosition = {rand() % GRID_WIDTH, rand() % GRID_HEIGHT};
                score += 10;
                moveDelay -= 0.005f;
            }
        }

        // Rendering
        window.clear();
        renderBackground();  // Render the background

        // Draw the snake
        for (auto& segment : snake) {
            snakeSegment.setPosition(segment.x * GRID_SIZE + GRID_SIZE / 4, segment.y * GRID_SIZE + GRID_SIZE / 4);
            window.draw(snakeSegment);

            if (&segment == &snake[0]) {
                float offsetX = (direction.x == 0) ? 3 : (direction.x > 0 ? 5 : -5);
                float offsetY = (direction.y == 0) ? 3 : (direction.y > 0 ? 5 : -5);

                leftEye.setPosition(snakeSegment.getPosition().x + offsetX, snakeSegment.getPosition().y + offsetY);
                rightEye.setPosition(snakeSegment.getPosition().x + offsetX + 6, snakeSegment.getPosition().y + offsetY);

                window.draw(leftEye);
                window.draw(rightEye);
            }
        }

        // Draw the food
        food.setPosition(foodPosition.x * GRID_SIZE + GRID_SIZE / 4, foodPosition.y * GRID_SIZE + GRID_SIZE / 4);
        window.draw(food);

        // Draw score
        scoreText.setString("Score: " + std::to_string(score));
        window.draw(scoreText);

        // Draw "Game Over" if applicable
        if (isGameOver) {
            sf::Text gameOverText("Game Over!", font, 40);
            gameOverText.setFillColor(sf::Color::Red);
            gameOverText.setPosition(150, 200);
            window.draw(gameOverText);

            sf::Text restartText("Press R to Restart", font, 20);
            restartText.setFillColor(sf::Color::White);
            restartText.setPosition(150, 300);
            window.draw(restartText);

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
                resetGame();
            }
        }

        window.display();
    }
}
void renderCarGameBackground(sf::RenderWindow& window, float screenWidth, float screenHeight) {
    // Create two rectangles for the gradient effect
    sf::RectangleShape topGradient(sf::Vector2f(screenWidth, screenHeight / 2));
    sf::RectangleShape bottomGradient(sf::Vector2f(screenWidth, screenHeight / 2));

    // Top gradient: lighter blue
    topGradient.setFillColor(sf::Color(72, 61, 139)); // Light Sky Blue
    topGradient.setPosition(0, 0);

    // Bottom gradient: darker blue
    bottomGradient.setFillColor(sf::Color(25, 25, 112)); // Steel Blue
    bottomGradient.setPosition(0, screenHeight / 2);

    // Draw the gradients
    window.draw(topGradient);
    window.draw(bottomGradient);
}
void runCarShootingGame() {
    sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Car Shooting Game");
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Failed to load font.\n";
        return;
    }

    sf::Text gameModeText("Press M for Player vs Player\nPress N for Player vs Computer", font, 30);
    gameModeText.setPosition(200, 250);
    bool isPlayerVsPlayer = false, isPlayerVsComputer = false, gameOver = false;

    while (window.isOpen() && !isPlayerVsPlayer && !isPlayerVsComputer) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::M) isPlayerVsPlayer = true;
                if (event.key.code == sf::Keyboard::N) isPlayerVsComputer = true;
            }
        }
        window.clear();
        window.draw(gameModeText);
        window.display();
    }

   Player player1(SCREEN_WIDTH / 2 - 25, SCREEN_HEIGHT - 60, sf::Color::Blue); // Bottom middle of the screen
Player player2(100.f, 50.f, sf::Color::Red);  // Top left
Player player3(SCREEN_WIDTH / 2 - 25, 50.f, sf::Color::Green); // Top middle
Player player4(SCREEN_WIDTH - 150.f, 50.f, sf::Color::Yellow); // Top right
std::vector<Player*> players = {&player1, &player2, &player3, &player4};

    // Main game loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (isPlayerVsComputer && !gameOver && event.type == sf::Event::KeyPressed) {
                if (player1.isAlive) {
                    if (event.key.code == sf::Keyboard::W) player1.move(0, -7);
                    if (event.key.code == sf::Keyboard::S) player1.move(0, 7);
                    if (event.key.code == sf::Keyboard::A) player1.move(-7, 0);
                    if (event.key.code == sf::Keyboard::D) player1.move(7, 0);
                    if (event.key.code == sf::Keyboard::Space) player1.shoot();
                }
            }

            if (isPlayerVsPlayer && !gameOver && event.type == sf::Event::KeyPressed) {
                if (player1.isAlive) {
                    if (event.key.code == sf::Keyboard::W) player1.move(0, -7);
                    if (event.key.code == sf::Keyboard::S) player1.move(0, 7);
                    if (event.key.code == sf::Keyboard::A) player1.move(-7, 0);
                    if (event.key.code == sf::Keyboard::D) player1.move(7, 0);
                    if (event.key.code == sf::Keyboard::Space) player1.shoot();
                }
                if (player2.isAlive) {
                    if (event.key.code == sf::Keyboard::Up) player2.move(0, -7);
                    if (event.key.code == sf::Keyboard::Down) player2.move(0, 7);
                    if (event.key.code == sf::Keyboard::Left) player2.move(-7, 0);
                    if (event.key.code == sf::Keyboard::Right) player2.move(7, 0);
                    if (event.key.code == sf::Keyboard::Return) player2.shoot();
                }
                if (player3.isAlive) {
                    if (event.key.code == sf::Keyboard::I) player3.move(0, -7);
                    if (event.key.code == sf::Keyboard::K) player3.move(0, 7);
                    if (event.key.code == sf::Keyboard::J) player3.move(-7, 0);
                    if (event.key.code == sf::Keyboard::L) player3.move(7, 0);
                    if (event.key.code == sf::Keyboard::RShift) player3.shoot();
                }
                if (player4.isAlive) {
                    if (event.key.code == sf::Keyboard::T) player4.move(0, -7);
                    if (event.key.code == sf::Keyboard::G) player4.move(0, 7);
                    if (event.key.code == sf::Keyboard::F) player4.move(-7, 0);
                    if (event.key.code == sf::Keyboard::H) player4.move(7, 0);
                    if (event.key.code == sf::Keyboard::Y) player4.shoot();
                }
            }
        }

        // Update bullets and AI movement for Player vs Computer mode
        if (isPlayerVsComputer && !gameOver) {
            player1.updateBullets();
            computerMoveAndShoot(player2);
            player2.updateBullets();
            computerMoveAndShoot(player3);
            player3.updateBullets();
            computerMoveAndShoot(player4);
            player4.updateBullets();
        }

        // Check for collisions between bullets and players
        for (Player* shooter : players) {
            for (auto& bullet : shooter->bullets) {
                for (Player* target : players) {
                    if (target != shooter && target->isAlive && checkCollision(*target, bullet)) {
                        target->isAlive = false;  // "Destroy" the target
                    }
                }
            }
        }

        // Count alive players and display "Game Over" if only one remains
 int aliveCount = 0;
Player* winner = nullptr; // Track the winning player

for (Player* player : players) {
    if (player->isAlive) {
        aliveCount++;
        if (aliveCount == 1) {
            winner = player; // Assign winner if only one player is alive
        }
    }
}
if (aliveCount <= 1 && !gameOver) {
    gameOver = true;

    if (winner) {
    // Identify the index of the winning player
    int winnerIndex = 1;
    for (size_t i = 0; i < players.size(); ++i) {
        if (players[i] == winner) {
            winnerIndex = i + 1; // Player indices start at 1
            break;
        }
    }
    std::cout << "Game Over! Player " << winnerIndex << " wins!\n";
} else {
    std::cout << "Game Over! No winner.\n";
}
}
        // Update for Player vs Player mode
        if (isPlayerVsPlayer && !gameOver) {
            player1.updateBullets();
            player2.updateBullets();
            player3.updateBullets();
            player4.updateBullets();

            for (auto& bullet : player1.bullets) {
                if (checkCollision(player2, bullet) || checkCollision(player3, bullet) || checkCollision(player4, bullet)) {
                    gameOver = true;
                    std::cout << "Game Over! Player 1 hit another player.\n";
                    break;
                }
            }
            for (auto& bullet : player2.bullets) {
                if (checkCollision(player1, bullet) || checkCollision(player3, bullet) || checkCollision(player4, bullet)) {
                    gameOver = true;
                    std::cout << "Game Over! Player 2 hit another player.\n";
                    break;
                }
            }
            for (auto& bullet : player3.bullets) {
                if (checkCollision(player1, bullet) || checkCollision(player2, bullet) || checkCollision(player4, bullet)) {
                    gameOver = true;
                    std::cout << "Game Over! Player 3 hit another player.\n";
                    break;
                }
            }
            for (auto& bullet : player4.bullets) {
                if (checkCollision(player1, bullet) || checkCollision(player2, bullet) || checkCollision(player3, bullet)) {
                    gameOver = true;
                    std::cout << "Game Over! Player 4 hit another player.\n";
                    break;
                }
            }
        }



       // Render the game
window.clear();
renderCarGameBackground(window,SCREEN_WIDTH,SCREEN_HEIGHT);
if (!gameOver) {
    for (Player* player : players) {
        if (player->isAlive) player->draw(window);
    }// Draw "YOU" text above player1
        sf::Text youText("YOU", font, 20);
        youText.setFillColor(sf::Color::White);
        youText.setPosition(player1.carBody.getPosition().x + player1.carBody.getSize().x / 4, 
                            player1.carBody.getPosition().y - 40);

        if (player1.isAlive) {
            window.draw(youText);
        }
} else {
    sf::Text gameOverText("Game Over!", font, 50);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(300, 200);
    window.draw(gameOverText);

    if (winner) {
    int winnerIndex = 1;
    for (size_t i = 0; i < players.size(); ++i) {
        if (players[i] == winner) {
            winnerIndex = i + 1;
            break;
        }
    }

    sf::Text winnerText("Winner: Player " + std::to_string(winnerIndex), font, 30);
    winnerText.setFillColor(sf::Color::White);
    winnerText.setPosition(300, 300);
    window.draw(winnerText);
} else {
        sf::Text noWinnerText("No winner.", font, 30);
        noWinnerText.setFillColor(sf::Color::White);
        noWinnerText.setPosition(300, 300);
        window.draw(noWinnerText);
    }
}
window.display();
    }

}


// Main function
int main() {
    sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Game Selector");

    // Show login/registration screen
    if (!loginScreen(window)) return 0;

    // Display game selection menu
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Failed to load font.\n";
        return -1;
    }

    sf::Text choiceText("Press 'C' for Car Shooting Game\nPress 'S' for Snake Game", font, 30);
    choiceText.setPosition(150, 250);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::C) {
                    window.close(); // Close the selector screen
                    runCarShootingGame(); // Start Car Shooting Game
                } else if (event.key.code == sf::Keyboard::S) {
                    window.close(); // Close the selector screen
                    runSnakeGame(); // Start Snake Game
                }
            }
        }

        window.clear();
        window.draw(choiceText);
        window.display();
    }

    return 0;
}













Player. h

#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include <vector>

class Player {
public:
    sf::RectangleShape carBody;
    sf::RectangleShape carRoof;
    sf::CircleShape frontLeftWheel, frontRightWheel, backLeftWheel, backRightWheel;
    sf::CircleShape frontLeftLight, frontRightLight, backLeftLight, backRightLight;
    std::vector<sf::CircleShape> bullets;
    bool isAlive = true;
    sf::Vector2f direction = {1, 0}; // Default direction to the right

    Player(float x, float y, sf::Color color) {
        // Main car body
        carBody.setSize(sf::Vector2f(50, 20));
        carBody.setFillColor(color);
        carBody.setPosition(x, y);

        // Roof of the card
        carRoof.setSize(sf::Vector2f(30, 10));
        carRoof.setFillColor(sf::Color(color.r - 50, color.g - 50, color.b - 50));
        carRoof.setPosition(x + 10, y - 10);

        // Wheels (4 small circles)
        frontLeftWheel.setRadius(5);
        frontLeftWheel.setFillColor(sf::Color::Black);

        frontRightWheel.setRadius(5);
        frontRightWheel.setFillColor(sf::Color::Black);

        backLeftWheel.setRadius(5);
        backLeftWheel.setFillColor(sf::Color::Black);

        backRightWheel.setRadius(5);
        backRightWheel.setFillColor(sf::Color::Black);

        // Lights (small circles for headlights and taillights)
        frontLeftLight.setRadius(2);
        frontLeftLight.setFillColor(sf::Color::Yellow);

        frontRightLight.setRadius(2);
        frontRightLight.setFillColor(sf::Color::Yellow);

        backLeftLight.setRadius(2);
        backLeftLight.setFillColor(sf::Color::Red);

        backRightLight.setRadius(2);
        backRightLight.setFillColor(sf::Color::Red);

        updateParts(); // Position wheels and lights based on the car's position
    }

    void updateParts() {
        frontLeftWheel.setPosition(carBody.getPosition().x + 5, carBody.getPosition().y + 15);
        frontRightWheel.setPosition(carBody.getPosition().x + 35, carBody.getPosition().y + 15);
        backLeftWheel.setPosition(carBody.getPosition().x + 5, carBody.getPosition().y - 5);
        backRightWheel.setPosition(carBody.getPosition().x + 35, carBody.getPosition().y - 5);

        // Position the lights
        frontLeftLight.setPosition(carBody.getPosition().x + 2, carBody.getPosition().y + 18);
        frontRightLight.setPosition(carBody.getPosition().x + 46, carBody.getPosition().y + 18);
        backLeftLight.setPosition(carBody.getPosition().x + 2, carBody.getPosition().y - 5);
        backRightLight.setPosition(carBody.getPosition().x + 46, carBody.getPosition().y - 5);
    }

    void move(float dx, float dy) {
        carBody.move(dx, dy);
        carRoof.move(dx, dy);
        direction = {dx, dy}; // Update the current direction
        updateParts();
    }

    void draw(sf::RenderWindow& window) {
        window.draw(carBody);
        window.draw(carRoof);
        window.draw(frontLeftWheel);
        window.draw(frontRightWheel);
        window.draw(backLeftWheel);
        window.draw(backRightWheel);
        window.draw(frontLeftLight);
        window.draw(frontRightLight);
        window.draw(backLeftLight);
        window.draw(backRightLight);

        for (auto& bullet : bullets) {
            window.draw(bullet);
        }
    }

    void shoot() {
        sf::CircleShape bullet(3);  // Create a bullet with radius 3
        bullet.setFillColor(sf::Color::White);
        bullet.setPosition(carBody.getPosition().x + carBody.getSize().x / 2, carBody.getPosition().y + carBody.getSize().y / 2);
        bullets.push_back(bullet);
    }

    void updateBullets() {
        for (auto& bullet : bullets) {
            bullet.move(direction * 1.0f); // Move bullet in the current direction at a speed of 1.0f
        }
    }
};

#endif // PLAYER_H
