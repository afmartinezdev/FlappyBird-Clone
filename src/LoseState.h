#pragma once
#include "GameState.h"
#include "ofMain.h"
#include "Assets.h"
#include "PipePair.h"
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

// Lose screen: shows frozen world snapshot, scoreboard, medals, and best score.
class LoseState : public GameState {
public:
    GameState** stateRef=nullptr;
    GameState*  startRef=nullptr;
    void setAssets(Assets* a) { assets = a; }

    void setScore(int s){ finalScore=s; }
    void setBestFromPlay(int best,bool isNew){ bestFromPlay=best; newBest=isNew; }

    void setFrozenWorld(const std::vector<PipePair>& pipes,
                        float bx,float by,float bAngle,
                        const std::string& birdFrame,int birdScaleI){
        frozenPipes=pipes;
        for (auto& p:frozenPipes) p.assets=assets;
        deadBirdX=bx; deadBirdY=by; deadBirdAngle=bAngle;
        deadBirdFrame=birdFrame; deadBirdScaleI=birdScaleI;
    }

    int   BG_SCALE_I=3, GROUND_SCALE_I=3, BOARD_SCALE_I=4, BANNER_SCALE_I=5;
    int   DIGIT_SCALE_I=2, DIGIT_SPACING=1, MEDAL_SCALE_I=4;
    float MEDAL_CX_FRAC=0.215f, MEDAL_CY_FRAC=0.57f;
    float SLIDE_DUR_SEC=0.45f; float FLOOR_Y=900.0f;

    void enter() override {
        if (assets) {
            const auto& gr=assets->atlas.get("ground").src;
            FLOOR_Y=ofGetHeight()-gr.height*GROUND_SCALE_I;
        }
        slideStartTime=ofGetElapsedTimef();
    }

    void update() override {}
    void draw() override {
        drawBackground(); drawFrozenPipes(); drawGround(); drawDeadBird();

        float t=(ofGetElapsedTimef()-slideStartTime)/std::max(0.001f,SLIDE_DUR_SEC);
        float e=1.0f-std::pow(1.0f-std::clamp(t,0.0f,1.0f),3.0f);
        float offsetY=(1.0f-e)*ofGetHeight();

        ofPushMatrix(); ofTranslate(0,offsetY);

        const auto& go=assets->atlas.get("GameOver").src;
        float goW=go.width*BANNER_SCALE_I, goH=go.height*BANNER_SCALE_I;
        float goX=std::floor(ofGetWidth()*0.5f-goW*0.5f);
        float goY=std::floor(ofGetHeight()*0.22f);
        ofSetColor(255);
        assets->atlas.img.getTexture().drawSubsection(goX,goY,goW,goH,go.x,go.y,go.width,go.height);

        const auto& sb=assets->atlas.get("ScoreBoard").src;
        float sbW=sb.width*BOARD_SCALE_I, sbH=sb.height*BOARD_SCALE_I;
        float sbX=std::floor(ofGetWidth()*0.5f-sbW*0.5f);
        float sbY=std::floor(ofGetHeight()*0.40f);
        assets->atlas.img.getTexture().drawSubsection(sbX,sbY,sbW,sbH,sb.x,sb.y,sb.width,sb.height);

        // Medal based on FINAL SCORE
        if (const char* medal = pickMedalForScore(finalScore)) {
            const auto& m = assets->atlas.get(medal).src;
            float mw = m.width * MEDAL_SCALE_I, mh = m.height * MEDAL_SCALE_I;
            float mcx = sbX + sbW * MEDAL_CX_FRAC;
            float mcy = sbY + sbH * MEDAL_CY_FRAC;
            float mx  = std::floor(mcx - mw * 0.5f);
            float my  = std::floor(mcy - mh * 0.5f);
            ofSetColor(255);
            assets->atlas.img.getTexture().drawSubsection(mx, my, mw, mh, m.x, m.y, m.width, m.height);
        }

        // Numbers on the board
        const float padR=11.0f*BOARD_SCALE_I;
        float rightEdge=sbX+sbW-padR;
        float scoreY=sbY+sbH*0.30f;
        float bestY =sbY+sbH*0.65f;

        drawNumRightAligned(finalScore,rightEdge,scoreY);
        drawNumRightAligned(bestFromPlay,rightEdge,bestY);

        // "NEW" badge when record broken
        if (newBest) {
            const auto& nb=assets->atlas.get("NewScore").src;
            float bw=nb.width * DIGIT_SCALE_I, bh=nb.height * DIGIT_SCALE_I;
            std::string bestStr = std::to_string(std::max(0,bestFromPlay));
            float bestW = measureDigitsWidth(bestStr, DIGIT_SCALE_I, DIGIT_SPACING);
            float gap = 6.0f * DIGIT_SCALE_I;
            float bx = std::floor(rightEdge - bestW - gap - bw);
            float by = std::floor(bestY + bh * 0.15f);
            ofSetColor(255);
            assets->atlas.img.getTexture().drawSubsection(bx, by, bw, bh, nb.x, nb.y, nb.width, nb.height);
        }

        ofPopMatrix();
    }

    void keyPressed(int key) override {
        if ((key==' ' || key==OF_KEY_RETURN) && stateRef && startRef) {
            *stateRef = startRef; startRef->enter();
        }
    }

private:
    Assets* assets=nullptr;

    std::vector<PipePair> frozenPipes;
    float deadBirdX=0, deadBirdY=0, deadBirdAngle=0; std::string deadBirdFrame="bird0"; int deadBirdScaleI=5;

    int  finalScore=0, bestFromPlay=0;
    bool newBest=false;

    float slideStartTime=0.0f;

    const char* pickMedalForScore(int s) const {
        if (s >= 100) return "Platinum";
        if (s >= 75)  return "Gold";
        if (s >= 50)  return "Silver";
        if (s >= 25)  return "Bronze";
        return nullptr;
    }

    void drawBackground() {
        const auto& r = assets->atlas.get("bg").src;
        float w=r.width*BG_SCALE_I, h=r.height*BG_SCALE_I, y=std::floor(FLOOR_Y-h);
        ofSetColor(255);
        for (float x=0; x<ofGetWidth(); x+=w)
            assets->atlas.img.getTexture().drawSubsection(x,y,w,h,r.x,r.y,r.width,r.height);
    }
    void drawFrozenPipes() { ofSetColor(255); for (const auto& p: frozenPipes) p.draw(FLOOR_Y); }
    void drawGround() {
        const auto& r = assets->atlas.get("ground").src;
        float w=r.width*GROUND_SCALE_I, h=r.height*GROUND_SCALE_I, y=std::floor(FLOOR_Y);
        float sx=std::floor(std::fmod(0.0f, w)); if (sx>0) sx-=w;
        ofSetColor(255);
        for (float x=sx; x<ofGetWidth(); x+=w)
            assets->atlas.img.getTexture().drawSubsection(x,y,w,h,r.x,r.y,r.width,r.height);
    }
    void drawDeadBird() {
        const auto& br = assets->atlas.get(deadBirdFrame).src;
        float bw=br.width*deadBirdScaleI, bh=br.height*deadBirdScaleI;
        ofPushMatrix();
        ofTranslate(std::floor(deadBirdX), std::floor(deadBirdY));
        ofRotateDeg(deadBirdAngle);
        assets->atlas.img.getTexture().drawSubsection(-bw*0.5f, -bh*0.5f, bw, bh, br.x, br.y, br.width, br.height);
        ofPopMatrix();
    }

    float measureDigitsWidth(const std::string& s, int scaleI, int spacing) const {
        int raw=0;
        for (char c : s) raw += (int)assets->atlas.get("digit"+std::string(1,c)).src.width;
        raw += std::max(0,(int)s.size()-1)*spacing;
        return raw*scaleI;
    }
    void drawDigitsRaw(const std::string& s, float x, float y, int scaleI, int spacing, bool shadow) {
        if (shadow) {
            ofSetColor(0,0,0,110);
            drawDigitsRawInternal(s, x+scaleI, y+scaleI, scaleI, spacing);
        }
        ofSetColor(255);
        drawDigitsRawInternal(s, x, y, scaleI, spacing);
    }
    void drawDigitsRawInternal(const std::string& s, float x, float y, int scaleI, int spacing) {
        float cur=x;
        for (char c : s) {
            const auto& r = assets->atlas.get(std::string("digit")+c).src;
            float w=r.width*scaleI, h=r.height*scaleI;
            assets->atlas.img.getTexture().drawSubsection(std::floor(cur), std::floor(y), w, h, r.x, r.y, r.width, r.height);
            cur += w + spacing*scaleI;
        }
    }
    void drawNumRightAligned(int v, float rightEdge, float y) {
        std::string s = std::to_string(std::max(0,v));
        float w = measureDigitsWidth(s, DIGIT_SCALE_I, DIGIT_SPACING);
        float x = std::floor(rightEdge - w), yy = std::floor(y);
        drawDigitsRaw(s, x, yy, DIGIT_SCALE_I, DIGIT_SPACING, true);
    }
};
