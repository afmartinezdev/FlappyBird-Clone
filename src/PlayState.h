#pragma once
#include "GameState.h"
#include "ofMain.h"
#include "PipePair.h"
#include "LoseState.h"
#include "Assets.h"
#include <vector>
#include <array>
#include <algorithm>
#include <string>
#include <cmath>

// Core gameplay: physics, pipes, scoring, recursion-based collisions.
class PlayState : public GameState {
public:
    void setAssets(Assets* a) { assets = a; }

    // wired from ofApp
    GameState** stateRef=nullptr;
    GameState*  loseRef =nullptr;
    GameState*  pauseRef=nullptr;   // target when pressing Enter

    // scales
    int BG_SCALE_I=3, GROUND_SCALE_I=3, BIRD_SCALE_I=5, PIPE_SCALE_I=5;

    // bird pose/anim
    float birdX=0, birdY=0, birdVel=0, birdAngle=0;
    const char* BIRD_FRAME="bird0"; float birdBaseW=34, birdBaseH=24;

    // hitbox (ellipse)
    const float HITBOX_W_FRAC=0.86f, HITBOX_H_FRAC=0.78f;
    float birdRx=0, birdRy=0;

    float BIRD_ANIM_FPS=16.0f; std::array<const char*,3> BIRD_SEQ{"bird0","bird1","bird2"};
    int birdAnimIndex=0; float animPeriod=0, nextAnimTime=0;

    // tilt mapping based on vertical velocity
    float TILT_UP_MAX_DEG=-35.0f, TILT_DOWN_MAX_DEG=90.0f, TILT_TARGET_VEL_MIN=-8.0f, TILT_TARGET_VEL_MAX=10.0f;
    float TILT_RISE_RATE=0.32f, TILT_FALL_RATE=0.045f, TILT_SHAPE_UP=1.4f, TILT_SHAPE_DOWN=2.1f;

    // physics & pipe speed
    const float GRAVITY=0.18f, JUMP=-8.0f, PIPE_SPEED=3.0f;

    // spawn/gap tuning
    const float GAP_MIN=300.0f, GAP_MAX=380.0f, GAP_MIN_FLOOR=280.0f;
    const float SPAWN_SPACING_MIN=450.0f, SPAWN_SPACING_MAX=550.0f;
    const float MAX_GAP_STEP=240.0f, GAP_BORDER=120.0f;

    // digits (HUD)
    int   DIGIT_SCALE_I=4, DIGIT_SPACING_BASE_PX=1;
    float SCORE_Y=40.0f; bool SCORE_SHADOW=true;

    // world scroll
    float FLOOR_Y=900.0f, groundOff=0.0f;

    // Parallax background (scrolls slower than ground)
    float bgOff=0.0f;
    float bgSpeedFactor=0.5f;

    bool  gameOver=false;

    std::vector<PipePair> pipes; int score=0;

    Assets* assets=nullptr;

    // spawn tracking
    float pxSinceSpawn=0, nextSpacing=520, lastGapCenter=-1;

    // Session best (stored in-process; shown on Lose screen only)
    static int& bestRef(){ static int v=0; return v; }

    void enter() override {
        birdX=100.0f; birdY=ofGetHeight()*0.5f; birdVel=0; birdAngle=0;
        birdAnimIndex=0; BIRD_FRAME=BIRD_SEQ[0];
        animPeriod=1.0f/std::max(1.0f,BIRD_ANIM_FPS); nextAnimTime=ofGetElapsedTimef()+animPeriod;

        if (assets) { const auto& br=assets->atlas.get(BIRD_FRAME).src; birdBaseW=br.width; birdBaseH=br.height; }
        birdRx=std::round(birdBaseW*BIRD_SCALE_I*0.5f*HITBOX_W_FRAC);
        birdRy=std::round(birdBaseH*BIRD_SCALE_I*0.5f*HITBOX_H_FRAC);

        if (assets) { const auto& gr=assets->atlas.get("ground").src; FLOOR_Y=ofGetHeight()-gr.height*GROUND_SCALE_I; }

        pipes.clear(); score=0; gameOver=false;
        pxSinceSpawn=0; nextSpacing=520; lastGapCenter=-1;
        groundOff=0; bgOff=0;
    }

    void update() override {
        if (!gameOver) {
            birdVel += GRAVITY; birdY += birdVel;
            updateBirdAnim(); updateBirdTilt();

            groundOff += PIPE_SPEED;
            bgOff     += PIPE_SPEED * bgSpeedFactor; // parallax

            spawnIfReady(); updatePipesAndScore(); checkCollisions(); cleanupPipes();
        } else {
            handleDeathFall();
        }
    }

    void draw() override {
        drawBackground();
        drawPipes();
        drawGround();
        drawBird();

        // Current score HUD using digit sprites (no fonts)
        drawDigitsCentered(score, SCORE_Y, DIGIT_SCALE_I, DIGIT_SPACING_BASE_PX, SCORE_SHADOW);
    }

    void keyPressed(int key) override {
        // Pause (separate state)
        if (key == OF_KEY_RETURN && stateRef && pauseRef) { *stateRef = pauseRef; return; }

        // flap
        if (!gameOver && key==' ') {
            birdVel = JUMP;
            if (assets && assets->wing.isLoaded()) assets->wing.play();
            return;
        }
        if (key=='h'||key=='H') { showHit=!showHit; return; }

        // optional debug bump
        if (!gameOver && (key=='p'||key=='P')) {
            score += 5;
            if (assets && assets->point.isLoaded()) assets->point.play();
            return;
        }
    }

private:
    bool showHit=false;

    void drawBackground() {
        const auto& r=assets->atlas.get("bg").src;
        float w=r.width*BG_SCALE_I, h=r.height*BG_SCALE_I, y=std::floor(FLOOR_Y-h);
        ofSetColor(255);

        float sx=std::floor(std::fmod(-bgOff, w)); if (sx>0) sx-=w;
        for (float x=sx; x<ofGetWidth(); x+=w)
            assets->atlas.img.getTexture().drawSubsection(x,y,w,h,r.x,r.y,r.width,r.height);
    }

    void drawGround() {
        const auto& r=assets->atlas.get("ground").src;
        float w=r.width*GROUND_SCALE_I, h=r.height*GROUND_SCALE_I, y=std::floor(FLOOR_Y);
        float sx=std::floor(std::fmod(-groundOff, w)); if (sx>0) sx-=w;
        ofSetColor(255);
        for (float x=sx; x<ofGetWidth(); x+=w)
            assets->atlas.img.getTexture().drawSubsection(x,y,w,h,r.x,r.y,r.width,r.height);
    }

    void drawPipes() {
        ofSetColor(255);
        for (const auto& p: pipes) {
            p.draw(FLOOR_Y);
            if (showHit) {
                ofPushStyle();
                ofFill();  ofSetColor(255,0,0,120);
                ofDrawRectangle(p.topRect); ofDrawRectangle(p.bottomRect);
                ofNoFill();ofSetColor(255,0,0,220);
                ofDrawRectangle(p.topRect); ofDrawRectangle(p.bottomRect);
                ofPopStyle();
            }
        }
    }

    void drawBird() {
        const auto& br=assets->atlas.get(BIRD_FRAME).src;
        float dw=br.width*BIRD_SCALE_I, dh=br.height*BIRD_SCALE_I;
        ofPushMatrix(); ofTranslate(std::floor(birdX), std::floor(birdY)); ofRotateDeg(birdAngle);
        assets->atlas.img.getTexture().drawSubsection(-dw*0.5f,-dh*0.5f,dw,dh,br.x,br.y,br.width,br.height);
        ofPopMatrix();

        if (showHit){
            ofPushStyle();
            ofFill();   ofSetColor(0,255,0,120); ofDrawEllipse(birdX,birdY,birdRx*2,birdRy*2);
            ofNoFill(); ofSetColor(0,255,0,220); ofDrawEllipse(birdX,birdY,birdRx*2,birdRy*2);
            ofSetColor(255,0,255,180); ofDrawLine(0,FLOOR_Y, ofGetWidth(), FLOOR_Y);
            ofPopStyle();
        }
    }

    // digits helpers
    float measureDigitsWidth(const std::string& s, int scaleI, int spacing) const {
        int raw=0; for (char c: s) raw += (int)assets->atlas.get("digit"+std::string(1,c)).src.width;
        raw += std::max(0,(int)s.size()-1)*spacing; return raw*scaleI;
    }
    void drawDigitsCentered(int v,float y,int scaleI,int spacing,bool shadow){
        std::string s=std::to_string(std::max(0,v)); float w=measureDigitsWidth(s,scaleI,spacing);
        float x=std::floor(ofGetWidth()*0.5f - w*0.5f), yy=std::floor(y);
        if (shadow){ ofSetColor(0,0,0,110); drawDigitsRaw(s,x+scaleI,yy+scaleI,scaleI,spacing); }
        ofSetColor(255); drawDigitsRaw(s,x,yy,scaleI,spacing);
    }
    void drawDigitsRaw(const std::string& s,float x,float y,int scaleI,int spacing){
        float cur=x; for (char c: s){
            const auto& r=assets->atlas.get(std::string("digit")+c).src;
            float w=r.width*scaleI,h=r.height*scaleI;
            assets->atlas.img.getTexture().drawSubsection(std::floor(cur),std::floor(y),w,h,r.x,r.y,r.width,r.height);
            cur+=w+spacing*scaleI;
        }
    }

    // anim/tilt
    void updateBirdAnim(){
        if (gameOver) return;
        animPeriod=1.0f/std::max(1.0f,BIRD_ANIM_FPS);
        float now=ofGetElapsedTimef();
        if (now>=nextAnimTime){
            birdAnimIndex=(birdAnimIndex+1)% (int)BIRD_SEQ.size();
            BIRD_FRAME=BIRD_SEQ[birdAnimIndex];
            nextAnimTime+=animPeriod;
        }
    }
    void updateBirdTilt(){
        float v=ofClamp(birdVel,TILT_TARGET_VEL_MIN,TILT_TARGET_VEL_MAX);
        float t=ofMap(v,TILT_TARGET_VEL_MIN,TILT_TARGET_VEL_MAX,0.0f,1.0f,true);
        t=(v<0)?std::pow(t,TILT_SHAPE_UP):std::pow(t,TILT_SHAPE_DOWN);
        float target=ofLerp(TILT_UP_MAX_DEG,TILT_DOWN_MAX_DEG,t);
        float rate=(target<birdAngle)?TILT_RISE_RATE:TILT_FALL_RATE;
        birdAngle += (target-birdAngle)*rate;
    }

    inline bool ellipseIntersectsRect(float cx,float cy,float rx,float ry,const ofRectangle& r) const {
        float qx=ofClamp(cx, r.getLeft(), r.getRight()), qy=ofClamp(cy, r.getTop(), r.getBottom());
        float dx=(cx-qx)/rx, dy=(cy-qy)/ry; return dx*dx+dy*dy<=1.0f;
    }

    // spawns (randomized)
    void spawnIfReady() {
        pxSinceSpawn += PIPE_SPEED;
        if (pxSinceSpawn < nextSpacing) return;
        pxSinceSpawn = 0;

        // Randomize spacing + gap size + vertical center (with step limit)
        nextSpacing = ofRandom(SPAWN_SPACING_MIN, SPAWN_SPACING_MAX);

        float capPad = 8.0f * PIPE_SCALE_I;
        float safeTop = GAP_BORDER + capPad;
        float safeBottom = FLOOR_Y - GAP_BORDER - capPad;
        float containerH = std::max(0.0f, safeBottom - safeTop);

        float gap = ofRandom(GAP_MIN, GAP_MAX);
        gap = std::max(GAP_MIN_FLOOR, std::min(gap, std::max(20.0f, containerH - 2.0f)));

        float minC = safeTop + gap * 0.5f;
        float maxC = safeBottom - gap * 0.5f;
        float gapY;
        if (lastGapCenter < 0) {
            gapY = ofRandom(minC, maxC);
        } else {
            float lo = std::max(minC, lastGapCenter - MAX_GAP_STEP);
            float hi = std::min(maxC, lastGapCenter + MAX_GAP_STEP);
            if (lo > hi) std::swap(lo, hi);
            gapY = ofRandom(lo, hi);
        }
        lastGapCenter = gapY;

        pipes.emplace_back(ofGetWidth(), gapY, assets, PIPE_SCALE_I);
        pipes.back().speed   = PIPE_SPEED;
        pipes.back().gapSize = gap;
    }

    void updatePipesAndScore() {
        for (auto& p: pipes) {
            if (!gameOver) { p.speed=PIPE_SPEED; p.update(); p.recomputeHitboxes(FLOOR_Y); }
            if (!gameOver && !p.hasScored && p.centerX()<birdX) {
                p.hasScored=true; ++score;
                if (assets && assets->point.isLoaded()) assets->point.play();
            }
        }
    }

    void triggerDeath() {
        if (gameOver) return; gameOver=true;
        for (auto& p: pipes) p.speed=0.0f;

        if (assets && assets->bang.isLoaded()) assets->bang.play();
        if (assets && assets->die .isLoaded()) assets->die .play();

        if (birdVel<0.0f) birdVel = GRAVITY*1.2f;
    }

    void checkCollisions() {
        // Recursive collision (see collidePipesRecursive)
        if (collidePipesRecursive(0)) { triggerDeath(); return; }
        if (birdY - birdRy <= 0 || birdY + birdRy >= FLOOR_Y) { triggerDeath(); return; }
    }

    // Recursive collision over pipe array.
    bool collidePipesRecursive(size_t i) const {
        if (i >= pipes.size()) return false;
        const PipePair& p = pipes[i];
        bool hit = ellipseIntersectsRect(birdX,birdY,birdRx,birdRy,p.topRect) ||
                   ellipseIntersectsRect(birdX,birdY,birdRx,birdRy,p.bottomRect);
        return hit ? true : collidePipesRecursive(i+1);
    }

    void handleDeathFall() {
        birdVel += GRAVITY*1.25f; birdY += birdVel; updateBirdTilt();
        if (birdY + birdRy >= FLOOR_Y) {
            birdY = FLOOR_Y - birdRy;

            // Session best update & handoff to Lose state
            int oldBest = bestRef();
            bool isNew = (score > oldBest);
            if (isNew) bestRef() = score;

            auto* lose=static_cast<LoseState*>(loseRef);
            lose->setScore(score);
            lose->setBestFromPlay(bestRef(), isNew);
            lose->setFrozenWorld(pipes, birdX, birdY, birdAngle, BIRD_FRAME, BIRD_SCALE_I);
            *stateRef = loseRef; loseRef->enter();
        }
    }

    void cleanupPipes() {
        pipes.erase(std::remove_if(pipes.begin(), pipes.end(),
                                   [](const PipePair& p){ return p.isOffScreen(); }),
                    pipes.end());
    }
};
