#ifndef PICKAXE_H
#define PICKAXE_H

#include "weapon.h"
#include "terrain.h"
#include "player.h"
#include <QElapsedTimer>

/**
 * @class Pickaxe
 * @brief A class representing the pickaxe weapon.
 */
class Pickaxe : public Weapon {
public:
    /**
     * @brief Constructs a Pickaxe object.
     */
    Pickaxe();

    /**
     * @brief Uses the pickaxe with a left click.
     * @param terrain The terrain to interact with.
     * @param viseurX The X coordinate of the target.
     * @param viseurY The Y coordinate of the target.
     * @param player The player using the pickaxe.
     * @param dummy The dummy player.
     */
    void useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &player, Player &dummy) override;

    /**
     * @brief Uses the pickaxe with a right click.
     * @param terrain The terrain to interact with.
     * @param viseurX The X coordinate of the target.
     * @param viseurY The Y coordinate of the target.
     * @param player The player using the pickaxe.
     * @param dummy The dummy player.
     */
    void useRightClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &player, Player &dummy) override;

private:
    QElapsedTimer mineCooldownTimer; /**< Timer for mining cooldown. */
    QElapsedTimer placeCooldownTimer; /**< Timer for placing cooldown. */

    const int mineCooldown = 150; /**< Cooldown time for mining in milliseconds. */
    const int placeCooldown = 150; /**< Cooldown time for placing in milliseconds. */
};

#endif // PICKAXE_H
