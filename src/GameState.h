#pragma once

// Minimal interface for screen states (Start, Play, Lose).
// ofApp owns one instance of each and points currentState at the active one.
class GameState {
public:
    virtual void enter() {}                 // called when this state becomes active
    virtual void update() {}                // per-frame game logic
    virtual void draw() {}                  // all drawing for this state
    virtual void keyPressed(int /*key*/) {} // input for this state

    virtual ~GameState() = default;
};
