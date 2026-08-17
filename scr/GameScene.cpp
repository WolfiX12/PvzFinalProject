#include "../include/GameScene.hp"

#include "../include/SceneManager.hpp"
#include "../include/SoundManager.hpp"
#include "../include/MenuScene.hp"

#include <iostream>
#include <algorithm>
#include <cmath>


// =========================================================
// CONSTRUCTOR
// =========================================================

GameScene::GameScene(
    SceneManager* sm,
    SoundManager* snd
)
    : sceneMgr(sm),
      soundMgr(snd),
      backgroundSprite(backgroundTexture),
      previewSprite(peashooterTexture),
      gameOverText(font),
      plantButtonText(font),
      rng(std::random_device{}())
{
    // =====================================================
    // TEXTURES
    // =====================================================

    if (!backgroundTexture.loadFromFile(
        "assets/BG.png"
    )) {
        std::cerr
            << "Failed to load game background\n";
    }


    if (!peashooterTexture.loadFromFile(
        "assets/uis/peashooter.png"
    )) {
        std::cerr
            << "Failed to load peashooter texture\n";
    }


    if (!zombieTexture.loadFromFile(
        "assets/uis/zombie.png"
    )) {
        std::cerr
            << "Failed to load zombie texture\n";
    }


    // =====================================================
    // FONT
    // =====================================================

    if (!font.openFromFile(
        "assets/fonts/Arial.ttf"
    )) {
        std::cerr
            << "Failed to load font\n";
    }


    // =====================================================
    // BACKGROUND
    // =====================================================

    backgroundSprite.setTexture(
        backgroundTexture
    );


    // =====================================================
    // PREVIEW
    // =====================================================

    previewSprite.setTexture(
        peashooterTexture
    );


    // =====================================================
    // TEXT
    // =====================================================

    gameOverText.setString(
        "VI PROIGRAT HAHA\n\nPRESS ESC I POPROBYI OPYAT"
    );

    gameOverText.setCharacterSize(50);

    gameOverText.setFillColor(
        sf::Color::White
    );


    plantButtonText.setString(
        "PLACE"
    );

    plantButtonText.setCharacterSize(
        24
    );

    plantButtonText.setFillColor(
        sf::Color::White
    );
}


// =========================================================
// DESTRUCTOR
// =========================================================

GameScene::~GameScene()
{
}


// =========================================================
// ENTER
// =========================================================

void GameScene::onEnter()
{
    std::cout
        << "GameScene started!\n";


    restartGame();
}


// =========================================================
// EXIT
// =========================================================

void GameScene::onExit()
{
    std::cout
        << "GameScene exited!\n";
}


// =========================================================
// RESTART
// =========================================================

void GameScene::restartGame()
{
    plants.clear();
    zombies.clear();
    peas.clear();

    selectingPeashooter = false;

    previewValid = false;

    gameOver = false;

    zombieSpawnTimer = 0.f;
}


// =========================================================
// BOARD
// =========================================================

void GameScene::updateBoard(
    sf::RenderWindow& window
)
{
    const sf::Vector2u size =
        window.getSize();

    const float width =
        static_cast<float>(size.x);

    const float height =
        static_cast<float>(size.y);


    // Поле занимает примерно 80% экрана
    boardPosition = {
        width * 0.20f,
        height * 0.20f
    };


    const float boardWidth =
        width * 0.75f;

    const float boardHeight =
        height * 0.70f;


    cellSize = {
        boardWidth / static_cast<float>(COLS),
        boardHeight / static_cast<float>(ROWS)
    };
}


// =========================================================
// CELL CENTER
// =========================================================

sf::Vector2f GameScene::cellCenter(
    int row,
    int col
) const
{
    return {
        boardPosition.x +
            cellSize.x *
            (static_cast<float>(col) + 0.5f),

        boardPosition.y +
            cellSize.y *
            (static_cast<float>(row) + 0.5f)
    };
}


// =========================================================
// OCCUPIED
// =========================================================

bool GameScene::isCellOccupied(
    int row,
    int col
) const
{
    for (const auto& plant : plants) {

        if (
            plant->alive &&
            plant->row == row &&
            plant->col == col
        ) {
            return true;
        }
    }

    return false;
}


// =========================================================
// PREVIEW
// =========================================================
void GameScene::updatePreview(
    sf::RenderWindow& window
)
{
    if (!selectingPeashooter) {
        previewValid = false;
        return;
    }

    // =====================================================
    // TEXTURE
    // =====================================================

    const sf::Vector2u textureSize =
        peashooterTexture.getSize();

    if (
        textureSize.x == 0 ||
        textureSize.y == 0
    ) {
        previewValid = false;
        return;
    }


    // =====================================================
    // MOUSE
    // =====================================================

    const sf::Vector2i mousePixel =
        sf::Mouse::getPosition(window);

    const sf::Vector2f mousePosition = {
        static_cast<float>(mousePixel.x),
        static_cast<float>(mousePixel.y)
    };


    // =====================================================
    // PREVIEW SPRITE
    // =====================================================

    previewSprite.setTexture(
        peashooterTexture,
        true
    );

    previewSprite.setOrigin({
        static_cast<float>(textureSize.x) / 2.f,
        static_cast<float>(textureSize.y) / 2.f
    });


    const float targetSize =
        std::min(
            cellSize.x,
            cellSize.y
        ) * 0.75f;


    const float scale =
        targetSize /
        static_cast<float>(
            std::max(
                textureSize.x,
                textureSize.y
            )
        );


    previewSprite.setScale({
        scale,
        scale
    });


    // =====================================================
    // КЛЕТКА ПОД МЫШЬЮ
    // =====================================================

    const float localX =
        mousePosition.x -
        boardPosition.x;

    const float localY =
        mousePosition.y -
        boardPosition.y;


    const int col =
        static_cast<int>(
            std::floor(
                localX / cellSize.x
            )
        );

    const int row =
        static_cast<int>(
            std::floor(
                localY / cellSize.y
            )
        );


    // =====================================================
    // МЫШЬ НЕ НА ПОЛЕ
    // =====================================================

    if (
        row < 0 ||
        row >= ROWS ||
        col < 0 ||
        col >= COLS
    ) {
        previewValid = false;

        // Пока мышь вне поля —
        // показываем превью прямо под мышью
        previewSprite.setPosition(
            mousePosition
        );

        previewSprite.setColor(
            sf::Color(
                255,
                255,
                255,
                130
            )
        );

        return;
    }


    // =====================================================
    // ЗАПОМИНАЕМ КЛЕТКУ
    // =====================================================

    previewRow = row;
    previewCol = col;


    // =====================================================
    // ПРОВЕРЯЕМ КЛЕТКУ
    // =====================================================

    previewValid =
        !isCellOccupied(
            row,
            col
        );


    // =====================================================
    // ПРЕВЬЮ В ЦЕНТРЕ КЛЕТКИ
    // =====================================================

    previewSprite.setPosition(
        cellCenter(
            row,
            col
        )
    );


    // =====================================================
    // ЦВЕТ
    // =====================================================

    if (previewValid) {

        previewSprite.setColor(
            sf::Color(
                255,
                255,
                255,
                130
            )
        );

    } else {

        previewSprite.setColor(
            sf::Color(
                255,
                80,
                80,
                120
            )
        );
    }
}

// =========================================================
// PLACE PLANT
// =========================================================

void GameScene::placePeashooter(
    int row,
    int col
)
{
    if (
        row < 0 ||
        row >= ROWS ||
        col < 0 ||
        col >= COLS
    ) {
        return;
    }


    if (
        isCellOccupied(
            row,
            col
        )
    ) {
        return;
    }


    auto plant =
        std::make_unique<PlantData>(
            row,
            col,
            peashooterTexture
        );


    const sf::Vector2u textureSize =
        peashooterTexture.getSize();


    const float targetSize =
        std::min(
            cellSize.x,
            cellSize.y
        ) * 0.75f;


    plant->sprite.setOrigin({
        textureSize.x / 2.f,
        textureSize.y / 2.f
    });


    plant->sprite.setScale({
        targetSize /
            static_cast<float>(
                textureSize.x
            ),

        targetSize /
            static_cast<float>(
                textureSize.y
            )
    });


    plant->sprite.setPosition(
        cellCenter(
            row,
            col
        )
    );


    plants.push_back(
        std::move(plant)
    );


    selectingPeashooter = false;

    previewValid = false;
}


// =========================================================
// SPAWN ZOMBIE
// =========================================================

void GameScene::spawnZombie()
{
    std::uniform_int_distribution<int>
        rowDistribution(
            0,
            ROWS - 1
        );


    const int row =
        rowDistribution(rng);


    const float x =
        boardPosition.x +
        cellSize.x * COLS +
        80.f;


    auto zombie =
        std::make_unique<ZombieData>(
            row,
            x,
            zombieTexture
        );


    const sf::Vector2u textureSize =
        zombieTexture.getSize();


    const float targetSize =
        std::min(
            cellSize.x,
            cellSize.y
        ) * 0.75f;


    zombie->sprite.setOrigin({
        textureSize.x / 2.f,
        textureSize.y / 2.f
    });


    zombie->sprite.setScale({
        targetSize /
            static_cast<float>(
                textureSize.x
            ),

        targetSize /
            static_cast<float>(
                textureSize.y
            )
    });


    zombie->sprite.setPosition({
        x,
        cellCenter(
            row,
            0
        ).y
    });


    zombies.push_back(
        std::move(zombie)
    );


    std::cout
        << "Zombie spawned!\n";
}


// =========================================================
// UPDATE ZOMBIES
// =========================================================

void GameScene::updateZombies(
    float dt
)
{
    for (auto& zombie : zombies) {

        if (!zombie->alive) {
            continue;
        }


        // Идёт влево
        zombie->x -=
            zombie->speed * dt;


        zombie->sprite.setPosition({
            zombie->x,
            cellCenter(
                zombie->row,
                0
            ).y
        });


        // Дошёл до края
        if (
            zombie->x <
            boardPosition.x - 50.f
        ) {

            loseGame();
            return;
        }
    }
}


// =========================================================
// UPDATE PLANTS
// =========================================================

void GameScene::updatePlants(
    float dt
)
{
    for (auto& plant : plants) {

        if (!plant->alive) {
            continue;
        }


        plant->shootTimer += dt;


        // Выстрел каждые 1.2 секунды
        if (
            plant->shootTimer >= 1.2f
        ) {

            ZombieData* target =
                nullptr;


            // Ищем ближайшего зомби
            for (auto& zombie : zombies) {

                if (
                    !zombie->alive ||
                    zombie->row != plant->row
                ) {
                    continue;
                }


                const float plantX =
                    cellCenter(
                        plant->row,
                        plant->col
                    ).x;


                if (
                    zombie->x > plantX
                ) {

                    if (
                        target == nullptr ||
                        zombie->x <
                        target->x
                    ) {
                        target =
                            zombie.get();
                    }
                }
            }


            if (target != nullptr) {

                PeaData pea(
                    plant->row,
                    {
                        plant->sprite.getPosition().x + 30.f,
                        plant->sprite.getPosition().y
                    }
                );

                peas.push_back(
                    pea
                );


                plant->shootTimer = 0.f;
            }
        }
    }
}


// =========================================================
// UPDATE PEAS
// =========================================================

void GameScene::updatePeas(
    float dt
)
{
    for (auto& pea : peas) {

        if (!pea.alive) {
            continue;
        }


        pea.position.x +=
            pea.speed * dt;


        pea.shape.setPosition(
            pea.position
        );


        if (
            pea.position.x >
            boardPosition.x +
            cellSize.x * COLS
        ) {

            pea.alive = false;
        }
    }
}


// =========================================================
// COLLISIONS
// =========================================================

void GameScene::checkCollisions()
{
    // =====================================================
    // PEAS -> ZOMBIES
    // =====================================================

    for (auto& pea : peas) {

        if (!pea.alive) {
            continue;
        }


        for (auto& zombie : zombies) {

            if (
                !zombie->alive ||
                zombie->row != pea.row
            ) {
                continue;
            }


            const float distance =
                std::abs(
                    zombie->x -
                    pea.position.x
                );


            if (distance < 35.f) {

                zombie->hp -=
                    pea.damage;


                pea.alive = false;


                if (zombie->hp <= 0.f) {

                    zombie->alive = false;

                    std::cout
                        << "Zombie killed!\n";
                }


                break;
            }
        }
    }


    // =====================================================
    // ZOMBIES -> PLANTS
    // =====================================================

    for (auto& zombie : zombies) {

        if (!zombie->alive) {
            continue;
        }


        for (auto& plant : plants) {

            if (
                !plant->alive ||
                plant->row != zombie->row
            ) {
                continue;
            }


            const float plantX =
                plant->sprite.getPosition().x;


            if (
                std::abs(
                    zombie->x -
                    plantX
                ) < 40.f
            ) {

                // Зомби сразу убивает растение
                plant->alive = false;


                std::cout
                    << "Peashooter destroyed!\n";

                break;
            }
        }
    }


    // =====================================================
    // REMOVE DEAD
    // =====================================================

    zombies.erase(
        std::remove_if(
            zombies.begin(),
            zombies.end(),

            [](const auto& zombie) {
                return !zombie->alive;
            }
        ),

        zombies.end()
    );


    plants.erase(
        std::remove_if(
            plants.begin(),
            plants.end(),

            [](const auto& plant) {
                return !plant->alive;
            }
        ),

        plants.end()
    );


    peas.erase(
        std::remove_if(
            peas.begin(),
            peas.end(),

            [](const auto& pea) {
                return !pea.alive;
            }
        ),

        peas.end()
    );
}


// =========================================================
// LOSE
// =========================================================

void GameScene::loseGame()
{
    if (gameOver) {
        return;
    }


    gameOver = true;

    selectingPeashooter = false;
}


// =========================================================
// EVENTS
// =========================================================

void GameScene::handleEvent(
    const sf::Event& event,
    sf::RenderWindow& window
)
{
    // ESC
    if (
        event.is<
            sf::Event::KeyPressed
        >()
    ) {

        const auto* key =
            event.getIf<
                sf::Event::KeyPressed
            >();


        if (
            key &&
            key->code ==
            sf::Keyboard::Key::Escape
        ) {

            sceneMgr->changeScene(
                new MenuScene(
                    sceneMgr,
                    soundMgr
                )
            );

            return;
        }
    }


    if (gameOver) {
        return;
    }


    // =====================================================
    // LEFT CLICK
    // =====================================================

    if (
        const auto* mouse =
            event.getIf<
                sf::Event::MouseButtonPressed
            >()
    ) {

        if (
            mouse->button !=
            sf::Mouse::Button::Left
        ) {
            return;
        }


        const sf::Vector2f position =
            window.mapPixelToCoords({
                mouse->position.x,
                mouse->position.y
            });


        // =================================================
        // PEASHOOTER BUTTON
        // =================================================

        const sf::FloatRect buttonRect(
            {
                20.f,
                20.f
            },
            {
                220.f,
                70.f
            }
        );


        if (
            buttonRect.contains(
                position
            )
        ) {

            selectingPeashooter = true;

            return;
        }


        // =================================================
        // PLACE
        // =================================================

        if (
            selectingPeashooter &&
            previewValid
        ) {

            placePeashooter(
                previewRow,
                previewCol
            );
        }
    }
}


// =========================================================
// UPDATE
// =========================================================
void GameScene::update(
    float dt
)
{
    if (gameOver) {
        return;
    }

    zombieSpawnTimer += dt;

    if (
        zombieSpawnTimer >=
        zombieSpawnDelay
    ) {

        zombieSpawnTimer = 0.f;

        spawnZombie();

        zombieSpawnDelay =
            std::max(
                1.2f,
                zombieSpawnDelay - 0.05f
            );
    }


    updateZombies(dt);

    updatePlants(dt);

    updatePeas(dt);

    checkCollisions();
}


// =========================================================
// DRAW
// =========================================================

void GameScene::draw(
    sf::RenderWindow& window
)
{
    updateBoard(window);
    updatePreview(window);




    // =====================================================
    // BACKGROUND
    // =====================================================

    const sf::Vector2u textureSize =
        backgroundTexture.getSize();


    if (
        textureSize.x > 0 &&
        textureSize.y > 0
    ) {

        backgroundSprite.setScale({
            static_cast<float>(
                window.getSize().x
            ) /
            static_cast<float>(
                textureSize.x
            ),

            static_cast<float>(
                window.getSize().y
            ) /
            static_cast<float>(
                textureSize.y
            )
        });


        window.draw(
            backgroundSprite
        );
    }


    // =====================================================
    // GRID
    // =====================================================

    sf::RectangleShape cell;

    cell.setSize({
        cellSize.x - 2.f,
        cellSize.y - 2.f
    });


    cell.setFillColor(
        sf::Color(
            255,
            255,
            255,
            20
        )
    );


    cell.setOutlineColor(
        sf::Color(
            255,
            255,
            255,
            50
        )
    );


    cell.setOutlineThickness(
        1.f
    );


    for (
        int row = 0;
        row < ROWS;
        ++row
    ) {

        for (
            int col = 0;
            col < COLS;
            ++col
        ) {

            cell.setPosition({
                boardPosition.x +
                    col * cellSize.x,

                boardPosition.y +
                    row * cellSize.y
            });


            window.draw(cell);
        }
    }


    // =====================================================
    // PLANTS
    // =====================================================

    for (const auto& plant : plants) {

        if (plant->alive) {

            window.draw(
                plant->sprite
            );
        }
    }


    // =====================================================
    // ZOMBIES
    // =====================================================

    for (const auto& zombie : zombies) {

        if (zombie->alive) {

            window.draw(
                zombie->sprite
            );
        }
    }


    // =====================================================
    // PEAS
    // =====================================================

    for (const auto& pea : peas) {

        if (pea.alive) {

            window.draw(
                pea.shape
            );
        }
    }


    // =====================================================
    // PEASHOOTER BUTTON
    // =====================================================

    sf::RectangleShape button;

    button.setPosition({
        20.f,
        20.f
    });

    button.setSize({
        220.f,
        70.f
    });

    button.setFillColor(
        sf::Color(
            40,
            120,
            40,
            230
        )
    );


    window.draw(
        button
    );


    plantButtonText.setPosition({
        40.f,
        40.f
    });


    window.draw(
        plantButtonText
    );


    // =====================================================
    // PREVIEW
    // =====================================================

    previewSprite.setTexture(
        peashooterTexture
    );

    if (selectingPeashooter) {
        window.draw(
            previewSprite
        );
    }


    // =====================================================
    // GAME OVER
    // =====================================================

    if (gameOver) {

        sf::RectangleShape overlay;

        overlay.setPosition({
            0.f,
            0.f
        });

        overlay.setSize({
            static_cast<float>(
                window.getSize().x
            ),

            static_cast<float>(
                window.getSize().y
            )
        });

        overlay.setFillColor(
            sf::Color(
                0,
                0,
                0,
                180
            )
        );


        window.draw(
            overlay
        );


        const sf::FloatRect bounds =
            gameOverText.getLocalBounds();


        gameOverText.setOrigin({
            bounds.position.x +
                bounds.size.x / 2.f,

            bounds.position.y +
                bounds.size.y / 2.f
        });


        gameOverText.setPosition({
            static_cast<float>(
                window.getSize().x
            ) / 2.f,

            static_cast<float>(
                window.getSize().y
            ) / 2.f
        });


        window.draw(
            gameOverText
        );
    }
}