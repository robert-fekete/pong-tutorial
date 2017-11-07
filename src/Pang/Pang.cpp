// Pang.cpp : Defines the entry point for the console application.
//

#include "SFML/Graphics.hpp"


int main(int argc, char** argv)
{
    sf::RenderWindow renderWindow(sf::VideoMode(640, 480), "Hello SFML");
    while (true) {
        renderWindow.clear();
        renderWindow.display();
    }
}