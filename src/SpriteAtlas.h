#pragma once
#include "ofMain.h"
#include <unordered_map>

// Simple atlas: map string names -> source rectangles within one ofImage.
struct Sprite {
    ofRectangle src;  // pixels inside the atlas image
};

class SpriteAtlas {
public:
    ofImage img;
    std::unordered_map<std::string, Sprite> map;

    // Load atlas image and use nearest-neighbor for crisp pixels.
    bool load(const std::string& path) {
        bool ok = img.load(path);
        if (ok) {
            img.getTexture().setTextureMinMagFilter(GL_NEAREST, GL_NEAREST);
            img.getTexture().setTextureWrap(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);
        }
        return ok;
    }

    void add(const std::string& name, int x, int y, int w, int h) {
        map[name] = {{(float)x,(float)y,(float)w,(float)h}};
    }

    const Sprite& get(const std::string& name) const { return map.at(name); }

    // Draw a named subimage scaled to (x,y,w,h).
    void draw(const std::string& name, float x, float y, float w, float h) const {
        const auto& r = map.at(name).src;
        img.getTexture().drawSubsection(x, y, w, h, r.x, r.y, r.width, r.height);
    }
};
