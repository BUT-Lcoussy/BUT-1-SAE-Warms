#include <QtTest>
#include "player.h"
#include "terrain.h"
#include "water.h"
#include "powers.h"

class TestGame : public QObject
{
    Q_OBJECT

public:
    TestGame();
    ~TestGame();

private slots:
    void testPlayerRespawnNotInRock();
    void testPlayerRespawnNotInWater();
    void testApplyPowerUp();
    void testPlayerMovement();
};

TestGame::TestGame()
{
}

TestGame::~TestGame()
{
}

// Test to ensure the player does not respawn inside a rock
void TestGame::testPlayerRespawnNotInRock()
{
    int width = 800;
    int height = 600;
    Terrain terrain(width, height);
    terrain.initialize();

    Water water(width, height);
    water.initialize();

    Player player(0, 0, QPixmap(), QPixmap(), 100);
    Player enemy(width / 2, height / 2, QPixmap(), QPixmap(), 100);

    // Simulate an environment with many rocks
    terrain.generateRocks(50);

    player.respawn(enemy, terrain, water);

    // Verify the player is not inside a rock
    QVERIFY(!terrain.checkRockCollision(player.getX(), player.getY()));
}

// Test to ensure the player does not respawn in water
void TestGame::testPlayerRespawnNotInWater()
{
    int width = 800;
    int height = 600;
    Terrain terrain(width, height);
    terrain.initialize();

    Water water(width, height);
    water.initialize();

    // Increase the water level to cover a large part of the terrain
    while (water.getWaterLevel() > 500) {
        water.update();
    }

    Player player(0, 0, QPixmap(), QPixmap(), 100);
    Player enemy(width / 2, height / 2, QPixmap(), QPixmap(), 100);

    player.respawn(enemy, terrain, water);

    // Verify the player is not in water
    QVERIFY(!water.isPlayerInWater(player.getX(), player.getY(), Player::WIDTH, Player::HEIGHT));
}

// Test to ensure power-ups are applied correctly to the player
void TestGame::testApplyPowerUp()
{
    int width = 800;
    int height = 600;
    Terrain terrain(width, height);
    terrain.initialize();

    Player player(0, 0, QPixmap(), QPixmap(), 100);
    Powers powers(width, height);
    powers.initialize();

    // Make the player lose some health first
    player.takingDamage(50, player, terrain);
    QCOMPARE(player.getItsLife(), 50);

    // Apply Health25 power-up and verify health
    PowerUp powerUp;
    powerUp.type = Health25;
    powers.applyPowerUp(powerUp.type, player);
    QCOMPARE(player.getItsLife(), 75);

    // Apply Health100 power-up and verify health does not exceed 100
    powerUp.type = Health100;
    powers.applyPowerUp(powerUp.type, player);
    QCOMPARE(player.getItsLife(), 100); // Should not exceed 100

    // Apply MaxAmmo power-up and verify ammo is refilled
    powerUp.type = MaxAmmo;
    powers.applyPowerUp(powerUp.type, player);
    QCOMPARE(player.getRocketAmmo(), 5); // Assuming max ammo is 5

    // Apply AddShield power-up and verify shield is applied
    powerUp.type = AddShield;
    powers.applyPowerUp(powerUp.type, player);
    QCOMPARE(player.getItsShield(), 25); // Assuming shield is initially 0
}

// Test to ensure the player movement is correct
void TestGame::testPlayerMovement()
{
    int width = 800;
    int height = 600;
    Terrain terrain(width, height);
    terrain.initialize();

    Player player(0, 0, QPixmap(), QPixmap(), 100);

    int initialX = player.getX();
    int initialY = player.getY();

    // Move the player to the right and verify the position has increased
    player.moveRight(terrain);
    QVERIFY(player.getX() > initialX);

    // Move the player to the left and verify the position has decreased
    player.moveLeft(terrain);
    QVERIFY(player.getX() == initialX);

    // Make the player jump and verify the position has changed
    player.jump();
    player.applyGravity(height, terrain);
    QVERIFY(player.getY() < initialY);
}


QTEST_APPLESS_MAIN(TestGame)

#include "tst_test.moc"
