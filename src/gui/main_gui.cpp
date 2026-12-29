#include <iostream>
#include "lexer/lexer.hpp"
#include "parser/parser.hpp"
#include "ast_renderer.hpp"
#include "ast/ast_visualiser.hpp"
#include "semantic_analyser/semantic_analyser.hpp"
#include "interpreter/interpreter.hpp"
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
    while(!glfwWindowShouldClose(window)){
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::SetNextWindowSize(ImVec2(1000, 500), ImGuiCond_FirstUseEver);
        ImGui::Begin("AST Visualiser");
        ImGui::Text("Welcome to the AST Visualiser");
        if(ImGui::Button("Generate AST")){
            try{
                lexer l;
                l.src = source_code;
                auto tokens = l.tokenize();
                Parser p(tokens);
                parsed = p.parse_program();
                semantic_analyser semantics;
                semantics.analyse_program(parsed);
                tree = renderer.build_tree(parsed);
                interpreter interpret;
                interpret.evaluate_program(parsed);
                status = "AST Generated";
            }catch(const std::exception& e){
                status = e.what();
            }
        }
        ImGui::SameLine();
        ImGui::Text("Status: %s", status.c_str());
        if(ImGui::BeginTable("MainLayout", 2, ImGuiTableFlags_Resizable|ImGuiTableFlags_BordersInnerV, ImVec2(0, 400))){
            ImGui::TableNextColumn();
            ImGui::BeginChild("SourceCodeEditor", ImVec2(0, 0));
            ImGui::InputTextMultiline("##SourceCode", source_code, sizeof(source_code), ImVec2(-1, -1));
            ImGui::EndChild();
            ImGui::TableNextColumn();
            ImGui::BeginChild("ASTCanvas", ImVec2(0, 0));
            ImVec2 origin = ImGui::GetCursorScreenPos();
            origin.x += 100 + renderer.calculate_subtree_width(tree)/2;
            origin.y += 50;
            if(!tree.label.empty()){
                ImDrawList* draw_list = ImGui::GetWindowDrawList();
                renderer.draw_tree(tree, draw_list, origin, node_width, node_height);
            }
            ImGui::EndChild();
            
            ImGui::EndTable();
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