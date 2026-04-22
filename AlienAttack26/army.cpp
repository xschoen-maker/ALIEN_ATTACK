/*
 * File:    Army.cpp
 * Date:    Spring 2026
 * Purpose: This file holds all the method bodies for the Army class.
 *          See Army.h for the class overview and what each method does.
 *
 *          This is where all the alien logic lives. Main just calls
 *          army->update() and army->draw() and lets this file handle
 *          all the details inside.
 *
 * Author:  Xavier Schoen
 */

#include "Army.h"
#include "Pixie.h"   // we actually call Pixie methods in here, so we need the full header

 /*
  * Name:    Army (default constructor)
  * Purpose: Builds ALIEN_COUNT aliens spread across the top of the screen.
  *          Also seeds the random number generator (only the first time)
  *          so each game has different fire timing and different shooters.
  * Input:   none
  * Returns: nothing
  */
Army::Army()
{
    // Seed rand() once using the current time. The "static" keyword means this
    // variable keeps its value between calls, so we only seed once even if more
    // than one Army gets made.
    static bool seeded = false;                            // has rand() been seeded yet?
    if (!seeded)
    {
        srand(static_cast<unsigned>(time(nullptr)));       // use the current time as the seed
        seeded = true;                                     // remember that we already seeded
    }

    moveDirection = 1.0f;       // start the army moving to the right (positive direction)
    pickNewFireDelay();         // pick a random wait time for the very first shot
    fireTimer.restart();        // start the timer fresh at zero

    // Build the starting row of aliens, spaced out left to right
    for (int i = 0; i < ALIEN_COUNT; i++)
    {
        float alienX = ALIEN_START_X + (i * ALIEN_SPACING_X);   // space them out across the screen
        float alienY = ALIEN_START_Y;                            // all in the same top row
        Pixie* newAlien = new Pixie("alien.bmp", alienX, alienY, ALIEN_PIXIE);  // make the alien
        newAlien->setScale(ALIEN_SCALE_X, ALIEN_SCALE_Y);        // set it to the right size
        aliens.push_back(newAlien);                              // add it to the vector
    }
}

/*
 * Name:    ~Army (destructor)
 * Purpose: Frees every alien and every alien missile that the Army made
 *          with "new". If we didn't do this, memory would leak when the
 *          Army goes out of scope at the end of the program.
 * Input:   none
 * Returns: nothing
 */
Army::~Army()
{
    // walk through every alien and free its memory
    for (size_t i = 0; i < aliens.size(); i++)
    {
        delete aliens[i];   // give the memory back to the heap
    }
    aliens.clear();         // empty the vector so no dangling pointers are left

    // walk through every alien missile and free its memory
    for (size_t i = 0; i < alienMissiles.size(); i++)
    {
        delete alienMissiles[i];   // give the memory back to the heap
    }
    alienMissiles.clear();         // empty the vector
}

/*
 * Name:    pickNewFireDelay
 * Purpose: Picks a random wait time between the min and max seconds.
 *          Called every time an alien fires so the next shot is unpredictable.
 * Input:   none
 * Returns: void
 */
void Army::pickNewFireDelay()
{
    // get a random float between 0 and 1, then scale it into our min-max range
    float range = ALIEN_FIRE_MAX_SECONDS - ALIEN_FIRE_MIN_SECONDS;   // size of the range
    float r = static_cast<float>(rand()) / RAND_MAX;                 // random number from 0.0 to 1.0
    nextFireDelay = ALIEN_FIRE_MIN_SECONDS + (r * range);            // squeeze it into our range
}

/*
 * Name:    reachedEdge
 * Purpose: Returns true if any alien has touched a side wall while
 *          moving toward that wall.
 * Input:   none
 * Returns: true if at least one alien hit a wall, false otherwise
 */
bool Army::reachedEdge()
{
    // check every alien's x position
    for (size_t i = 0; i < aliens.size(); i++)
    {
        float x = aliens[i]->getX();                         // this alien's x position
        if (x >= ALIEN_RIGHT_BOUND && moveDirection > 0)     // moving right AND hit right wall?
        {
            return true;                                     // yep, time to drop
        }
        if (x <= ALIEN_LEFT_BOUND && moveDirection < 0)      // moving left AND hit left wall?
        {
            return true;                                     // yep, time to drop
        }
    }
    return false;   // no alien hit a wall
}

/*
 * Name:    dropDown
 * Purpose: Moves every alien down by ALIEN_DROP pixels and flips the direction.
 * Input:   none
 * Returns: void
 */
void Army::dropDown()
{
    // move each alien down one step
    for (size_t i = 0; i < aliens.size(); i++)
    {
        aliens[i]->move(ZERO_DISTANCE, ALIEN_DROP);   // positive y goes down on screen
    }
    moveDirection = -moveDirection;   // flip the direction (right becomes left, left becomes right)
}

/*
 * Name:    update
 * Purpose: Runs every frame. Does all the Army stuff in a specific order:
 *          1. move aliens sideways (or drop them if they hit an edge)
 *          2. move alien missiles down
 *          3. clean up missiles that flew off the bottom
 *          4. fire a new missile if it's time and we have room
 * Input:   none
 * Returns: void
 */
void Army::update()
{
    // ---- Step 1: move aliens sideways, or drop them if they hit an edge ----
    if (reachedEdge())
    {
        dropDown();     // bump them all down and turn around
    }
    else
    {
        // normal sideways step (multiplied by direction so we go the right way)
        float step = ALIEN_STEP * moveDirection;   // how far to slide this frame
        for (size_t i = 0; i < aliens.size(); i++)
        {
            aliens[i]->move(step, ZERO_DISTANCE);   // slide this alien sideways
        }
    }

    // ---- Step 2: move every alien missile down ----
    for (size_t i = 0; i < alienMissiles.size(); i++)
    {
        alienMissiles[i]->move(ZERO_DISTANCE, ALIEN_MISSILE_SPEED);   // drop it toward the player
    }

    // ---- Step 3: remove missiles that flew off the bottom of the screen ----
    // Loop BACKWARDS so that erasing one element doesn't mess up our index.
    for (int i = static_cast<int>(alienMissiles.size()) - 1; i >= 0; i--)
    {
        if (alienMissiles[i]->getY() > WINDOW_HEIGHT)   // is it past the bottom?
        {
            delete alienMissiles[i];                            // free the memory
            alienMissiles.erase(alienMissiles.begin() + i);     // remove it from the vector
        }
    }

    // ---- Step 4: fire a new missile if it's time AND we have room ----
    // Three things have to be true:
    //   (a) enough time has passed since the last shot
    //   (b) we're not already at MAX_ALIEN_MISSILES on screen
    //   (c) at least one alien is alive to do the firing
    if (fireTimer.getElapsedTime().asSeconds() >= nextFireDelay &&
        alienMissiles.size() < MAX_ALIEN_MISSILES &&
        !aliens.empty())
    {
        // pick a random alien to be the shooter
        int shooterIndex = rand() % aliens.size();   // random number from 0 to (alien count - 1)
        Pixie* shooter = aliens[shooterIndex];       // grab that alien

        // spawn the missile just below that alien
        float missileX = shooter->getX() + ALIEN_MISSILE_OFFSET_X;   // line up with alien's middle
        float missileY = shooter->getY() + ALIEN_MISSILE_OFFSET_Y;   // just below the alien
        Pixie* newMissile = new Pixie("missile.png", missileX, missileY, ALIEN_MISSILE_PIXIE);
        alienMissiles.push_back(newMissile);         // add the new missile to the list

        fireTimer.restart();     // reset the timer for the next shot
        pickNewFireDelay();      // roll a new random wait time
    }
}

/*
 * Name:    draw
 * Purpose: Tells every alien and every alien missile to draw itself.
 * Input:   window - the SFML render window
 * Returns: void
 */
void Army::draw(RenderWindow& window)
{
    // draw each alien (uses Pixie's own draw method)
    for (size_t i = 0; i < aliens.size(); i++)
    {
        aliens[i]->draw(window);   // Pixie handles the SFML stuff
    }

    // draw each alien missile
    for (size_t i = 0; i < alienMissiles.size(); i++)
    {
        alienMissiles[i]->draw(window);   // same thing -- Pixie handles it
    }
}

/*
 * Name:    checkPlayerMissileHit
 * Purpose: Checks if the player's missile is touching any alien.
 *          If yes, kills the alien and returns true so main can hide the missile.
 * Input:   playerMissile - the player's missile Pixie to test
 * Returns: true if an alien got hit, false otherwise
 */
bool Army::checkPlayerMissileHit(Pixie& playerMissile)
{
    // walk the aliens BACKWARDS so erasing is safe
    for (int i = static_cast<int>(aliens.size()) - 1; i >= 0; i--)
    {
        if (checkCollision(playerMissile, *aliens[i]))   // are they touching?
        {
            delete aliens[i];                     // free the alien's memory
            aliens.erase(aliens.begin() + i);     // remove it from the vector
            return true;                          // hit -- tell main to hide the missile too
        }
    }
    return false;   // missile didn't hit anything
}

/*
 * Name:    checkShipHit
 * Purpose: Checks if any alien missile is touching the player's ship.
 *          If yes, removes that one missile and returns true so main can lose a life.
 * Input:   ship - the player's ship Pixie to test
 * Returns: true if the ship got hit, false otherwise
 */
bool Army::checkShipHit(Pixie& ship)
{
    // walk the alien missiles BACKWARDS so erasing is safe
    for (int i = static_cast<int>(alienMissiles.size()) - 1; i >= 0; i--)
    {
        if (checkCollision(ship, *alienMissiles[i]))   // is this missile touching the ship?
        {
            delete alienMissiles[i];                            // free the missile's memory
            alienMissiles.erase(alienMissiles.begin() + i);     // remove it from the vector
            return true;                                        // the ship got hit
        }
    }
    return false;   // no alien missile touched the ship
}

/*
 * Name:    isEmpty
 * Purpose: True if there are zero aliens left.
 * Input:   none
 * Returns: true if the aliens vector is empty
 */
bool Army::isEmpty() const
{
    return aliens.empty();   // vector's built-in empty() check
}

/*
 * Name:    hasReachedShip
 * Purpose: Returns true if any alien has dropped to the ship's y level or past it.
 * Input:   shipY - the y position of the player's ship
 * Returns: true if any alien made it that far down
 */
bool Army::hasReachedShip(float shipY) const
{
    for (size_t i = 0; i < aliens.size(); i++)
    {
        if (aliens[i]->getY() >= shipY)   // did this alien reach the ship's level?
        {
            return true;                   // yep -- aliens win
        }
    }
    return false;   // no alien made it that far yet
}

/*
 * Name:    getAlienCount
 * Purpose: Returns how many aliens are still alive as an int.
 * Input:   none
 * Returns: number of live aliens
 */
int Army::getAlienCount() const
{
    return static_cast<int>(aliens.size());   // cast size_t to int for a cleaner return type
}

/*
 * Name:    clearMissiles
 * Purpose: Deletes every alien missile and empties the vector.
 *          Called from main right after the ship gets hit so leftover
 *          missiles can't instantly chain-kill the freshly respawned ship.
 * Input:   none
 * Returns: void
 */
void Army::clearMissiles()
{
    // walk through every alien missile and free its memory
    for (size_t i = 0; i < alienMissiles.size(); i++)
    {
        delete alienMissiles[i];   // give the memory back
    }
    alienMissiles.clear();         // empty the vector so size goes back to 0
}