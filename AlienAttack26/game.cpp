/*
 * File:    game.cpp
 * Date:    Spring 2026
 * Purpose: This is the main file for Alien Attack. It sets up the window
 *          and all the game objects, then runs the main loop until somebody
 *          wins, somebody loses, or the player closes the window.
 *
 *          Every frame the game loop does the same four things:
 *             1. handle input (closing the window, firing missiles)
 *             2. update game state (move stuff, check for hits)
 *             3. update the HUD text (score and lives)
 *             4. draw everything and show it on screen
 *
 * Author:  Initial work by Prof. Andy Harbert
 *          Prof. Pat Smith modifications (December 2021, 2024 upgrade to 3.0)
 *          Student: Xavier Schoen
 */

#include "gameHeader.h"

 /*
  * Name:    main
  * Purpose: Where the whole program starts. Creates the window, builds the
  *          ship and background and missile and army, then loops forever
  *          handling input, updates, and drawing until the player quits or
  *          the game ends.
  * Input:   none
  * Returns: 0 when the game ends cleanly, EXIT_FAILURE if the font won't load
  */
int main()
{
    // ---- Create the game window ----
    RenderWindow window(VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "Aliens!");  // the main game window
    window.setFramerateLimit(60);   // lock at 60 frames per second so the game doesn't run too fast

    // ---- Figure out where the ship should start ----
    float shipStartX = window.getSize().x / SHIP_START_X_DIVISOR;   // center the ship horizontally
    float shipStartY = window.getSize().y / SHIP_START_Y_DIVISOR;   // place the ship near the bottom

    // ---- Create the player-side Pixies (ship, background, player missile) ----
    Pixie* ship = new Pixie("ship.png", shipStartX, shipStartY, PLAYER_SHIP_PIXIE);                 // player ship
    Pixie* background = new Pixie("stars.jpg", SCREEN_LEFT_EDGE, SCREEN_TOP_EDGE, BACKGROUND_PIXIE);  // starfield
    Pixie* missile = new Pixie("missile.png", shipStartX, shipStartY, PLAYER_MISSILE_PIXIE);        // player missile

    ship->setScale(SHIP_SCALE_X, SHIP_SCALE_Y);            // make the ship a bit bigger
    background->setScale(BG_SCALE_X, BG_SCALE_Y);          // stretch the background to fill the window
    missile->setScale(MISSILE_SCALE_X, MISSILE_SCALE_Y);   // missile is normal size

    // ---- Create the alien army (the Army builds all the aliens by itself) ----
    Army* army = new Army();        // we don't touch individual aliens -- we just talk to the Army

    // ---- Game state variables ----
    bool  isMissileInFlight = false;                  // is the player's missile on screen right now?
    int   playerLives = PLAYER_STARTING_LIVES;  // how many lives the player has left
    int   playerScore = STARTING_SCORE;         // the player's current score
    bool  gameOver = false;                  // has the game ended yet?
    bool  playerWon = false;                  // if the game ended, did the player win?
    bool  isRespawning = false;                  // are we in the brief pause after a hit?
    bool  isInvulnerable = false;                  // is the ship in its safe window after respawning?
    Clock respawnTimer;                               // times the brief respawn pause
    Clock invulnerabilityTimer;                       // times the safe window after a respawn

    // ---- Load the font for the HUD (score, lives, and end-of-game message) ----
    // We try the Windows system font folder first since it's almost always there.
    // If that somehow fails, we try the project folder as a backup.
    Font font;                                                          // the font object
    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf"))            // try the system font first
    {
        if (!font.openFromFile("arial.ttf"))                            // fall back to the project folder
        {
            cout << "ERROR: couldn't load arial.ttf anywhere." << endl;
            return EXIT_FAILURE;                                         // give up if neither works
        }
    }

    // ---- Set up the "Lives:" text in the top-left corner ----
    Text livesText(font);                                    // SFML 3.0 needs the font in the constructor
    livesText.setCharacterSize(HUD_TEXT_SIZE);               // how big the text is
    livesText.setFillColor(Color::White);                    // white text
    livesText.setPosition({ HUD_LIVES_X, HUD_LIVES_Y });     // top-left corner of the window

    // ---- Set up the "Score:" text in the top-right corner ----
    Text scoreText(font);                                    // same idea -- font in the constructor
    scoreText.setCharacterSize(HUD_TEXT_SIZE);               // same size as the lives text
    scoreText.setFillColor(Color::White);                    // white text
    scoreText.setPosition({ HUD_SCORE_X, HUD_SCORE_Y });     // top-right area

    // ---- Set up the big end-of-game message (only shown when game ends) ----
    Text messageText(font);                                  // the big "YOU WIN" or "GAME OVER" text
    messageText.setCharacterSize(MESSAGE_SIZE);              // bigger font for impact
    messageText.setFillColor(Color::Yellow);                 // yellow so it stands out
    messageText.setPosition({ MESSAGE_X, MESSAGE_Y });       // roughly centered on the screen

    // =========================================================================
    // MAIN GAME LOOP -- runs every frame until the window closes
    // =========================================================================
    while (window.isOpen())
    {
        // -------- PART 1: HANDLE INPUT EVENTS --------
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();   // player clicked the X -- shut the window down
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                // only handle the space bar, and only if the game isn't over
                if (keyPressed->scancode == sf::Keyboard::Scancode::Space && !gameOver)
                {
                    // only fire if there isn't already a missile in the air
                    if (!isMissileInFlight)
                    {
                        // spawn the missile just above the ship's current position
                        missile->setPosition(ship->getX() + MISSILE_OFFSET_X,
                            ship->getY() + MISSILE_OFFSET_Y);
                        isMissileInFlight = true;   // mark it as active so it gets drawn and moved
                    }
                }
            }
        }

        // -------- PART 2: UPDATE GAME STATE (only if game is still running) --------
        if (!gameOver)
        {
            if (isRespawning)
            {
                // we're in the brief pause after the ship got hit
                // nothing moves for the player during this pause -- just wait it out
                if (respawnTimer.getElapsedTime().asSeconds() >= RESPAWN_PAUSE_SECONDS)
                {
                    isRespawning = false;                            // pause is over
                    ship->setPosition(shipStartX, shipStartY);       // put the ship back at the start
                    isInvulnerable = true;                           // give a brief safe window
                    invulnerabilityTimer.restart();                  // start counting the safe window
                }
            }
            else
            {
                // ---- Normal gameplay ----

                // if the safe window is active, check whether it's expired yet
                if (isInvulnerable &&
                    invulnerabilityTimer.getElapsedTime().asSeconds() >= INVULNERABLE_SECONDS)
                {
                    isInvulnerable = false;   // safe window is over -- ship can be hit again
                }

                // move the ship left or right based on the arrow keys
                moveShip(*ship);

                // if the player missile is flying, move it up and check if it left the screen
                if (isMissileInFlight)
                {
                    missile->move(ZERO_DISTANCE, -MISSILE_MOVE_DISTANCE);   // slide upward
                    if (missile->getY() < SCREEN_TOP_EDGE)                   // past the top edge?
                    {
                        isMissileInFlight = false;                            // reset -- can fire again
                    }
                }

                // tell the army to do its thing (move aliens, fire missiles, etc.)
                army->update();

                // did the player's missile hit an alien?
                if (isMissileInFlight && army->checkPlayerMissileHit(*missile))
                {
                    isMissileInFlight = false;          // missile is used up -- hide it
                    playerScore += POINTS_PER_ALIEN;    // add points for the kill
                }

                // did any alien missile hit the ship? (skip this check during the safe window)
                if (!isInvulnerable && army->checkShipHit(*ship))
                {
                    playerLives--;                         // take away one life
                    army->clearMissiles();                 // wipe the screen so no chain deaths
                    if (playerLives <= NO_LIVES_LEFT)
                    {
                        gameOver = true;                    // out of lives -- game ends
                        playerWon = false;                  // the aliens won
                    }
                    else
                    {
                        isRespawning = true;                // start the brief respawn pause
                        respawnTimer.restart();             // reset the timer for the pause
                    }
                }

                // did the aliens drop all the way to the ship's level? if so they win
                if (army->hasReachedShip(ship->getY()))
                {
                    gameOver = true;     // game is over
                    playerWon = false;   // aliens made it -- player loses
                }

                // did the player kill every alien? if so the player wins
                if (army->isEmpty())
                {
                    gameOver = true;    // game is over
                    playerWon = true;   // player wiped them all out -- player wins
                }
            }
        }

        // -------- PART 3: UPDATE THE HUD TEXT --------
        // we rebuild these strings every frame so lives and score stay current
        livesText.setString("Lives: " + to_string(playerLives));   // shows "Lives: 3" etc.
        scoreText.setString("Score: " + to_string(playerScore));   // shows "Score: 40" etc.

        // -------- PART 4: DRAW EVERYTHING --------
        background->draw(window);   // background goes first (everything else goes on top)

        // hide the ship during the brief respawn pause, otherwise draw it normally
        if (!isRespawning)
        {
            ship->draw(window);    // draw the ship sprite
        }

        if (isMissileInFlight)
        {
            missile->draw(window);   // only draw the player missile if it's actually flying
        }

        army->draw(window);          // army draws all its aliens and missiles

        // HUD text goes on top of everything
        window.draw(livesText);      // shows the lives count
        window.draw(scoreText);      // shows the score

        // if the game ended, show the win/lose message on top of everything else
        if (gameOver)
        {
            if (playerWon)
            {
                messageText.setString("YOU WIN!!!!!!!!");    // player killed every alien
            }
            else
            {
                messageText.setString("GAME OVER YOU SUCK");   // player lost (no lives or aliens reached the ship)
            }
            window.draw(messageText);                 // draw the big message
        }

        window.display();   // flip the buffer -- actually show this frame on screen

    } // end of main game loop

    // ---- Clean up heap memory before the program ends ----
    delete ship;         // free ship memory
    delete background;   // free background memory
    delete missile;      // free player missile memory
    delete army;         // Army's destructor cleans up its aliens and missiles

    return 0;
}