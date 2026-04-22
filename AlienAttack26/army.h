#pragma once
/*
 * File:    Army.h
 * Date:    Spring 2026
 * Purpose: This is the header for the Army class.
 *
 *          The Army is in charge of every alien AND every alien missile.
 *          It knows how to:
 *             - march the aliens left and right
 *             - drop them down when they hit a wall
 *             - randomly fire missiles at the player
 *             - check whether a player missile hit any alien
 *             - check whether an alien missile hit the player's ship
 *
 *          Main does NOT touch individual aliens. Main just talks to
 *          the Army and lets the Army deal with the details.
 *
 * Author:  Xavier Schoen
 */

#include "gameHeader.h"

 // Forward declare Pixie because we only store pointers to Pixies in this header.
 // Army.cpp does the real work and includes Pixie.h for the actual method calls.
class Pixie;

/*
 * class Army
 *    Holds every live alien in one vector and every flying alien missile
 *    in another vector. The Army OWNS these Pixies. It creates them with
 *    "new" in the constructor and frees them with "delete" in the destructor.
 *    Nothing outside the class should touch the vectors directly.
 */
class Army
{
private:
    // ---- Private data members ----
    vector<Pixie*> aliens;          // every live alien on screen (dead ones are removed)
    vector<Pixie*> alienMissiles;   // every alien missile currently flying down the screen
    float          moveDirection;   // +1 means moving right, -1 means moving left
    Clock          fireTimer;       // tracks how long it's been since the last alien shot
    float          nextFireDelay;   // how long to wait before the next alien shot (random)

    /*
     * Name:    pickNewFireDelay
     * Purpose: Rolls a new random wait time before the next alien missile fires.
     *          Keeps the alien fire pattern unpredictable.
     * Input:   none
     * Returns: void
     */
    void pickNewFireDelay();

    /*
     * Name:    reachedEdge
     * Purpose: Checks if any alien has touched the left or right wall.
     *          Used to decide when to drop the army down and turn around.
     * Input:   none
     * Returns: true if at least one alien hit an edge, false otherwise
     */
    bool reachedEdge();

    /*
     * Name:    dropDown
     * Purpose: Moves every alien down one step and flips the direction.
     *          Called when reachedEdge returns true.
     * Input:   none
     * Returns: void
     */
    void dropDown();

public:
    /*
     * Name:    Army (default constructor)
     * Purpose: Builds the starting row of aliens (ALIEN_COUNT of them spread
     *          across the top of the screen) and seeds the random number generator.
     * Input:   none
     * Returns: nothing
     */
    Army();

    /*
     * Name:    ~Army (destructor)
     * Purpose: Frees every alien and every missile that the Army made with "new"
     *          so we don't leak memory.
     * Input:   none
     * Returns: nothing
     */
    ~Army();

    /*
     * Name:    update
     * Purpose: Runs once per frame from main. Handles everything the Army does
     *          on its own:
     *             - moves aliens sideways (or drops them if they hit a wall)
     *             - moves alien missiles down
     *             - removes alien missiles that flew off the bottom
     *             - fires a new missile when it's time
     * Input:   none
     * Returns: void
     */
    void update();

    /*
     * Name:    draw
     * Purpose: Tells every alien and every alien missile to draw itself on the window.
     * Input:   window - the SFML render window to draw onto
     * Returns: void
     */
    void draw(RenderWindow& window);

    /*
     * Name:    checkPlayerMissileHit
     * Purpose: Checks if the player's missile is touching any alien.
     *          If yes, removes that alien and returns true so main knows
     *          to also hide the missile (it got "used up" on the hit).
     * Input:   playerMissile - the player's missile Pixie to check
     * Returns: true if an alien was hit, false otherwise
     */
    bool checkPlayerMissileHit(Pixie& playerMissile);

    /*
     * Name:    checkShipHit
     * Purpose: Checks if any alien missile is touching the ship.
     *          If yes, removes that one missile and returns true so main
     *          knows the player needs to lose a life.
     * Input:   ship - the player's ship Pixie to check
     * Returns: true if the ship was hit, false otherwise
     */
    bool checkShipHit(Pixie& ship);

    /*
     * Name:    isEmpty
     * Purpose: Quick check -- are there zero aliens left?
     *          When this is true, the player has won.
     * Input:   none
     * Returns: true if no aliens are left
     */
    bool isEmpty() const;

    /*
     * Name:    hasReachedShip
     * Purpose: Checks if any alien has dropped down to the ship's level.
     *          When this is true, the aliens have won and the game ends.
     * Input:   shipY - the y position of the player's ship
     * Returns: true if any alien is at or past the ship's y position
     */
    bool hasReachedShip(float shipY) const;

    /*
     * Name:    getAlienCount
     * Purpose: Tells you how many aliens are still alive.
     * Input:   none
     * Returns: number of live aliens
     */
    int getAlienCount() const;

    /*
     * Name:    clearMissiles
     * Purpose: Wipes out every alien missile currently on screen.
     *          We call this right after the player gets hit so leftover
     *          missiles can't immediately kill the respawned ship.
     * Input:   none
     * Returns: void
     */
    void clearMissiles();
};