/*
 * File:    gameFunctions.cpp
 * Date:    Spring 2026
 * Purpose: Helper functions for the game that don't belong to any class.
 *          Right now there are two:
 *             moveShip       -- reads the arrow keys and moves the ship
 *             checkCollision -- tells you if two Pixies are touching
 *
 * Author:  Initial work by Prof. Andy Harbert
 *          Prof. Pat Smith modifications (December 2021, 2024 upgrade to 3.0)
 *          Student: Xavier Schoen
 */

#include "gameHeader.h"

 /*
  * Name:    moveShip
  * Purpose: Checks if the player is holding the left or right arrow key and
  *          slides the ship in that direction. Also stops the ship from
  *          flying off either side of the screen. The ship only moves
  *          horizontally -- no up or down movement is allowed.
  * Input:   ship - the ship Pixie (passed by reference so we can move it)
  * Returns: void
  */
void moveShip(Pixie& ship)
{
    if (Keyboard::isKeyPressed(Keyboard::Key::Left))
    {
        // only move left if we haven't already hit the left wall
        if (ship.getX() > SCREEN_LEFT_EDGE)
        {
            ship.move(-SHIP_MOVE_DISTANCE, ZERO_DISTANCE);   // negative x means move left
        }
    }
    else if (Keyboard::isKeyPressed(Keyboard::Key::Right))
    {
        // only move right if we haven't already hit the right wall
        if (ship.getX() < SCREEN_RIGHT_EDGE)
        {
            ship.move(SHIP_MOVE_DISTANCE, ZERO_DISTANCE);    // positive x means move right
        }
    }
    // no up or down movement -- the ship stays in its horizontal lane
}

/*
 * Name:    checkCollision
 * Purpose: Tells you whether two Pixies are close enough to count as a hit.
 *          Uses a simple distance-between-centers check. If the two Pixies
 *          are closer than HIT_RADIUS pixels apart, we count it as a collision.
 *
 *          We compare the SQUARED distance instead of the real distance so
 *          we don't have to call sqrt(). It's faster that way and the result
 *          is the same (closer-than-X is the same as closer-than-X-squared).
 *
 * Input:   a - the first Pixie
 *          b - the second Pixie
 * Returns: true if they're touching, false otherwise
 */
bool checkCollision(const Pixie& a, const Pixie& b)
{
    float dx = a.getX() - b.getX();                       // distance between them on the x axis
    float dy = a.getY() - b.getY();                       // distance between them on the y axis
    float distanceSquared = (dx * dx) + (dy * dy);        // squared distance (Pythagorean theorem)
    float hitThresholdSquared = HIT_RADIUS * HIT_RADIUS;  // square the threshold too so they match
    return distanceSquared < hitThresholdSquared;         // closer than threshold = hit
}