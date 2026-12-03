#pragma once

/*%%% HEADERS %%%*/
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "imgui.h"
/*%%%%%%*/

struct {
    ImFont* scoreDisplay;
    ImFont* scoreChangeDisplay;
} fonts;

struct Text {
    std::string text;
    ImVec2 position;
    ImVec4 color;
};

struct Button {
    std::string id;
    std::string label;
    ImVec2 position;
    ImVec2 size;
    ImVec4 color;
    std::function<void()> onClick;
};

class Score {
   private:
    Text scoreDisp;  // The player's current score.
    Text scoreChangeDisp;
    double displayUntil;

   public:
    Score();
    void update(int newScore, int newScoreChange, double currentTime);

    void draw(double currentTime);
};

// In order to pass any amount and any kind of argument to a function, we have
// to use this struct, which can then be downcasted into every HUD element.
// This is really ugly, but I really don't know of a better way.
struct DrawArgs {};

// A HUD belongs to a Scene and acts as the Scene's interface displayer
// Each scene has its own unique HUD dictating how it is drawn.
class HUD {
   public:
    virtual void draw(double currentTime, DrawArgs& args) = 0;
};