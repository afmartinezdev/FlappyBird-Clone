#include "ofMain.h"
#include "ofApp.h"

// Entry point: creates a portrait window and runs ofApp.
int main() {
    ofGLFWWindowSettings settings;
    settings.setSize(720, 1280);     // portrait (phone-like)
    settings.windowMode = OF_WINDOW;
    settings.resizable  = false;     // lock aspect; simpler layout
    settings.decorated  = true;

    auto window = ofCreateWindow(settings);
    ofRunApp(window, std::make_shared<ofApp>());
    ofRunMainLoop();
}
