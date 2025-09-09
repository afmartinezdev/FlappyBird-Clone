#pragma once
#include "GameState.h"
#include "ofMain.h"
#include "Assets.h"

// Pause overlay: freezes progress (PlayState isn't updated while paused).
class PauseState : public GameState {
public:
    GameState** stateRef = nullptr;  // set by ofApp
    GameState*  playRef  = nullptr;  // resume target
    void setAssets(Assets* a){ assets = a; }

    void enter() override {}
    void update() override {}

    void draw() override {
        // translucent dim over the whole screen (see-through)
        ofSetColor(0, 0, 0, 150);
        ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());

        // panel
        ofSetColor(255, 255, 255, 220);
        const float pw = 320, ph = 120;
        const float px = ofGetWidth() * 0.5f - pw * 0.5f;
        const float py = ofGetHeight() * 0.5f - ph * 0.5f;
        ofDrawRectangle(px, py, pw, ph);

        // inner dark to make text pop
        ofSetColor(0, 0, 0, 200);
        const float pad = 6;
        ofDrawRectangle(px + pad, py + pad, pw - 2*pad, ph - 2*pad);

        // text
        ofSetColor(255);
        ofDrawBitmapStringHighlight("PAUSED", px + 18, py + 46);
        ofDrawBitmapStringHighlight("Press Enter to resume", px + 18, py + 76);
    }

    void keyPressed(int key) override {
        if (key == OF_KEY_RETURN && stateRef && playRef) {
            *stateRef = playRef;   // resume without calling playRef->enter()
        }
    }

private:
    Assets* assets = nullptr;
};
