#include <iostream>
#include <chrono>
#include <algorithm>
#include <random>
#include <vector>
#include <SFML/Graphics.hpp>
#include "board.h"
#include "resource.h"

Board::Board(int num_row, int num_col, int num_bombs)
    : resource(new Resource()),
      restart_sprite(resource->Restart()),
      laser_sprite(resource->Laser())
{
    rows = num_row;
    cols = num_col;
    bombs = num_bombs;
    lost = false;
    won = false;

    matrix = new Square*[num_col*num_row];

    for (int y = 0; y < num_row; y++) {
        for (int x = 0; x < num_col; x++) {
            matrix[y*num_col + x] = new Square(
                MARGIN + y*(SQUARE_WIDTH+BETWEEN),
                MARGIN + x*(SQUARE_WIDTH+BETWEEN),
                SQUARE_WIDTH,
                SQUARE_WIDTH,
                resource
            );
        }
    }

    PrepareBoard();

    restart_sprite.setScale({3.5f, 3.5f});
    restart_sprite.setPosition({MARGIN, MARGIN + HEIGHT*(SQUARE_WIDTH+BETWEEN) + BETWEEN + PANEL_PADDING});
    restart_bound = restart_sprite.getGlobalBounds();

    laser_sprite.setScale({
        4.0f,
        float(WINDOW_HEIGHT / laser_sprite.getTextureRect().size.y) + 1.0f
    });
    laser_sprite.setPosition({
        -float(laser_sprite.getTextureRect().size.x),
        0.0f
    });

    laser_rect = sf::IntRect({0, 0}, {10, 100});
}

Board::~Board(){
    delete resource;

    for (int y = 0; y < GetRows(); y++) {
        for (int x = 0; x < GetCols(); x++) {
            delete GetSquare(y, x);
        }
    }

    delete [] matrix;
}

int Board::GetRows(){
    return rows;
}

int Board::GetCols(){
    return cols;
}

Square* Board::GetSquare(int row, int col){
    return matrix[row*GetCols() + col];
}

void Board::PrepareBoard(){
    // Place bombs randomly
    std::vector<int> lst(GetCols()*GetRows(), 0);

    for (int i = 0; i < bombs; i++){
        lst[i] = 1;
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(lst.begin(), lst.end(), gen);

    for (int i = 0; i < GetRows()*GetCols(); i++){
        if (lst[i] == 1){
            matrix[i]->SetBomb();
        }
    }

    // Connect Squares
    Square* square;
    Square** neighbours;

    for (int y = 0; y < GetRows(); y++){
        for (int x = 0; x < GetCols(); x++){
            square = GetSquare(y, x);
            neighbours = square->GetNeighbours();

            int near_bombs = 0;
            int cnt = 0;

            for (int i = -1; i < 2; i++){
                for (int j = -1; j < 2; j++){
                    if (i == 0 && j == 0){
                        continue;
                    } else if (y+i < 0 || y+i > GetRows()-1 || x+j < 0 || x+j > GetCols()-1){
                        neighbours[cnt] = NULL;
                    } else {
                        neighbours[cnt] = GetSquare(y+i, x+j);

                        if (GetSquare(y+i, x+j)->IsBomb()){
                            near_bombs++;
                        }
                    }

                    cnt++;
                }
            }

            square->SetNearBombs(near_bombs);
        }
    }
}

void Board::PrintBoard(){
    for (int y = 0; y < GetRows(); y++){
        for (int x = 0; x < GetCols(); x++){
            std::cout << GetSquare(y, x)->GetBomb();
        }

        std::cout << "\n";
    }
}

bool Board::Restart(sf::RenderWindow &window, sf::Event &event){
    sf::Vector2i mouse_position = sf::Mouse::getPosition(window);

    if (restart_bound.contains({
        static_cast<float>(mouse_position.x),
        static_cast<float>(mouse_position.y)
    })){
        if (const auto* mouseReleased = event.getIf<sf::Event::MouseButtonReleased>();
            mouseReleased && mouseReleased->button == sf::Mouse::Button::Left){
            return true;
        }

        restart_sprite.setColor(COLOR_FADE);
    } else {
        restart_sprite.setColor(COLOR_NO_FADE);
    }

    window.draw(restart_sprite);

    return false;
}

void Board::Laser(sf::RenderWindow &window){
    if (clock.getElapsedTime().asSeconds() > 0.05f){
        laser_rect.position.x += 10;
        laser_sprite.move({3.0f, 0.0f});

        if (laser_rect.position.x > 40){
            laser_rect.position.x = 0;
        }

        clock.restart();
    }

    laser_sprite.setTextureRect(laser_rect);

    if (laser_sprite.getPosition().x > window.getSize().x) {}
    else {
        window.draw(laser_sprite);
    }
}

bool Board::Draw(sf::RenderWindow &window){
    int open;

    // Panel framing the grid of squares
    sf::RectangleShape panel({
        static_cast<float>(cols*(SQUARE_WIDTH+BETWEEN) - BETWEEN + 2*PANEL_PADDING),
        static_cast<float>(rows*(SQUARE_WIDTH+BETWEEN) - BETWEEN + 2*PANEL_PADDING)
    });
    panel.setPosition({MARGIN - PANEL_PADDING, MARGIN - PANEL_PADDING});
    panel.setFillColor(COLOR_PANEL);
    panel.setOutlineColor(COLOR_PANEL_EDGE);
    panel.setOutlineThickness(-1.0f);

    while (window.isOpen()){
        window.clear(COLOR_BACKGROUND);
        window.draw(panel);

        sf::Event event = sf::Event::Closed{};

        while (const auto polledEvent = window.pollEvent()){
            event = *polledEvent;

            if (event.is<sf::Event::Closed>())
                window.close();
        }

        open = 0;

        for (int y = 0; y < GetRows(); y++){
            for (int x = 0; x < GetCols(); x++){
                GetSquare(y, x)->Draw(window, lost, won, event);

                if (GetSquare(y, x)->IsOpen() && GetSquare(y, x)->IsBomb()) {
                    lost = true;
                }

                if (GetSquare(y, x)->IsOpen()){
                    open++;
                }

                if (open == GetCols()*GetRows() - bombs && !lost){
                    won = true;
                }

                if (lost && GetSquare(y, x)->IsBomb()) {
                    GetSquare(y, x)->Explosion(window);
                }
            }
        }

        if (Restart(window, event)) {
            return true;
        }

        if (won){
            Laser(window);
        }

        window.display();
    }

    return false;
}