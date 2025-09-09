#pragma once
#include "ofMain.h"
#include "SpriteAtlas.h"

// Centralized assets (spritesheet + audio). Load once and share pointers.
struct Assets {
    // --- Sprites ---
    SpriteAtlas atlas;
    std::string SPRITESHEET_PATH = "images/spritesheet.png";

    // --- Audio ---
    ofSoundPlayer point, wing, die, bang;

    // Define atlas sub-rectangles (pixel-perfect coordinates)
    void registerFrames() {
        // name          x   y   w   h
        atlas.add("bg",          3,   0, 144, 256);  // sky tile
        atlas.add("ground",    215,  10, 168,  56);  // ground strip

        // Pipes
        atlas.add("pipeTop",    152,   3,  26, 160); // top pipe (upright)
        atlas.add("pipeBottom", 180,   3,  26, 160); // bottom pipe

        // Bird (3-frame flap)
        atlas.add("bird0",      381, 187,  17,  12);
        atlas.add("bird1",      381, 213,  17,  12);
        atlas.add("bird2",      381, 239,  17,  12);

        // Score digits
        atlas.add("digit0", 254, 98, 12, 18);
        atlas.add("digit1", 238, 80,  8, 18);
        atlas.add("digit2", 325,148, 12, 18);
        atlas.add("digit3", 339,148, 12, 18);
        atlas.add("digit4", 353,148, 12, 18);
        atlas.add("digit5", 367,148, 12, 18);
        atlas.add("digit6", 325,172, 12, 18);
        atlas.add("digit7", 339,172, 12, 18);
        atlas.add("digit8", 353,172, 12, 18);
        atlas.add("digit9", 367,172, 12, 18);

        // UI
        atlas.add("GameOver",   152,173, 96, 21);
        atlas.add("FlappyBird", 152,200, 89, 24);
        atlas.add("GetReady!",  254, 71, 92, 25);
        atlas.add("ScoreBoard", 260,195,113, 57);
        atlas.add("NewScore",   214,126, 16,  7);

        // Medals
        atlas.add("Bronze",     214,102, 22, 22);
        atlas.add("Silver",     214, 78, 22, 22);
        atlas.add("Gold",       384,154, 22, 22);
        atlas.add("Platinum",   384,130, 22, 22);
    }

    // Load spritesheet + audio. Call once at startup.
    bool load() {
        bool ok = atlas.load(SPRITESHEET_PATH);
        if (ok) registerFrames();

        ok &= point.load("audio/point.mp3");
        ok &= wing .load("audio/wing.mp3");
        ok &= die  .load("audio/die.mp3");
        ok &= bang .load("audio/bang.mp3");

        point.setMultiPlay(true);
        wing .setMultiPlay(true);
        die  .setMultiPlay(true);
        bang .setMultiPlay(false);
        return ok;
    }
};
