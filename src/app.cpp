#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>
#include <iostream>


#include "renderer.h"
#include "vertexBuffer.h"
#include "indexBuffer.h"
#include "vertexArray.h"
#include "vertexBufferLayout.h"
#include "shader.h"
#include "textures.h"

int main(void) {
  GLFWwindow *window;

  /* Initialize the library */
  if (!glfwInit())
    return -1;

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  /* Create a windowed mode window and its OpenGL context */
  int width = 900 , height = 600;
  window = glfwCreateWindow(width, height, "test", NULL, NULL);
  if (!window) {
    glfwTerminate();
    return -1;
  }

  /* Make the window's context current */
  glfwMakeContextCurrent(window);
  glfwSwapInterval(1);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "GLAD initialize edilemedi!" << std::endl;
    return -1;
  }

  Shader shader("../res/shaders/basic.shader");
  {


  float positions[] = {
    -50.0f, -50.0f , 0.0f, 1.0f, 1.0f , 0.0f , 0.0f, 
    50.0f,  -50.0f , 0.0f, 1.0f, 1.0f , 1.0f , 1.0f,
    50.0f,  50.0f  , 0.0f, 1.0f, 1.0f , 0.0f , 1.0f,
    -50.0f, 50.0f  , 0.0f, 1.0f, 1.0f , 1.0f , 0.0f
  };

  unsigned int indices[] = {0, 1, 2, 0, 2, 3};
  
  VertexArray va;
  VertexBuffer vb(positions,4 * sizeof(float) * 7);
  
  VertexBufferLayout layout;
  layout.push<float>(2);
  layout.push<float>(3);
  layout.push<float>(2);
  va.addBuffer(vb,layout);
  
  IndexBuffer ib(indices,6);

  glm::mat4 trans = glm::mat4(1.0f);
  glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)width /(float)height, 0.1f, 2000.0f);
  glm::mat4 camera = glm::translate(trans,glm::vec3(0,0,-1000.0f));
  glm::mat4 model;
  
  Texture texture("../res/textures/dirtTexture.png",GL_CLAMP_TO_EDGE);
  texture.bind();
  shader.setUniform1i("u_DirtTexture",0);

  va.unBind();
  shader.unBind();
  vb.unBind();
  ib.unBind();
  
  GlCall(glEnable(GL_BLEND));
  GlCall(glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA));

  std::cout << "sürüm" << " " << glGetString(GL_VERSION);
  Renderer renderer;

  ImGui::CreateContext();
  ImGuiIO& io = ImGui::GetIO() ; (void)io;
  ImGui::StyleColorsDark();
  ImGui_ImplGlfw_InitForOpenGL(window,true);
  ImGui_ImplOpenGL3_Init("#version 460");

  static float test= 0.0;
  static int counter= 0;
  static ImVec4 clearColor;
  static glm::vec3 translation(50,50,0);

  
  float angle = 0.0f;
  while (!glfwWindowShouldClose(window)) {
    /* Render here */
    renderer.clear();
    
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    {
      model = glm::translate(glm::mat4(1.0f),glm::vec3(450.0f,300.0f,0.0f));
      model = glm::rotate(model,glm::radians(45.0f),glm::vec3(1.0f,0.0f,0.0f));
      glm::mat4 mvp = proj  * camera* model;
      shader.setUniformMat4f("u_MVP",mvp);
      renderer.draw(va,ib,shader);
    }
    
    {
      
      model = glm::translate(glm::mat4(1.0f),translation);
      model = glm::rotate(model,glm::radians(angle),glm::vec3(0.0f,0.0f,1.0f));
      glm::mat4 mvp = proj  * camera* model;
      shader.setUniformMat4f("u_MVP",mvp);
      renderer.draw(va,ib,shader);
    }


    

    ImGui::Begin("Test Window");
    ImGui::Text("selam");
    ImGui::SliderFloat3("Deneme: ",&translation.x,0.0f,(float)width);
    ImGui::ColorEdit3("Renk: ",(float*)&clearColor);

    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    angle++;
    

    glfwSwapBuffers(window);

    glfwPollEvents();


  }

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
}
    
  return 0;
  glfwTerminate();
  std::cout << "test";
}
