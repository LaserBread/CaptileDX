#include "ui.hpp"

#include <locale>
#include <sstream>
#include <string>
#include <vector>

#include "color.h"

ImFont* scoreDisplay = nullptr;
ImFont* scoreChangeDisplay = nullptr;

std::string with_separators(long long value) {
    std::ostringstream out;
    out.imbue(std::locale(""));  // Name available on your system
    out << std::fixed << value;
    return out.str();
}

Score::Score() {
    scoreDisp.color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    scoreDisp.text = "0";
    scoreChangeDisp.text = "";
}

void Score::update(int newScore, int newScoreChange, double currentTime) {
    displayUntil = currentTime + 3.0f;

    scoreDisp.text = with_separators(newScore);
    if (newScoreChange >= 0) {
        scoreChangeDisp.text = "+" + with_separators(newScoreChange);
        scoreChangeDisp.color = ImVec4(HEX2GLA(0x00FF00));  // TOML: colors/plusScore
    } else {
        scoreChangeDisp.text = "-" + with_separators(newScoreChange);
        scoreChangeDisp.color = ImVec4(HEX2GLA(0xFF0000));  // TOML: colors/minusScore
    }
}

void Score::draw(double timer) {
    /*%%SET UP STYLES%%*/
    ImGui::PushStyleColor(ImGuiCol_Text, scoreChangeDisp.color);
    ImGui::PushFont(fonts.scoreChangeDisplay);
    float bottomWidth = ImGui::CalcTextSize(scoreChangeDisp.text.c_str()).x;
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32_WHITE);
    ImGui::PushFont(fonts.scoreDisplay);
    float topWidth = ImGui::CalcTextSize(scoreDisp.text.c_str()).x;
    /*%%%%*/

    float availableWidth = ImGui::GetContentRegionAvail().x;

    float x = ImGui::GetCursorPosX();
    ImGui::SetCursorPosX(x + (availableWidth - topWidth) * 0.5f);
    ImGui::TextUnformatted(scoreDisp.text.c_str());

    ImGui::PopFont();
    ImGui::PopStyleColor();

    if (timer <= displayUntil) {
        ImGui::SetCursorPosX(x + (availableWidth - bottomWidth) * 0.5f);
        ImGui::TextUnformatted(scoreChangeDisp.text.c_str());
    }

    ImGui::PopFont();
    ImGui::PopStyleColor();
}