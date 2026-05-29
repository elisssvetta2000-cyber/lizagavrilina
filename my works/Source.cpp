#include <SFML/Graphics.hpp>
#include <optional>
#include <cstdlib>
#include <ctime>

using namespace sf;

struct Point
{
    int x;
    int y;
};

// Размеры из методички (столкновения: 50×70 у doodle, 68×14 у platform)
constexpr unsigned GAME_WIDTH = 400;
constexpr unsigned GAME_HEIGHT = 533;

constexpr float DOODLE_WIDTH = 50.f;
constexpr float DOODLE_HEIGHT = 70.f;
constexpr float PLATFORM_WIDTH = 68.f;
constexpr float PLATFORM_HEIGHT = 14.f;

// Если PNG другого размера — подгоняем под игру (в уроке картинки уже нужного размера)
void fitSprite(Sprite& sprite, float targetWidth, float targetHeight)
{
    const Texture& texture = sprite.getTexture();
    const Vector2u texSize = texture.getSize();

    const float scaleX = targetWidth / static_cast<float>(texSize.x);
    const float scaleY = targetHeight / static_cast<float>(texSize.y);

    sprite.setScale(Vector2f(scaleX, scaleY));
}

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    RenderWindow app(VideoMode({ GAME_WIDTH, GAME_HEIGHT }), "Doodle Game!");
    app.setFramerateLimit(60);

    Texture tBackground;
    Texture tPlatform;
    Texture tDoodle;

    if (!tBackground.loadFromFile("images/background.png"))
        return -1;

    if (!tPlatform.loadFromFile("images/platform.png"))
        return -1;

    if (!tDoodle.loadFromFile("images/doodle.png"))
        return -1;

    Sprite sBackground(tBackground);
    Sprite sPlatform(tPlatform);
    Sprite sDoodle(tDoodle);

    fitSprite(sBackground, static_cast<float>(GAME_WIDTH), static_cast<float>(GAME_HEIGHT));
    fitSprite(sDoodle, DOODLE_WIDTH, DOODLE_HEIGHT);
    fitSprite(sPlatform, PLATFORM_WIDTH, PLATFORM_HEIGHT);

    Point platform[20];

    for (int i = 0; i < 10; i++)
    {
        platform[i].x = rand() % static_cast<int>(GAME_WIDTH);
        platform[i].y = rand() % static_cast<int>(GAME_HEIGHT);
    }

    int x = 100;
    int y = 100;
    int h = 200;

    float dy = 0;

    while (app.isOpen())
    {
        while (const std::optional event = app.pollEvent())
        {
            if (event->is<Event::Closed>())
                app.close();
        }

        // Этап 4: управление
        if (Keyboard::isKeyPressed(Keyboard::Key::Right))
            x += 3;

        if (Keyboard::isKeyPressed(Keyboard::Key::Left))
            x -= 3;

        // Этап 9: выход за края экрана
        if (x > static_cast<int>(GAME_WIDTH))
            x = -50;

        if (x < -50)
            x = static_cast<int>(GAME_WIDTH);

        // Этап 5: гравитация
        dy += 0.2f;
        y += static_cast<int>(dy);

        if (y > 500)
            dy = -10;

        // Этап 8: прокрутка
        if (y < h)
        {
            y = h;

            for (int i = 0; i < 10; i++)
            {
                platform[i].y = platform[i].y - static_cast<int>(dy);

                if (platform[i].y > static_cast<int>(GAME_HEIGHT))
                {
                    platform[i].y = 0;
                    platform[i].x = rand() % static_cast<int>(GAME_WIDTH);
                }
            }
        }

        // Этап 7: прыжок от платформ
        for (int i = 0; i < 10; i++)
        {
            if ((x + static_cast<int>(DOODLE_WIDTH) > platform[i].x) &&
                (x + 20 < platform[i].x + static_cast<int>(PLATFORM_WIDTH)) &&
                (y + static_cast<int>(DOODLE_HEIGHT) > platform[i].y) &&
                (y + static_cast<int>(DOODLE_HEIGHT) < platform[i].y + static_cast<int>(PLATFORM_HEIGHT)) &&
                (dy > 0))
            {
                dy = -10;
            }
        }

        sDoodle.setPosition(Vector2f(
            static_cast<float>(x),
            static_cast<float>(y)
        ));

        app.clear();

        app.draw(sBackground);
        app.draw(sDoodle);

        for (int i = 0; i < 10; i++)
        {
            sPlatform.setPosition(Vector2f(
                static_cast<float>(platform[i].x),
                static_cast<float>(platform[i].y)
            ));

            app.draw(sPlatform);
        }

        app.display();
    }

    return 0;
}
