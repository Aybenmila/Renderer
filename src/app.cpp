#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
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
static ImVec4 clearColor = ImVec4(1.0f,1.0f,1.0f,1.0f);
static glm::vec3 translation(0,0,0);
static glm::vec3 translation2(450.0f,300.0f,0.0f);
static float angle = 0.0f;
static float ambientLevel = 0.0f;
constexpr int MAX_LIGHTS = 80;
static int lastIndex = 0; 


//!Send MVP TO SHADER
void sendData(Shader& shader, glm::mat4 proj , glm::mat4  model , glm::mat4  view)
{
  shader.setUniformMat4f("u_Proj",proj);
  shader.setUniformMat4f("u_View",view);
  shader.setUniformMat4f("u_Model",model);
}

void appendData(float arr[],int& index, const glm::vec3& pos, const glm::vec3& amb , const glm::vec3& diff , const glm::vec3& spec)
{
  if(index + 12 <= MAX_LIGHTS *12)
  {
    arr[index++] = pos.x;
    arr[index++] = pos.y;
    arr[index++] = pos.z;

    arr[index++] = amb.x;
    arr[index++] = amb.y;
    arr[index++] = amb.z;

    arr[index++] = diff.x;
    arr[index++] = diff.y;
    arr[index++] = diff.z;

    arr[index++] = spec.x;
    arr[index++] = spec.y;
    arr[index++] = spec.z;
  }
}

int main(void) {
  GLFWwindow *window;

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
    -50.0f, -50.0f, -50.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
    50.0f, -50.0f, -50.0f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
    50.0f, 50.0f, -50.0f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
    50.0f, 50.0f, -50.0f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
    -50.0f, 50.0f, -50.0f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
    -50.0f, -50.0f, -50.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
    -50.0f, -50.0f, 50.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    50.0f, -50.0f, 50.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
    50.0f, 50.0f, 50.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    50.0f, 50.0f, 50.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    -50.0f, 50.0f, 50.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
    -50.0f, -50.0f, 50.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    -50.0f, 50.0f, 50.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    -50.0f, 50.0f, -50.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    -50.0f, -50.0f, -50.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    -50.0f, -50.0f, -50.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    -50.0f, -50.0f, 50.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -50.0f, 50.0f, 50.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    50.0f, 50.0f, 50.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    50.0f, 50.0f, -50.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    50.0f, -50.0f, -50.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    50.0f, -50.0f, -50.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    50.0f, -50.0f, 50.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    50.0f, 50.0f, 50.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    -50.0f, -50.0f, -50.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
    50.0f, -50.0f, -50.0f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
    50.0f, -50.0f, 50.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
    50.0f, -50.0f, 50.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
    -50.0f, -50.0f, 50.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
    -50.0f, -50.0f, -50.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
    -50.0f, 50.0f, -50.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
    50.0f, 50.0f, -50.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
    50.0f, 50.0f, 50.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    50.0f, 50.0f, 50.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    -50.0f, 50.0f, 50.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    -50.0f, 50.0f, -50.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f

  };

  unsigned int indices[] = {
      0, 1, 2,     3, 4, 5,

      6, 7, 8,     9, 10, 11,

      12, 13, 14,  15, 16, 17,

      18, 19, 20,  21, 22, 23,

      24, 25, 26,  27, 28, 29,

      30, 31, 32,  33, 34, 35
  };

  float lightPos[MAX_LIGHTS*12];

  VertexArray va;
  VertexBuffer vb(vertices,sizeof(vertices));
  
  VertexBufferLayout layout;
  layout.push<float>(3);
  layout.push<float>(3);
  layout.push<float>(2);
  va.addBuffer(vb,layout);
  
  IndexBuffer ib(indices,36);

  glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)width /(float)height, 0.1f, 2000.0f);
  glm::mat4 view;
  glm::mat4 model;
  
  Camera camera(glm::vec3(0.0f,0.0f,1000.0f),glm::vec3(0.0,0.0,-1.0f),view);

  Texture dirtTexture("../res/textures/dirtTexture.png",GL_CLAMP_TO_EDGE);
  Texture brickTexture("../res/textures/brickTexture.jpeg",GL_CLAMP_TO_EDGE);
  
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
    
    view = glm::lookAt(camera.m_CameraPos,camera.m_CameraPos+camera.m_CameraFront,camera.m_CameraUp);

    shader.setUniform3f("u_ViewPos", camera.m_CameraPos.x, camera.m_CameraPos.y, camera.m_CameraPos.z);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    dirtTexture.bind(0);
    brickTexture.bind(1);
    shader.setUniform4f("u_LightPos",translation2.x,translation2.y,translation2.z,1.0);
    
    {
    glm::vec3 position = translation2;
    shader.setUniform4f("u_Color",1.0f,1.0f,1.0f,1.0f);
    shader.setMaterial(glm::vec3(1.0f,1.0f,1.0f),glm::vec3(1.0f,1.0f,1.0f),glm::vec3(1.0f,1.0f,1.0f),255.f);
    model = glm::translate(glm::mat4(1.0f),position);
    model = glm::rotate(model,glm::radians(angle),glm::vec3(0.0f,0.0f,1.0f));
    sendData(shader,proj,model,view);
    renderer.draw(va,ib,shader);
    shader.setMaterial(glm::vec3(0.0f,0.0f,0.0f),glm::vec3(1.0f,1.0f,1.0f),glm::vec3(1.0f,1.0f,1.0f),255.f);
    appendData(lightPos,lastIndex,position,glm::vec3(1.0,1.0,1.0),glm::vec3(0.1,0.1,0.1),glm::vec3(1.0,1.0,1.0));
    }
    {
      shader.setMaterial(glm::vec3(ambientLevel,ambientLevel,ambientLevel),glm::vec3(1.0,1.0,1.0),glm::vec3(1.0,1.0,1.0),255);
      shader.setUniform1i("u_TextureSlot",1);
      shader.setUniform1f("u_UseTexture",1.0f);
      model = glm::translate(glm::mat4(1.0f),translation);
      sendData(shader,proj,model,view);
      renderer.draw(va,ib,shader);
    }
    {
      shader.setMaterial(glm::vec3(ambientLevel,ambientLevel,ambientLevel),glm::vec3(0.0,1.0,0.0),glm::vec3(1.0,0.0,1.0),31);
      shader.setUniform1i("u_TextureSlot",1);
      shader.setUniform1f("u_UseTexture",1.0f);
      model = glm::translate(glm::mat4(1.0f),translation);
      sendData(shader,proj,model,view);
      renderer.draw(va,ib,shader);
    }
    


    ImGui::Begin("Debug Menu");
    ImGui::Text("Brick");ImGui::SameLine();ImGui::SliderFloat3("##Brick",&translation.x,-((int)width / 2),(float)width);
    ImGui::Text("Light");ImGui::SameLine();ImGui::SliderFloat3("##Light",&translation2.x,-((int)width / 2),(float)width);
    ImGui::Text("Light Level");ImGui::SameLine();ImGui::SliderFloat("##Light Level",&ambientLevel,0.0f,1.0f);
    ImGui::Text("Color");ImGui::SameLine();ImGui::ColorEdit3("##Color",(float*)&clearColor);

    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    //! kontroller Mouse ekle
    {if(glfwGetKey(window,GLFW_KEY_W))
    {
      camera.m_CameraPos += camera.m_CameraFront;
    }
    if(glfwGetKey(window,GLFW_KEY_S))
    {
      camera.m_CameraPos -= camera.m_CameraFront;

    }
    if(glfwGetKey(window,GLFW_KEY_E))
    {
      camera.m_CameraPos += glm::vec3(0.0,1.0,0.0);

    }
    if(glfwGetKey(window,GLFW_KEY_Q))
    {
      camera.m_CameraPos -= glm::vec3(0.0,1.0,0.0);

    }
    if(glfwGetKey(window,GLFW_KEY_A))
    {
      camera.m_CameraPos -= glm::normalize(glm::cross(camera.m_CameraFront , camera.m_CameraUp));
    }
    if(glfwGetKey(window,GLFW_KEY_D))
    {
      camera.m_CameraPos += glm::normalize(glm::cross(camera.m_CameraFront , camera.m_CameraUp));
    }}

    glfwSwapBuffers(window);

    glfwPollEvents();

    angle++;
    if(sizeof(lightPos) > 0)
    {
      shader.setUniform1fv("u_LightList",lightPos,sizeof(lightPos)/sizeof(lightPos[0]));
      shader.setUniform1i("u_LightCount",lastIndex/12);
    }
    shader.setUniform4f("u_Color",1.0f,1.0f,1.0f,1.0f);
    shader.setUniform1f("u_UseTexture",0.0f);
    lastIndex = 0;
  }//Main Loopun Sonu

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext(nullptr);
}
    
  return 0;
  glfwTerminate();
  std::cout << "test";
}