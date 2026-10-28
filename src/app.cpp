#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>


#include "Renderer/renderer.h"
#include "Renderer/shader.h"
#include "Renderer/textures.h"
#include "Renderer/camera.h"
#include "Renderer/ssbo.h"
#include "Renderer/light.h"
#include "glm/trigonometric.hpp"
#include "Renderer/Material.h"
#include "Renderer/Model.h"

static int counter= 0;
static ImVec4 clearColor = ImVec4(1.0f,1.0f,1.0f,1.0f);
static glm::vec3 translation(0,0,0);
static glm::vec3 translation2(0,0,100.f);
static float angle = 0.0f;
static float ambientLevel = 0.0f;
static int drawLight = 0;

static float cameraYaw = -90.0f;
static float cameraPitch = 0.0f;
float lastX = 450, lastY = 300;
const static float sensitivity = 0.1f;
bool firstMouse = true; 

constexpr int MAX_LIGHTS = 80;
static unsigned int ssboIndex = 0;
static glm::vec3 cameraFront = glm::vec3(0.0f,0.0f,-1.0f);
LightList* lightPos = new LightList(MAX_LIGHTS*21);

//!Send MVP TO SHADER
void sendData(Shader& shader, glm::mat4 proj , glm::mat4  model , glm::mat4  view)
{
  shader.setUniformMat4f("u_Proj",proj);
  shader.setUniformMat4f("u_View",view);
  shader.setUniformMat4f("u_Model",model);
}

SSBO<float>* lightBuffer = nullptr; 

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
  if (firstMouse)
  {
  lastX = xpos;
  lastY = ypos;
  firstMouse = false;
  }
  float xoffset = xpos - lastX;
  float yoffset = lastY - ypos;
  lastX = xpos;
  lastY = ypos;
  float sensitivity = 0.1f;
  xoffset *= sensitivity;
  yoffset *= sensitivity;
  cameraYaw += xoffset;
  cameraPitch += yoffset;
  if(cameraPitch > 89.0f)cameraPitch = 89.0f;
  if(cameraPitch < -89.0f)cameraPitch = -89.0f;
  glm::vec3 direction;
  direction.x = cos(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));
  direction.y = sin(glm::radians(cameraPitch));
  direction.z = sin(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));
  cameraFront = glm::normalize(direction);
}



int main(void) {
  GLFWwindow *window;

  if (!glfwInit())
    return -1;

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);



  int width = 900 , height = 600;
  window = glfwCreateWindow(width, height, "AS RENDERER", NULL, NULL);
  if (!window) {
    glfwTerminate();
    return -1;
  }

  /* Make the window's context current */
  glfwMakeContextCurrent(window);
  glfwSwapInterval(1);

  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  glfwSetCursorPosCallback(window, mouse_callback);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "GLAD initialize edilemedi!" << std::endl;
    return -1;
  }

  Shader shader("../res/shaders/basic.shader");
  {

    std::unordered_map<std::string,Texture*> textures;

    std::vector<float> vertices = {
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f

  };

  lightBuffer = new SSBO<float>(lightPos->lightList,1680 ,ssboIndex);
  
  std::vector<unsigned int> indices = {
      0, 1, 2,     3, 4, 5,

      6, 7, 8,     9, 10, 11,

      12, 13, 14,  15, 16, 17,

      18, 19, 20,  21, 22, 23,

      24, 25, 26,  27, 28, 29,

      30, 31, 32,  33, 34, 35
  };

  initpureWhite("../res/textures/pureWhite.png",textures);
  initpureBlack("../res/textures/pureBlack.png",textures);


  glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)width /(float)height, 0.1f, 2000.0f);
  glm::mat4 view;
  glm::mat4 model;
  glm::vec3 direction;
  
  direction.x = cos(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));
  direction.y = sin(glm::radians(cameraPitch));
  direction.z = sin(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));

  
  Camera camera(glm::vec3(0.0f,0.0f,1000.0f),glm::vec3(0.0,0.0,-1.0f),view);

  Texture dirtTexture("dirt","../res/textures/dirtTexture.png",GL_CLAMP_TO_EDGE);
  Texture specularTest("specular","../res/textures/specularTest.png",GL_CLAMP_TO_EDGE);
  Texture* brickTexture = compileTexture("brickTexture","../res/textures/brickTexture.jpeg",textures); 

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
   

  
  
  Material* goldMaterial = new Material {
          "brick",
  };
  goldMaterial->map_Kd = textures["brickTexture"]->handler;
  goldMaterial->Ns = 255.0f;
  std::vector<Mesh*> meshes;
  meshes.push_back(new Mesh(vertices,indices,shader , renderer));
  meshes.back()->useMaterial = "brick";
  std::unordered_map<std::string,Material*> materialList;
  materialList[goldMaterial->name] = goldMaterial;

  Loader terminalLoader("../res/meshs/terminal.obj",shader,renderer,textures);
  Model terminal(terminalLoader.vertexList,terminalLoader.materialList);

  Loader fridgeLoader("../res/meshs/fridge.obj",shader,renderer,textures);
  Model fridge(fridgeLoader.vertexList,fridgeLoader.materialList);

  Loader sigaraLoader("../res/meshs/Marlboro.obj",shader,renderer,textures);
  Model sigara(sigaraLoader.vertexList,sigaraLoader.materialList);

  std::cout << textures.size()<< " Tane texture var" << "\n";

  while (!glfwWindowShouldClose(window)) {
    
    /* Render here */
    renderer.clear();
    
    view = glm::lookAt(camera.m_CameraPos,camera.m_CameraPos+cameraFront,camera.m_CameraUp);

    shader.setUniform3f("u_ViewPos", camera.m_CameraPos.x, camera.m_CameraPos.y, camera.m_CameraPos.z);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    
    {
    glm::vec3 diffuseLevel = glm::vec3(1.0,1.0,1.0);
    glm::vec3 specularLevel = glm::vec3(0.5,0.5,0.5);


      float Constant  = 1.0f;
      float Linear    = 0.000001f;
      float Quadratic = 0.000001;
      
      Light light;
      light.createLight(*lightPos, glm::vec3(0.0f,150.0f,0.0f), diffuseLevel, specularLevel, ambientLevel , Constant, Linear, Quadratic, LightType::Spot , glm::vec3(0.0f,-1.0f,0.0f),glm::cos(glm::radians(30.0f)), glm::cos(glm::radians(50.5f)));
    } 
    
    {
    glm::vec3 diffuseLevel = glm::vec3(1.0,1.0,1.0);
    glm::vec3 specularLevel = glm::vec3(0.5,0.5,0.5);


      float Constant  = 1.0f;
      float Linear    = 0.000001f;
      float Quadratic = 0.000001;
      
      Light light;
      light.createLight(*lightPos, camera.m_CameraPos, diffuseLevel, specularLevel, ambientLevel , Constant, Linear, Quadratic, LightType::Spot ,cameraFront,glm::cos(glm::radians(5.5f)), glm::cos(glm::radians(12.5f)));
    }

    {
    glm::vec3 diffuseLevel = glm::vec3(1.0,1.0,1.0);
    glm::vec3 specularLevel = glm::vec3(0.5,0.5,0.5);


      float Constant  = 1.0f;
      float Linear    = 0.000001f;
      float Quadratic = 0.000001;
      
      Light light;
      light.createLight(*lightPos,  translation2 , diffuseLevel, specularLevel, ambientLevel , Constant, Linear, Quadratic, LightType::Point);
    }
    //Light Rendering
    lightBuffer->Update(lightPos->lightList);
    if(lightPos->lightList.size() > 0)
    {
      shader.setUniform1i("u_LightCount",lightPos->lightList.size()/21);
    }
    shader.setUniform3f("u_LightColor",clearColor.x,clearColor.y,clearColor.z);

      
    {
      model = glm::translate(glm::mat4(1.0f),glm::vec3(translation.x+50,translation.y+50,translation.z+50));
      sendData(shader,proj,model,view);
      terminal.draw(); 
    }
    
    {
      model = glm::translate(glm::mat4(1.0f),glm::vec3(translation.x+100,translation.y+100,translation.z+100));
      sendData(shader,proj,model,view);
      fridge.draw(); 
    }
   
    {
      model = glm::translate(glm::mat4(1.0f),glm::vec3(translation.x+150,translation.y+150,translation.z+150));
      sendData(shader,proj,model,view);
      sigara.draw(); 
    }

    ImGui::Begin("Debug Menu");
    ImGui::Text("Brick");ImGui::SameLine();ImGui::SliderFloat3("##Brick",&translation.x,-((float)width / 2),(float)width);
    ImGui::Text("Light");ImGui::SameLine();ImGui::SliderFloat3("##Light",&translation2.x,-((float)width / 2),(float)width);
    ImGui::Text("Light Level");ImGui::SameLine();ImGui::SliderFloat("##Light Level",&ambientLevel,0.0f,1.0f);
    ImGui::Text("Color");ImGui::SameLine();ImGui::ColorEdit3("##Color",(float*)&clearColor);
    ImGui::Text("Draw Light");ImGui::SameLine();ImGui::SliderInt("##Draw Light",&drawLight,0,1);

    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    //! kontroller Mouse ekle
    {if(glfwGetKey(window,GLFW_KEY_W))
    {
      camera.m_CameraPos += cameraFront;
    }
    if(glfwGetKey(window,GLFW_KEY_S))
    {
      camera.m_CameraPos -= cameraFront;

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
      camera.m_CameraPos -= glm::normalize(glm::cross(cameraFront , camera.m_CameraUp));
    }
    if(glfwGetKey(window,GLFW_KEY_D))
    {
      camera.m_CameraPos += glm::normalize(glm::cross(cameraFront , camera.m_CameraUp));
    }}

    lightPos->lightList.clear();

    glfwSwapBuffers(window);

    glfwPollEvents();



    // if(cameraPitch > 89.0f)
    //   cameraPitch = 89.0f;
    // if(cameraPitch < -89.0f)
    //   cameraPitch = -89.0f;



  }//Main Loopun Sonu

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext(nullptr);
}
    
  return 0;
  glfwTerminate();
  std::cout << "test";
}
