/*
 * File:    Pixie.cpp
 * Date:    Spring 2026
 * Purpose: This file holds all the method bodies for the Pixie class.
 *          The short ones live up in Pixie.h, the longer ones live here.
 *
 * Author:  Xavier Schoen
 */

#include "Pixie.h"

 // This line gives nextPixieID a real spot in memory.
 // Without this line the linker would complain.
int Pixie::nextPixieID = 0;  // start at zero -- goes up by one each time a new Pixie is made

/*
 * Name:    initSprite
 * Purpose: Loads the image file and sets up the texture and sprite.
 *          Both constructors call this so we don't write the same code twice.
 * Input:   filename - the image file to load
 *          x        - x position to put the sprite at
 *          y        - y position to put the sprite at
 * Returns: void
 */
void Pixie::initSprite(const string& filename, float x, float y)
{
    myTexture = new Texture();   // make a brand new empty texture on the heap

    if (!myTexture->loadFromFile(filename))   // try to load the image file into the texture
    {
        // the image didn't load, so print an error and quit the program
        cout << "Pixie ERROR: couldn't load: " << filename << endl;
        exit(EXIT_FAILURE);
    }

    mySprite = new Sprite(*myTexture);        // make a sprite that uses our texture
    mySprite->setPosition({ x, y });          // put the sprite at the spot we were given
}

/*
 * Name:    Pixie (default constructor)
 * Purpose: Sets up a blank Pixie with nothing loaded yet.
 * Input:   none
 * Returns: nothing
 */
Pixie::Pixie()
{
    myTexture = nullptr;          // no texture loaded yet
    mySprite = nullptr;          // no sprite made yet
    pixieType = UNDEFINED_PIXIE;  // type isn't set yet
    myID = nextPixieID++;    // still grab a unique ID number though
}

/*
 * Name:    Pixie (regular constructor)
 * Purpose: This is the constructor we actually use. Loads the image,
 *          places the sprite, and tags the type.
 * Input:   filename - image file to load
 *          x        - starting x position
 *          y        - starting y position
 *          type     - what kind of Pixie this is (use a constant from gameHeader.h)
 * Returns: nothing
 */
Pixie::Pixie(const string& filename, float x, float y, int type)
{
    myID = nextPixieID++;       // grab the next available ID number
    pixieType = type;                // tag this Pixie with the type we were given
    initSprite(filename, x, y);      // let the helper do the actual setup
}

/*
 * Name:    draw
 * Purpose: Tells the window to draw this Pixie's sprite.
 * Input:   window - the SFML render window
 * Returns: void
 */
void Pixie::draw(RenderWindow& window)
{
    window.draw(*mySprite);   // SFML wants the sprite as a reference, so we dereference the pointer
}

/*
 * Name:    move
 * Purpose: Slides the sprite by the given amounts.
 *          Positive x goes right, negative goes left.
 *          Positive y goes down, negative goes up.
 * Input:   deltaX - how far to slide horizontally
 *          deltaY - how far to slide vertically
 * Returns: void
 */
void Pixie::move(float deltaX, float deltaY)
{
    mySprite->move({ deltaX, deltaY });   // SFML does the actual position math for us
}

/*
 * Name:    setScale
 * Purpose: Changes how big the sprite is drawn.
 *          1.0 = normal size, 2.0 = double size, 0.5 = half size, etc.
 * Input:   xScale - horizontal stretch
 *          yScale - vertical stretch
 * Returns: void
 */
void Pixie::setScale(float xScale, float yScale)
{
    mySprite->setScale({ xScale, yScale });   // pass it straight to SFML
}

/*
 * Name:    setPosition
 * Purpose: Jumps the sprite to a specific spot on screen.
 * Input:   x - exact horizontal position
 *          y - exact vertical position
 * Returns: void
 */
void Pixie::setPosition(float x, float y)
{
    mySprite->setPosition({ x, y });   // pass it straight to SFML
}

/*
 * Name:    setType
 * Purpose: Changes what type tag this Pixie has.
 * Input:   type - the new type
 * Returns: void
 */
void Pixie::setType(int type)
{
    pixieType = type;   // overwrite whatever was there before
}

/*
 * Name:    setX
 * Purpose: Moves the sprite to a new x position but keeps the same y.
 * Input:   x - new horizontal position
 * Returns: void
 */
void Pixie::setX(float x)
{
    float currentY = mySprite->getPosition().y;   // grab the current y so we don't lose it
    mySprite->setPosition({ x, currentY });        // set the new x but keep the old y
}

/*
 * Name:    setY
 * Purpose: Moves the sprite to a new y position but keeps the same x.
 * Input:   y - new vertical position
 * Returns: void
 */
void Pixie::setY(float y)
{
    float currentX = mySprite->getPosition().x;   // grab the current x so we don't lose it
    mySprite->setPosition({ currentX, y });        // keep the old x but set the new y
}

/*
 * Name:    setTextureSourceFile
 * Purpose: Swaps in a new image for this Pixie to display.
 *          Useful if we want to change what a Pixie looks like during the game.
 * Input:   filename - path to the new image file
 * Returns: void
 */
void Pixie::setTextureSourceFile(const string& filename)
{
    if (!myTexture->loadFromFile(filename))   // try to load the new image
    {
        // new image didn't load -- print an error and quit
        cout << "Pixie ERROR: couldn't reload: " << filename << endl;
        exit(EXIT_FAILURE);
    }
    mySprite->setTexture(*myTexture);   // tell the sprite to use the updated texture
}