#include "SfmlView.h"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <optional>
#include <stdexcept>
#include <string>

namespace {
const int MAX_WINDOW_WIDTH  = 1400;
const int MAX_WINDOW_HEIGHT = 900;
const int MIN_DELAY_MS = 10;
const int MAX_DELAY_MS = 2000;

const sf::Color BACKGROUND_COLOR(20, 20, 20);
const sf::Color ALIVE_COLOR(240, 240, 240);
const sf::Color OBSTACLE_ALIVE_COLOR(255, 160, 0);
const sf::Color OBSTACLE_DEAD_COLOR(110, 40, 40);
const sf::Color GRID_LINE_COLOR(45, 45, 45);

void addSquare(sf::VertexArray& vertices, float x, float y, float size, sf::Color color) {
    const sf::Vector2f a{x, y};
    const sf::Vector2f b{x + size, y};
    const sf::Vector2f c{x + size, y + size};
    const sf::Vector2f d{x, y + size};
    vertices.append(sf::Vertex{a, color});
    vertices.append(sf::Vertex{b, color});
    vertices.append(sf::Vertex{c, color});
    vertices.append(sf::Vertex{a, color});
    vertices.append(sf::Vertex{c, color});
    vertices.append(sf::Vertex{d, color});
}
} 

SfmlView::SfmlView(int size, int delay) : cellSize(size), delayMs(delay) {
    if (cellSize <= 0) {
        throw std::invalid_argument("SfmlView : taille de cellule invalide");
    }
    delayMs = std::clamp(delayMs, MIN_DELAY_MS, MAX_DELAY_MS);
}

void SfmlView::run(Game& game) {
    const Grid& grid = game.getGrid();

    
    cellSize = std::max(1, std::min({cellSize, MAX_WINDOW_WIDTH / grid.getCols(),
                                     MAX_WINDOW_HEIGHT / grid.getRows()}));
    const unsigned width  = static_cast<unsigned>(grid.getCols() * cellSize);
    const unsigned height = static_cast<unsigned>(grid.getRows() * cellSize);

    sf::RenderWindow window(sf::VideoMode({width, height}), "Jeu de la vie",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    sf::Clock clock;
    while (window.isOpen()) {
        handleEvents(window, game);

        
        if (!paused && !game.isFinished() && clock.getElapsedTime().asMilliseconds() >= delayMs) {
            game.step();
            clock.restart();
        }

        updateTitle(window, game);
        render(window, game.getGrid());
    }
}

void SfmlView::handleEvents(sf::RenderWindow& window, Game& game) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            switch (key->code) {
                case sf::Keyboard::Key::Escape:
                    window.close();
                    break;
                case sf::Keyboard::Key::Space:
                    paused = !paused;
                    break;
                case sf::Keyboard::Key::Up:
                case sf::Keyboard::Key::Add:
                    delayMs = std::max(MIN_DELAY_MS, delayMs / 2);      
                    break;
                case sf::Keyboard::Key::Down:
                case sf::Keyboard::Key::Subtract:
                    delayMs = std::min(MAX_DELAY_MS, delayMs * 2);      
                    break;
                case sf::Keyboard::Key::N:
                    if (paused) game.step();                           
                    break;
                default:
                    break;
            }
        }
        else if (const auto* text = event->getIf<sf::Event::TextEntered>()) {
            
            if (text->unicode < 128) {
                const char c = static_cast<char>(text->unicode);
                if (c != 'n' && c != 'N' && patterns.has(c)) {
                    const sf::Vector2i mouse = sf::Mouse::getPosition(window);
                    game.placePattern(patterns.get(c), mouse.y / cellSize, mouse.x / cellSize);
                }
            }
        }
    }
}

void SfmlView::render(sf::RenderWindow& window, const Grid& grid) const {
    window.clear(BACKGROUND_COLOR);

    
    sf::VertexArray cells(sf::PrimitiveType::Triangles);
    const float size = static_cast<float>(cellSize);
    const float inner = cellSize > 4 ? size - 1.f : size;       

    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            const Cell& cell = grid.getCell(r, c);
            const float x = static_cast<float>(c) * size;
            const float y = static_cast<float>(r) * size;
            if (cell.isObstacle()) {
                addSquare(cells, x, y, inner, cell.isAlive() ? OBSTACLE_ALIVE_COLOR : OBSTACLE_DEAD_COLOR);
            } else if (cell.isAlive()) {
                addSquare(cells, x, y, inner, ALIVE_COLOR);
            } else if (cellSize > 4) {
                addSquare(cells, x, y, inner, GRID_LINE_COLOR);
            }
        }
    }

    window.draw(cells);
    window.display();
}

void SfmlView::updateTitle(sf::RenderWindow& window, const Game& game) const {
    std::string title = "Jeu de la vie - iteration " + std::to_string(game.getIteration()) +
                        " - delai " + std::to_string(delayMs) + " ms";
    if (game.isStable())        title += " - STABLE";
    else if (game.isFinished()) title += " - TERMINE";
    else if (paused)            title += " - PAUSE";
    window.setTitle(title);
}
