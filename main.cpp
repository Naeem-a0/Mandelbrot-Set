#include "ComplexPlane.h"

#include <SFML/Graphics.hpp>
#include <iostream>

// Partner: Add your partner's name here before submitting, if applicable.
int main()
{
    const sf::VideoMode desktop = sf::VideoMode::getDesktopMode();

    // Half-resolution rendering keeps the per-pixel Mandelbrot calculation
    // responsive while still using the desktop's aspect ratio.
    const unsigned int width = desktop.width / 2;
    const unsigned int height = desktop.height / 2;

    sf::RenderWindow window(
        sf::VideoMode(width, height),
        "Mandelbrot Set",
        sf::Style::Titlebar | sf::Style::Close
    );

    window.setFramerateLimit(60);

    ComplexPlane complexPlane(static_cast<int>(width),
                              static_cast<int>(height));

    sf::Font font;
    bool fontLoaded = false;

    const char* fontPaths[] = {
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/freefont/FreeSans.ttf"
    };

    for (const char* path : fontPaths)
    {
        if (font.loadFromFile(path))
        {
            fontLoaded = true;
            break;
        }
    }

    sf::Text text;
    if (fontLoaded)
    {
        text.setFont(font);
        text.setCharacterSize(16);
        text.setFillColor(sf::Color::White);
        text.setPosition(10.0f, 10.0f);
    }
    else
    {
        std::cerr << "Warning: Could not load a system font. "
                  << "The Mandelbrot display will still run, "
                  << "but coordinate text will not be shown.\n";
    }

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed)
            {
                const sf::Vector2i mousePixel =
                    sf::Mouse::getPosition(window);

                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    complexPlane.zoomIn();
                    complexPlane.setCenter(mousePixel);
                }
                else if (event.mouseButton.button == sf::Mouse::Right)
                {
                    complexPlane.zoomOut();
                    complexPlane.setCenter(mousePixel);
                }
            }

            if (event.type == sf::Event::MouseMoved)
            {
                complexPlane.setMouseLocation(
                    sf::Vector2i(event.mouseMove.x, event.mouseMove.y)
                );
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
            window.close();

        complexPlane.updateRender();

        if (fontLoaded)
            complexPlane.loadText(text);

        window.clear(sf::Color::Black);
        window.draw(complexPlane);

        if (fontLoaded)
            window.draw(text);

        window.display();
    }

    return 0;
}
