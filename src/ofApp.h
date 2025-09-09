#pragma once

#include "ofMain.h"
#include "GameState.h"
#include "StartScreenState.h"
#include "PlayState.h"
#include "LoseState.h"
#include "Assets.h"
#include "PauseState.h"

// App shell: owns states and shared assets, forwards events to active state.
class ofApp : public ofBaseApp {
public:
    void setup();
    void update();
    void draw();
    void keyPressed(int key);

    // States
    StartScreenState startState;
    PlayState        playState;
    LoseState        loseState;
    PauseState       pauseState;
    GameState*       currentState = nullptr; // pointer to active state

    // Shared assets (loaded once)
    Assets assets;

    // No-op handlers (required by ofBaseApp vtable on some toolchains)
    void keyReleased(int key);
    void mouseMoved(int x, int y);
    void mouseDragged(int x, int y, int button);
    void mousePressed(int x, int y, int button);
    void mouseReleased(int x, int y, int button);
    void mouseEntered(int x, int y);
    void mouseExited(int x, int y);
    void windowResized(int w, int h);
    void dragEvent(ofDragInfo dragInfo);
    void gotMessage(ofMessage msg);

private:
    void setupStates();  // connect state pointers and call enter() on the start state
};
