#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {
    ofSetWindowTitle("Flappy Bird Clone");
    ofSetVerticalSync(true);
    ofSetFrameRate(120);

    // Load all images/sounds once
    assets.load();

    // Match clear color to sky color sampled from the bg sprite
    {
        const auto& r = assets.atlas.get("bg").src;
        ofColor sky = assets.atlas.img.getColor((int)r.x + r.width/2, (int)r.y + 2);
        ofBackground(sky);
    }

    // Share assets with all states
    playState .setAssets(&assets);
    startState.setAssets(&assets);
    loseState .setAssets(&assets);
    pauseState.setAssets(&assets);

    setupStates();
}

//--------------------------------------------------------------
void ofApp::setupStates() {
    // Wire state transitions
    currentState = &startState;

    startState.stateRef = &currentState;
    startState.playRef  = &playState;

    playState.stateRef  = &currentState;
    playState.loseRef   = &loseState;
    playState.pauseRef  = &pauseState;

    pauseState.stateRef = &currentState;
    pauseState.playRef  = &playState;

    loseState.stateRef  = &currentState;
    loseState.startRef  = &startState;

    // Enter the initial state
    currentState->enter();
}

//--------------------------------------------------------------
void ofApp::update() {
    if (currentState) currentState->update();
}

//--------------------------------------------------------------
void ofApp::draw() {
    if (currentState) currentState->draw();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
    if (currentState) currentState->keyPressed(key);
}

//--------------------- No-op handlers to satisfy vtable ----------------------
void ofApp::keyReleased(int) {}
void ofApp::mouseMoved(int, int) {}
void ofApp::mouseDragged(int, int, int) {}
void ofApp::mousePressed(int, int, int) {}
void ofApp::mouseReleased(int, int, int) {}
void ofApp::mouseEntered(int, int) {}
void ofApp::mouseExited(int, int) {}
void ofApp::windowResized(int, int) {}
void ofApp::dragEvent(ofDragInfo) {}
void ofApp::gotMessage(ofMessage) {}
