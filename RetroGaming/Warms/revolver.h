#ifndef REVOLVER_H
#define REVOLVER_H

#include "weapon.h"

/**
 * @class Revolver
 * @brief A class representing the revolver weapon.
 */
class Revolver : public Weapon {
public:
    /**
     * @brief Constructs a Revolver object.
     */
    Revolver();

    /**
     * @brief Uses the revolver with a left click.
     * @param terrain The terrain to interact with.
     * @param viseurX The X coordinate of the target.
     * @param viseurY The Y coordinate of the target.
     * @param shooter The player shooting the revolver.
     * @param target The target player.
     */
    void useLeftClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override;

    /**
     * @brief Uses the revolver with a right click.
     * @param terrain The terrain to interact with.
     * @param viseurX The X coordinate of the target.
     * @param viseurY The Y coordinate of the target.
     * @param shooter The player shooting the revolver.
     * @param target The target player.
     */
    void useRightClick(Terrain &terrain, qreal viseurX, qreal viseurY, Player &shooter, Player &target) override {}
};

#endif // REVOLVER_H
