#pragma once
#include "GameState.h"
#include "ofMain.h"
#include "Assets.h"
#include <array>
#include <algorithm>
#include <cmath>

// Start screen:
// - Ground scrolls
// - "FlappyBird" logo and bird gently bob
// - First Space/Enter starts and flaps immediately
class StartScreenState : public GameState {
public:
    GameState** stateRef = nullptr;
    GameState*  playRef  = nullptr;
    void setAssets(Assets* a) { assets = a; }

    // Layout / scales
    int   BG_SCALE_I     = 3;
    int   GROUND_SCALE_I = 3;
    int   BIRD_SCALE_I   = 5;   // keep in sync with PlayState
    int   LOGO_SCALE_I   = 6;   // "FlappyBird"
    int   READY_SCALE_I  = 4;   // "GetReady!"

    // Positions & bobbing
    float LOGO_BASE_Y_FRAC = 0.28f;
    float READY_GAP_PX     = 40.0f;
    float LOGO_BOB_AMPL_PX = 12.0f;
    float BIRD_BOB_AMPL_PX = 6.0f;
    float BOB_SPEED_RAD    = 2.2f;

    // Idle flap
    float BIRD_ANIM_FPS = 8.0f;
    std::array<const char*,3> BIRD_SEQ{ "bird0","bird1","bird2" };
    int   birdAnimIndex = 0;
    float animPeriod = 0.0f;
    float nextAnimTime = 0.0f;

    // Match PlayState starting bird position
    float START_BIRD_X      = 100.0f;
    float START_BIRD_Y_FRAC = 0.50f;

    // Ground scroll (same as gameplay)
    float GROUND_SCROLL_SPEED = 3.0f;
    float groundOff = 0.0f;

    float FLOOR_Y = 900.0f;

    void enter() override {
        if (assets) {
            const auto& gr = assets->atlas.get("ground").src;
            FLOOR_Y = ofGetHeight() - gr.height * GROUND_SCALE_I;
        }
        groundOff = 0.0f;

        birdAnimIndex = 0;
        animPeriod   = 1.0f / std::max(1.0f, BIRD_ANIM_FPS);
        nextAnimTime = ofGetElapsedTimef() + animPeriod;
    }

    void update() override {
        // Slow flap
        float now = ofGetElapsedTimef();
        if (now >= nextAnimTime) {
            birdAnimIndex = (birdAnimIndex + 1) % (int)BIRD_SEQ.size();
            nextAnimTime += animPeriod;
        }
        // Scroll ground continuously
        groundOff += GROUND_SCROLL_SPEED;
    }

    void draw() override {
        drawBackground();
        drawGround();

        // Bobbing
        float t   = ofGetElapsedTimef();
        float osc = std::sin(t * BOB_SPEED_RAD);

        // Logo
        const auto& logo = assets->atlas.get("FlappyBird").src;
        float lw = logo.width * LOGO_SCALE_I, lh = logo.height * LOGO_SCALE_I;
        float baseLy = ofGetHeight() * LOGO_BASE_Y_FRAC;
        float lx     = std::floor(ofGetWidth()*0.5f - lw*0.5f);
        float ly     = std::floor(baseLy + osc * LOGO_BOB_AMPL_PX);
        ofSetColor(255);
        assets->atlas.img.getTexture().drawSubsection(lx, ly, lw, lh, logo.x, logo.y, logo.width, logo.height);

        // Bird at gameplay spot (bobs gently)
        const char* birdFrame = BIRD_SEQ[birdAnimIndex];
        const auto& br = assets->atlas.get(birdFrame).src;
        float bw = br.width  * BIRD_SCALE_I, bh = br.height * BIRD_SCALE_I;
        float baseCy = ofGetHeight() * START_BIRD_Y_FRAC;
        float cx     = START_BIRD_X;
        float cy     = baseCy + osc * BIRD_BOB_AMPL_PX;
        float bx     = std::floor(cx - bw*0.5f);
        float by     = std::floor(cy - bh*0.5f);
        assets->atlas.img.getTexture().drawSubsection(bx, by, bw, bh, br.x, br.y, br.width, br.height);

        // "Get Ready!" (no bob)
        float basePairBottom = std::max(baseLy + lh, (baseCy - bh*0.5f) + bh);
        const auto& ready = assets->atlas.get("GetReady!").src;
        float rw = ready.width * READY_SCALE_I, rh = ready.height * READY_SCALE_I;
        float rx = std::floor(ofGetWidth()*0.5f - rw*0.5f);
        float ry = std::floor(basePairBottom + READY_GAP_PX);
        assets->atlas.img.getTexture().drawSubsection(rx, ry, rw, rh, ready.x, ready.y, ready.width, ready.height);
    }

    void keyPressed(int key) override {
        // Space/Enter starts and immediately flaps once in PlayState
        if ((key == ' ' || key == OF_KEY_RETURN) && stateRef && playRef) {
            *stateRef = playRef;
            playRef->enter();
            playRef->keyPressed(' '); // first flap on the first frame
        }
    }

private:
    Assets* assets = nullptr;

    void drawBackground() {
        const auto& r = assets->atlas.get("bg").src;
        float tileW = r.width * BG_SCALE_I, tileH = r.height* BG_SCALE_I;
        float y = std::floor(FLOOR_Y - tileH);
        ofSetColor(255);
        for (float x=0; x<ofGetWidth(); x+=tileW)
            assets->atlas.img.getTexture().drawSubsection(x, y, tileW, tileH, r.x, r.y, r.width, r.height);
    }

    void drawGround() {
        const auto& r = assets->atlas.get("ground").src;
        float tileW = r.width  * GROUND_SCALE_I, tileH = r.height * GROUND_SCALE_I;
        float y = std::floor(FLOOR_Y);
        float startX = std::floor(std::fmod(-groundOff, tileW));
        if (startX > 0) startX -= tileW;
        ofSetColor(255);
        for (float x=startX; x<ofGetWidth(); x+=tileW)
            assets->atlas.img.getTexture().drawSubsection(x, y, tileW, tileH, r.x, r.y, r.width, r.height);
    }
};
