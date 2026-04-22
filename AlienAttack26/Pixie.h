#pragma once
/*
 * File:    Pixie.h
 * Date:    Spring 2026
 * Purpose: This is the header for the Pixie class.
 *
 *          A Pixie is just a wrapper that holds an SFML Texture and Sprite
 *          together in one object. It also has a "type" tag (so we can tell
 *          ships, aliens, and missiles apart) and a unique ID number.
 *
 *          The name "Pixie" is a play on words. A Pixie is a small magical
 *          creature, kind of like an SFML Sprite but with extra magic added.
 *
 * Author:  Xavier Schoen
 */

#include "gameHeader.h"

 /*
  * class Pixie
  *    Holds a Texture and a Sprite together in one neat package.
  *    Also stores a type tag (ship, missile, alien, etc.) and a
  *    unique ID number so we can tell different Pixies apart.
  *
  *    All the data is private. To do anything with a Pixie, use
  *    one of the public methods below.
  */
class Pixie
{
private:
    // ---- Private data members ----
    Texture* myTexture;     // pointer to the texture (the raw image data loaded from a file)
    Sprite* mySprite;      // pointer to the sprite (the thing we actually draw on screen)

    static int nextPixieID; // shared counter -- every new Pixie gets the next number
    int        myID;        // this Pixie's own unique ID number
    int        pixieType;   // what kind of game object this is (use the constants from gameHeader.h)

    /*
     * Name:    initSprite
     * Purpose: Helper function that does the actual texture and sprite setup.
     *          Both constructors call this so we don't repeat the same code twice.
     * Input:   filename - the image file to load (like "ship.png")
     *          x        - x position to place the sprite at
     *          y        - y position to place the sprite at
     * Returns: void (nothing)
     */
    void initSprite(const string& filename, float x, float y);

public:
    // -------------------------------------------------------------
    // Constructors
    // -------------------------------------------------------------

    /*
     * Name:    Pixie (default constructor)
     * Purpose: Sets the Pixie up with safe starting values. No image is loaded.
     * Input:   none
     * Returns: nothing (constructors don't return)
     */
    Pixie();

    /*
     * Name:    Pixie (regular constructor)
     * Purpose: This is the constructor we actually use. It loads an image,
     *          places the sprite at the given x and y, and tags it with a type.
     * Input:   filename - image file to load (like "ship.png")
     *          x        - starting x position on screen
     *          y        - starting y position on screen
     *          type     - one of the type constants from gameHeader.h
     * Returns: nothing
     */
    Pixie(const string& filename, float x, float y, int type);

    /*
     * Name:    draw
     * Purpose: Draws this Pixie's sprite onto the game window.
     * Input:   window - the SFML render window (passed by reference)
     * Returns: void
     */
    void draw(RenderWindow& window);

    /*
     * Name:    move
     * Purpose: Moves the sprite by a certain amount from where it is right now.
     * Input:   deltaX - how far to slide left or right (negative = left)
     *          deltaY - how far to slide up or down (negative = up)
     * Returns: void
     */
    void move(float deltaX, float deltaY);

    /*
     * Name:    setScale
     * Purpose: Changes how big the sprite looks on screen.
     * Input:   xScale - how much to stretch horizontally (1.0 = normal)
     *          yScale - how much to stretch vertically (1.0 = normal)
     * Returns: void
     */
    void setScale(float xScale, float yScale);

    /*
     * Name:    setPosition
     * Purpose: Teleports the sprite to an exact spot on screen.
     * Input:   x - exact horizontal position
     *          y - exact vertical position
     * Returns: void
     */
    void setPosition(float x, float y);

    // ---- Getters (all one line so they live right here in the header) ----

    float    getX()           const { return mySprite->getPosition().x; }  // returns current x position
    float    getY()           const { return mySprite->getPosition().y; }  // returns current y position
    Sprite& getSprite()      const { return *mySprite; }                  // returns the sprite itself
    Texture& getTexture()     const { return *myTexture; }                 // returns the texture itself
    int      getID()          const { return myID; }                       // returns this Pixie's ID number
    int      getType()        const { return pixieType; }                  // returns what kind of Pixie this is
    Pixie* getSelfPointer() { return this; }                       // returns a pointer to this Pixie

    /*
     * Name:    setType
     * Purpose: Changes what type this Pixie is tagged as.
     * Input:   type - the new type (use a constant from gameHeader.h)
     * Returns: void
     */
    void setType(int type);

    /*
     * Name:    setX
     * Purpose: Moves the sprite to a new x position without changing its y.
     * Input:   x - the new horizontal position
     * Returns: void
     */
    void setX(float x);

    /*
     * Name:    setY
     * Purpose: Moves the sprite to a new y position without changing its x.
     * Input:   y - the new vertical position
     * Returns: void
     */
    void setY(float y);

    /*
     * Name:    setTextureSourceFile
     * Purpose: Swaps out the image this Pixie is showing on screen.
     * Input:   filename - path to the new image file
     * Returns: void
     */
    void setTextureSourceFile(const string& filename);
};