#include "imgui.h"
#include <string>
#include <iostream>

bool show_login_page(bool* logged_in) {
    static char username[128] = "";
    static char password[128] = "";
    static std::string error_message = "";

    ImGui::SetNextWindowSize(ImVec2(400, 200));
    ImGui::Begin("Login", NULL, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

    ImGui::InputText("Username", username, IM_ARRAYSIZE(username));
    ImGui::InputText("Password", password, IM_ARRAYSIZE(password), ImGuiInputTextFlags_Password);

    if (ImGui::Button("Login")) {
        if (strcmp(username, "admin") == 0 && strcmp(password, "admin") == 0) {
            *logged_in = true;
            error_message = "";
        } else {
            error_message = "Invalid credentials";
        }
    }

    if (!error_message.empty()) {
        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%s", error_message.c_str());
    }

    ImGui::End();
    return *logged_in;
}
