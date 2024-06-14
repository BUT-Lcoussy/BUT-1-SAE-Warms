#ifndef RIFLE_H
#define RIFLE_H

#include "weapon.h"

/**
 * @class Rifle
 * @brief A class representing the rifle weapon.
 */
class Rifle : public Weapon {
public:
    /**
     * @brief Constructs a Rifle object.
     */
    Rifle();

    /**
     * @brief Uses the rifle with a left click.
     * @param terrain The terrain to interact with.
     * @param viseurX The X coordinate of the target.
     * @param viseurY The Y coordinate of the target.
     * @param shooter The player shooting the rifle.
     * @param target The target player.
     */
    void useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override;

    /**
     * @brief Uses the rifle with a right click.
     * @param terrain The terrain to interact with.
     * @param viseurX The X coordinate of the target.
     * @param viseurY The Y coordinate of the target.
     * @param shooter The player shooting the rifle.
     * @param target The target player.
     */
    void useRightClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override {}
};

#endif // RIFLE_H
