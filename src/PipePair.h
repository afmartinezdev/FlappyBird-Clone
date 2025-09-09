#pragma once
#include "ofMain.h"
#include "Assets.h"

// One pipe pair: top + bottom with a vertical gap. Owns draw and hitbox math.
class PipePair {
public:
    // --- Config/state ---
    float x;                 // left edge (moves left)
    float gapY;              // vertical center of the gap
    float gapSize = 320.0f;  // opening size in pixels
    float speed   = 3.0f;    // pixels/frame to the left

    const Assets* assets = nullptr;   // atlas access (not owned)
    int SCALE_I = 3;                  // render scale (integer = crisp pixels)

    // Precomputed draw sizes
    float topW=0, topH=0, botW=0, botH=0, bodyW=0;

    // Hitbox insets (tighten collision a bit)
    float insetX=0, insetY=0;

    bool hasScored = false;           // becomes true after bird passes centerX
    ofRectangle topRect, bottomRect;  // collision rects used by PlayState

    PipePair(float startX, float gapCenterY, const Assets* a, int scaleI = 3)
    : x(startX), gapY(gapCenterY), assets(a), SCALE_I(scaleI)
    {
        const auto& t = assets->atlas.get("pipeTop").src;
        const auto& b = assets->atlas.get("pipeBottom").src;
        topW = t.width  * SCALE_I; topH = t.height * SCALE_I;
        botW = b.width  * SCALE_I; botH = b.height * SCALE_I;
        bodyW = std::min(topW, botW); // use narrower width for conservative hitboxes
        insetX = 2.0f * SCALE_I;
        insetY = 2.0f * SCALE_I;
    }

    void update() { x -= speed; }

    // Recompute rectangles for collision based on current x, gap, and floor.
    void recomputeHitboxes(float floorY) {
        float gapTop = gapY - gapSize * 0.5f;
        float gapBot = gapY + gapSize * 0.5f;

        float topHboxH = std::max(0.0f, gapTop - insetY);
        float botHboxH = std::max(0.0f, floorY - (gapBot + insetY));

        topRect.set(x + insetX, insetY,
                    std::max(1.0f, bodyW - 2*insetX), topHboxH);
        bottomRect.set(x + insetX, gapBot + insetY,
                       std::max(1.0f, bodyW - 2*insetX), botHboxH);
    }

    float centerX()    const { return x + bodyW * 0.5f; }
    bool  isOffScreen()const { return x + bodyW < 0; }

    // Draw both full sprites positioned so the gap matches gapY/gapSize.
    void draw(float /*floorY*/) const {
        const auto& t = assets->atlas.get("pipeTop").src;
        const auto& b = assets->atlas.get("pipeBottom").src;

        float gapTop = gapY - gapSize * 0.5f;
        float gapBot = gapY + gapSize * 0.5f;

        // Top pipe: bottom anchored to gapTop
        ofPushMatrix();
        ofTranslate(std::floor(x), std::floor(gapTop - topH));
        ofScale(SCALE_I, SCALE_I);
        assets->atlas.img.getTexture().drawSubsection(0, 0, t.width, t.height, t.x, t.y, t.width, t.height);
        ofPopMatrix();

        // Bottom pipe: top anchored to gapBot
        ofPushMatrix();
        ofTranslate(std::floor(x), std::floor(gapBot));
        ofScale(SCALE_I, SCALE_I);
        assets->atlas.img.getTexture().drawSubsection(0, 0, b.width, b.height, b.x, b.y, b.width, b.height);
        ofPopMatrix();
    }
};
