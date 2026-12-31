#include <iostream>
#include "lexer/lexer.hpp"
#include "parser/parser.hpp"
#include "ast_renderer.hpp"
#include "ast/ast_visualiser.hpp"
#include "semantic_analyser/semantic_analyser.hpp"
#include "interpreter/interpreter.hpp"
#include "application.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

int main(){
    if(!glfwInit()){
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "AST Visualiser", nullptr, nullptr);
    if(window == nullptr){
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    glfwSwapInterval(1);
    static char source_code[4096] = "int x = 10;\nint y = x + 5;";
    std::vector<std::unique_ptr<statement>> parsed;
    VisualNode tree;
    AST_renderer renderer;
    constexpr float node_width = 140.0f;
    constexpr float node_height = 50.0f;
    std::string status = "Waiting for input";
    Application app;
    while(!glfwWindowShouldClose(window)){
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::SetNextWindowSize(ImVec2(1000, 500), ImGuiCond_FirstUseEver);
        ImGui::Begin("AST Visualiser");
        ImGui::Text("Welcome to the AST Visualiser");
        if(ImGui::Button("Generate AST")){
            app.get_source_code(source_code);
            app.process_source_code();
        }
        ImGui::SameLine();
        ImGui::Text("Status: %s", app.get_status().c_str());
        if(ImGui::BeginTable("MainLayout", 2, ImGuiTableFlags_Resizable|ImGuiTableFlags_BordersInnerV, ImVec2(0, 0))){
            ImGui::TableNextColumn();
            ImGui::BeginChild("SourceCodeEditor", ImVec2(0, 0));
            ImGui::InputTextMultiline("##SourceCode", source_code, sizeof(source_code), ImVec2(-1, -1));
            ImGui::EndChild();
            ImGui::TableNextColumn();
            ImGui::BeginChild("ASTCanvas", ImVec2(0, 0));
            ImVec2 origin = ImGui::GetCursorScreenPos();
            origin.x += 100 + renderer.calculate_subtree_width(app.get_tree())/2;
            origin.y += 50;
            if(!app.get_tree().label.empty()){
                ImDrawList* draw_list = ImGui::GetWindowDrawList();
                renderer.draw_tree(app.get_tree(), draw_list, origin, node_width, node_height);
            }
            ImGui::EndChild();
            
            ImGui::EndTable();

            if(ImGui::BeginTable("Variables", 3, ImGuiTableFlags_Borders)){
                ImGui::PushFont(nullptr, 24.0f);
                ImGui::TableSetupColumn("Variable", ImGuiTableColumnFlags_WidthStretch);
                ImGui::TableSetupColumn("Type", ImGuiTableColumnFlags_WidthStretch);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);
                ImGui::TableHeadersRow();
                auto& data = app.get_environment();
                for(const auto& [id, Variable] : data){
                    ImGui::TableNextRow(0, 50);
                    ImGui::TableNextColumn();
                    ImGui::Text("%s", id.c_str());
                    ImGui::TableNextColumn();
                    ImGui::Text("%s", type_to_string(Variable.type).c_str());
                    ImGui::TableNextColumn();
                    ImGui::Text("%s", app.value_to_string(Variable.value.value_or("Uninitialized")).c_str());
                }
                ImGui::PopFont();
                ImGui::EndTable();
            }
        }
        ImGui::End();
        ImGui::Render();

        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);

        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 0.1f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}