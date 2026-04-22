#pragma once
/*
 * File:    gameHeader.h
 * Date:    Spring 2026
 * Purpose: This is the main header file for the whole game. Every other
 *          file includes this one. It holds all the libraries, the
 *          constants (no hardcoded numbers anywhere else!), and the
 *          function prototypes.
 *
 *          If you ever want to change a number in the game (like how
 *          fast the ship moves, how many lives the player gets, or
 *          how many aliens there are), change it RIGHT HERE.
 *
 * Author:  Initial work by Prof. Andy Harbert
 *          Prof. Pat Smith modifications (December 2021, 2024 upgrade to 3.0)
 *          Student: Xavier Schoen
 */

 // ---- Libraries we need ----
#include <iostream>           // lets us print things to the console (like error messages)
#include <vector>             // gives us the vector container for holding aliens and missiles
#include <string>             // lets us use string and to_string for the score and lives text
#include <cstdlib>            // gives us rand() and srand() for picking random numbers
#include <ctime>              // gives us time() so we can seed the random number generator
using namespace std;

#include <SFML/Graphics.hpp>  // SFML graphics library (window, sprites, textures, text)
#include <SFML/System.hpp>    // SFML clock (used to time how often aliens fire)
using namespace sf;

// ---- Window size ----
const int   WINDOW_WIDTH = 800;    // how wide the game window is in pixels
const int   WINDOW_HEIGHT = 600;    // how tall the game window is in pixels

// ---- How far things move every frame ----
const float SHIP_MOVE_DISTANCE = 5.0f;   // how many pixels the ship moves per frame
const float MISSILE_MOVE_DISTANCE = 8.0f;   // how many pixels the player missile moves up per frame
const float ALIEN_MISSILE_SPEED = 4.0f;   // how many pixels the alien missile moves down per frame
const float ZERO_DISTANCE = 0.0f;   // used when we don't want to move on one of the axes

// ---- Where the ship starts on screen ----
const float SHIP_START_X_DIVISOR = 2.0f;   // divide window width by this to get the middle
const float SHIP_START_Y_DIVISOR = 1.15f;  // makes the ship sit near the bottom of the window
const float MISSILE_OFFSET_X = 20.0f;  // shift the missile right a bit so it comes out of ship's middle
const float MISSILE_OFFSET_Y = -30.0f; // shift the missile up so it spawns just above the ship

// ---- How big each sprite should be drawn ----
const float SHIP_SCALE_X = 1.5f;   // how much wider to draw the ship
const float SHIP_SCALE_Y = 1.5f;   // how much taller to draw the ship
const float BG_SCALE_X = 1.5f;   // stretch background wide enough to fill window
const float BG_SCALE_Y = 1.5f;   // stretch background tall enough to fill window
const float MISSILE_SCALE_X = 1.0f;   // missile is normal width (1.0 means no change)
const float MISSILE_SCALE_Y = 1.0f;   // missile is normal height
const float ALIEN_SCALE_X = 1.0f;   // alien is normal width
const float ALIEN_SCALE_Y = 1.0f;   // alien is normal height

// ---- Edges of the screen ----
const float SCREEN_LEFT_EDGE = 0.0f;   // x position of the left wall
const float SCREEN_TOP_EDGE = 0.0f;   // y position of the top of the screen
const float SCREEN_RIGHT_EDGE = 800.0f; // x position of the right wall (matches window width)

// ---- Settings for the alien army ----
const int   ALIEN_COUNT = 10;     // how many aliens we start with
const float ALIEN_START_X = 50.0f;  // x spot where the leftmost alien starts
const float ALIEN_START_Y = 50.0f;  // y spot where the whole top row starts
const float ALIEN_SPACING_X = 70.0f;  // how many pixels between each alien
const float ALIEN_STEP = 1.0f;   // how far the army slides sideways each frame (small = slow)
const float ALIEN_DROP = 30.0f;  // how far down the army drops when it hits a wall
const float ALIEN_RIGHT_BOUND = 750.0f; // how far right the army can go before bouncing
const float ALIEN_LEFT_BOUND = 10.0f;  // how far left the army can go before bouncing

// ---- Settings for alien shooting ----
const int   MAX_ALIEN_MISSILES = 3;      // most alien missiles allowed on screen at one time
const float ALIEN_FIRE_MIN_SECONDS = 1.0f;   // shortest wait between alien shots
const float ALIEN_FIRE_MAX_SECONDS = 2.5f;   // longest wait between alien shots
const float ALIEN_MISSILE_OFFSET_X = 15.0f;  // shift alien missile right so it spawns at alien's center
const float ALIEN_MISSILE_OFFSET_Y = 20.0f;  // shift alien missile down so it spawns just below the alien

// ---- Settings for collision detection (when two things crash into each other) ----
const float HIT_RADIUS = 30.0f;  // if two things are closer than this, count it as a hit

// ---- Game rules ----
const int   PLAYER_STARTING_LIVES = 3;      // how many lives the player starts with
const int   POINTS_PER_ALIEN = 10;     // how many points the player earns for killing one alien
const float RESPAWN_PAUSE_SECONDS = 1.0f;   // how long the screen pauses after the ship gets hit
const float INVULNERABLE_SECONDS = 2.0f;   // how long the ship can't be hit after respawning (no chain deaths)
const int   STARTING_SCORE = 0;      // every game starts with zero points
const int   NO_LIVES_LEFT = 0;      // when lives drops to this number, the game ends

// ---- HUD text settings (Score, Lives, and the big game over message) ----
const unsigned int HUD_TEXT_SIZE = 20;     // font size for the score and lives text
const float HUD_LIVES_X = 10.0f;  // x position for the "Lives:" text (top-left corner)
const float HUD_LIVES_Y = 10.0f;  // y position for the "Lives:" text
const float HUD_SCORE_X = 650.0f; // x position for the "Score:" text (top-right area)
const float HUD_SCORE_Y = 10.0f;  // y position for the "Score:" text
const float MESSAGE_X = 290.0f; // x position for the big "YOU WIN" / "GAME OVER" text
const float MESSAGE_Y = 260.0f; // y position for the big message
const unsigned int MESSAGE_SIZE = 40;     // font size for the big message (bigger than HUD)

// ---- Numbers used to tell each Pixie type apart ----
// Every Pixie gets one of these so we know what kind of thing it is.
const int UNDEFINED_PIXIE = 0;   // type was not set yet
const int PLAYER_SHIP_PIXIE = 1;   // this Pixie is the player's ship
const int PLAYER_MISSILE_PIXIE = 2;   // this Pixie is a missile fired by the player
const int BACKGROUND_PIXIE = 3;   // this Pixie is the starfield background
const int ALIEN_PIXIE = 4;   // this Pixie is an alien
const int ALIEN_MISSILE_PIXIE = 5;   // this Pixie is a missile fired by an alien

// ---- Forward declarations ----
// These tell the compiler "these classes exist somewhere" so the includes work cleanly.
class Pixie;   // the actual class is in Pixie.h
class Army;    // the actual class is in Army.h

#include "Pixie.h"   // bring in the full Pixie class (must come BEFORE Army since Army uses Pixie)
#include "Army.h"    // bring in the full Army class

// ---- Function prototypes (the actual code is in gameFunctions.cpp) ----
void moveShip(Pixie& ship);                            // reads arrow keys and moves the ship
bool checkCollision(const Pixie& a, const Pixie& b);   // returns true if two Pixies are touching