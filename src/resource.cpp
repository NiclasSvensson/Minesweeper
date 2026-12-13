#include <SFML/Graphics.hpp>
#include <filesystem>
#include <iostream>
#include "resource.h"

Resource::Resource() {
    if (!texture_empty.loadFromFile(path + "../assets/Empty.png"))
        std::cerr << "Failed to load Empty.png\n";

    if (!texture_bomb.loadFromFile(path + "../assets/bomb.png"))
        std::cerr << "Failed to load bomb.png\n";

    if (!texture_hidden_bomb.loadFromFile(path + "../assets/hiddenbomb.png"))
        std::cerr << "Failed to load hiddenbomb.png\n";

    if (!texture_explosion.loadFromFile(path + "../assets/explosion.png"))
        std::cerr << "Failed to load explosion.png\n";

    if (!texture_laser.loadFromFile(path + "../assets/laser.png"))
        std::cerr << "Failed to load laser.png\n";

    if (!texture_flag.loadFromFile(path + "../assets/flag.png"))
        std::cerr << "Failed to load flag.png\n";

    if (!texture_correct.loadFromFile(path + "../assets/correct.png"))
        std::cerr << "Failed to load correct.png\n";

    if (!texture_restart.loadFromFile(path + "../assets/restart.png"))
        std::cerr << "Failed to load restart.png\n";

    if (!texture_zero.loadFromFile(path + "../assets/zero.png"))
        std::cerr << "Failed to load zero.png\n";

    if (!texture_one.loadFromFile(path + "../assets/one.png"))
        std::cerr << "Failed to load one.png\n";

    if (!texture_two.loadFromFile(path + "../assets/two.png"))
        std::cerr << "Failed to load two.png\n";

    if (!texture_three.loadFromFile(path + "../assets/three.png"))
        std::cerr << "Failed to load three.png\n";

    if (!texture_four.loadFromFile(path + "../assets/four.png"))
        std::cerr << "Failed to load four.png\n";

    if (!texture_five.loadFromFile(path + "../assets/five.png"))
        std::cerr << "Failed to load five.png\n";

    if (!texture_six.loadFromFile(path + "../assets/six.png"))
        std::cerr << "Failed to load six.png\n";

    if (!texture_seven.loadFromFile(path + "../assets/seven.png"))
        std::cerr << "Failed to load seven.png\n";

    if (!texture_eight.loadFromFile(path + "../assets/eight.png"))
        std::cerr << "Failed to load eight.png\n";
}

sf::Texture& Resource::EmptySquare(){
    return texture_empty;
}

sf::Texture& Resource::Bomb(){
    return texture_bomb;
}

sf::Texture& Resource::HiddenBomb(){
    return texture_hidden_bomb;
}

sf::Texture& Resource::Explosion(){
    return texture_explosion;
}

sf::Texture& Resource::Laser(){
    return texture_laser;
}

sf::Texture& Resource::Flag(){
    return texture_flag;
}

sf::Texture& Resource::Correct(){
    return texture_correct;
}

sf::Texture& Resource::Restart(){
    return texture_restart;
}

sf::Texture& Resource::Zero(){
    return texture_zero;
}

sf::Texture& Resource::One(){
    return texture_one;
}

sf::Texture& Resource::Two(){
    return texture_two;
}

sf::Texture& Resource::Three(){
    return texture_three;
}

sf::Texture& Resource::Four(){
    return texture_four;
}

sf::Texture& Resource::Five(){
    return texture_five;
}

sf::Texture& Resource::Six(){
    return texture_six;
}

sf::Texture& Resource::Seven(){
    return texture_seven;
}

sf::Texture& Resource::Eight(){
    return texture_eight;
}