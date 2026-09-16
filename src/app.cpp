#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

#include "renderer.h"
#include "vertexBuffer.h"
#include "indexBuffer.h"
#include "vertexArray.h"
#include "vertexBufferLayout.h"
#include "shader.h"
#include "textures.h"
#include "camera.h"

static int counter= 0;
static ImVec4 clearColor;
static glm::vec3 translation(0,0,0);
static glm::vec3 translation2(450.0f,300.0f,0.0f);
static float angle = 0.0f;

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


float vertices[] = {
    // =========================================================================================
    //  Position (X, Y, Z)    |  Color (R, G, B, A)   | Texture (TX, TY)
    // =========================================================================================

    // Arka Yüz (Back Face) - ID: 0, 1, 2, 3
    -50.0f, -50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 0.0f, // 0
     50.0f, -50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 0.0f, // 1
     50.0f,  50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 1.0f, // 2
    -50.0f,  50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 1.0f, // 3

    // Ön Yüz (Front Face) - ID: 4, 5, 6, 7
    -50.0f, -50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 0.0f, // 4
     50.0f, -50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 0.0f, // 5
     50.0f,  50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 1.0f, // 6
    -50.0f,  50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 1.0f, // 7

    // Sol Yüz (Left Face) - ID: 8, 9, 10, 11
    -50.0f,  50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 0.0f, // 8
    -50.0f,  50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 1.0f, // 9
    -50.0f, -50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 1.0f, // 10
    -50.0f, -50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 0.0f, // 11

    // Sağ Yüz (Right Face) - ID: 12, 13, 14, 15
     50.0f,  50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 0.0f, // 12
     50.0f,  50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 1.0f, // 13
     50.0f, -50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 1.0f, // 14
     50.0f, -50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 0.0f, // 15

    // Alt Yüz (Bottom Face) - ID: 16, 17, 18, 19
    -50.0f, -50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 1.0f, // 16
     50.0f, -50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 1.0f, // 17
     50.0f, -50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 0.0f, // 18
    -50.0f, -50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 0.0f, // 19

    // Üst Yüz (Top Face) - ID: 20, 21, 22, 23
    -50.0f,  50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 1.0f, // 20
     50.0f,  50.0f, -50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 1.0f, // 21
     50.0f,  50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   1.0f, 0.0f, // 22
    -50.0f,  50.0f,  50.0f,   0.6f,0.2f,0.8f,1.0f,   0.0f, 0.0f  // 23
};

unsigned int indices[] = {
    // Arka Yüz
    0, 1, 2,
    2, 3, 0,

    // Ön Yüz
    4, 5, 6,
    6, 7, 4,

    // Sol Yüz
    8, 9, 10,
    10, 11, 8,

    // Sağ Yüz
    12, 13, 14,
    14, 15, 12,

    // Alt Yüz
    16, 17, 18,
    18, 19, 16,

    // Üst Yüz
    20, 21, 22,
    22, 23, 20
};
  
  VertexArray va;
  VertexBuffer vb(vertices,36 * sizeof(float) * 9);
  
  VertexBufferLayout layout;
  layout.push<float>(3);
  layout.push<float>(4);
  layout.push<float>(2);
  va.addBuffer(vb,layout);
  
  IndexBuffer ib(indices,36);

  glm::mat4 trans = glm::mat4(1.0f);
  glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)width /(float)height, 0.1f, 2000.0f);
  glm::mat4 view;
  Camera camera(glm::vec3(0.0f,0.0f,1000.0f),glm::vec3(0.0,0.0,1.0f),view);
  glm::mat4 model;
  
  Texture texture("../res/textures/dirtTexture.png",GL_CLAMP_TO_EDGE);
  texture.bind();
  shader.setUniform1i("u_Texture",0);
  
  GlCall(glEnable(GL_BLEND));
  glEnable(GL_DEPTH_TEST);
  GlCall(glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA));

  std::cout << "sürüm" << " " << glGetString(GL_VERSION);
  Renderer renderer;

  ImGui::CreateContext();
  ImGuiIO& io = ImGui::GetIO() ; (void)io;
  ImGui::StyleColorsDark();
  ImGui_ImplGlfw_InitForOpenGL(window,true);
  ImGui_ImplOpenGL3_Init("#version 460");

  while (!glfwWindowShouldClose(window)) {
    /* Render here */
    renderer.clear();
    
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    {
      model = glm::translate(glm::mat4(1.0f),translation2);
      model = glm::rotate(model,glm::radians(angle),glm::vec3(0.0f,0.0f,1.0f));
      glm::mat4 mvp = proj * view * model;
      shader.setUniformMat4f("u_MVP",mvp);
      renderer.draw(va,ib,shader);
    }
    
    {
      
      model = glm::translate(glm::mat4(1.0f),translation);
      model = glm::rotate(model,glm::radians(angle),glm::vec3(1.0f,0.0f,1.0f));
      model = glm::rotate(model,glm::radians(-angle),glm::vec3(0.0f,1.0f,0.0f));
      glm::mat4 mvp = proj * view * model;
      shader.setUniformMat4f("u_MVP",mvp);
      renderer.draw(va,ib,shader);
    }

    for(int i=0;i<10;i++){
      model = glm::translate(glm::mat4(1.0f),glm::vec3(10.0f*i,20.0f,(float)i));
      model = glm::rotate(model,glm::radians(angle),glm::vec3(1.0f,0.0f,1.0f));
      model = glm::rotate(model,glm::radians(-angle),glm::vec3(0.0f,1.0f,0.0f));
      glm::mat4 mvp = proj * view * model;
      shader.setUniformMat4f("u_MVP",mvp);
      renderer.draw(va,ib,shader);
    }


    

    ImGui::Begin("Test Window");
    ImGui::Text("selam");
    ImGui::SliderFloat3("Konum: ",&translation.x,-((int)width / 2),(float)width);
    ImGui::SliderFloat3("Konum 2: ",&translation2.x,-((int)width / 2),(float)width);
    ImGui::ColorEdit3("Renk: ",(float*)&clearColor);

    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    angle++;
    

    if(glfwGetKey(window,GLFW_KEY_W))
    {
    camera.setData((camera.getData(Camera::DataType::Position) +  camera.getData(Camera::DataType::Front)) ,Camera::DataType::Position);
    }
    if(glfwGetKey(window,GLFW_KEY_S))
    {
    camera.setData((camera.getData(Camera::DataType::Position) -  camera.getData(Camera::DataType::Front)) ,Camera::DataType::Position);
    }
    if(glfwGetKey(window,GLFW_KEY_E))
    {
    camera.setData((camera.getData(Camera::DataType::Position) +  glm::vec3(0.0,1.0,0.0)) ,Camera::DataType::Position);
    }
    if(glfwGetKey(window,GLFW_KEY_Q))
    {
        camera.setData((camera.getData(Camera::DataType::Position) -  glm::vec3(0.0,1.0,0.0)) ,Camera::DataType::Position);
    }
    if(glfwGetKey(window,GLFW_KEY_A))
    {
    camera.setData((camera.getData(Camera::DataType::Position) -  glm::normalize(glm::cross(camera.getData(Camera::DataType::Front),camera.getData(Camera::DataType::CameraUp)))) ,Camera::DataType::Position);
    }
    if(glfwGetKey(window,GLFW_KEY_D))
    {
        camera.setData((camera.getData(Camera::DataType::Position) + glm::normalize(glm::cross(camera.getData(Camera::DataType::Front),camera.getData(Camera::DataType::CameraUp)))) ,Camera::DataType::Position);
    }

    view = glm::lookAt(camera.getData(Camera::DataType::Position),
    camera.getData(Camera::DataType::Position) + camera.getData(Camera::DataType::Front),
    camera.getData(Camera::DataType::CameraUp));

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