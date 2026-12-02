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

/*class Hud {
   public:
    void addButton(
        std::string id,
        std::string label,
        ImVec2 position,
        ImVec2 size,
        std::function<void()> onClick) {
        buttons.push_back({std::move(id), std::move(label), position, size, std::move(onClick)});
    }

    void addText(std::string text, ImVec2 position, ImVec4 color) {
        texts.push_back({std::move(text), position, color});
    }

    // Call once each frame, after ImGui::NewFrame() and before ImGui::Render().
    void draw() {
        ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->Pos);
        ImGui::SetNextWindowSize(viewport->Size);

        ImGui::Begin(
            "##hud",
            nullptr,
            ImGuiWindowFlags_NoDecoration |
                ImGuiWindowFlags_NoBackground |
                ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_NoResize);

        for (auto& button : buttons) {
            ImGui::SetCursorPos(button.position);
            ImGui::PushID(button.id.c_str());

            if (ImGui::Button(button.label.c_str(), button.size)) {
                button.onClick();
            }

            ImGui::PopID();
        }

        for (const auto& text : texts) {
            ImGui::SetCursorPos(text.position);
            ImGui::TextColored(
                text.color,
                "%s",
                text.value.c_str());
        }

        ImGui::End();
    }

   private:
    struct Button {
        std::string id;
        std::string label;
        ImVec2 position;
        ImVec2 size;
        std::function<void()> onClick;
    };

    struct Text {
        std::string value;
        ImVec2 position;
        ImVec4 color;
    };

    std::vector<Button> buttons;
    std::vector<Text> texts;
};*/