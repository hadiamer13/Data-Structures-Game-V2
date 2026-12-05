#include <SFML/Graphics.hpp>

#include "./Assets.h"
#include "./Theme.h"
#include "./UIManager.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode(Theme::WindowWidth, Theme::WindowHeight),
        "Vault Heist: The Escape Network", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(Theme::FrameLimit);

    Assets assets;
    if (!assets.loadAll())
    {
        return 1;
    }

    UIManager ui;
    ui.start(&window, &assets);

    sf::Clock frameClock;
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            else
            {
                ui.handleEvent(event);
            }
        }

        float dt = frameClock.restart().asSeconds();
        if (dt > 0.05f)
        {
            dt = 0.05f;
        }
        ui.update(dt);

        window.clear(Theme::Background);
        ui.draw(window);
        window.display();
    }

    return 0;
}
