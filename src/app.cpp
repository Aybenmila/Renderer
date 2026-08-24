#include <glad/glad.h>
#include <GLFW/glfw3.h>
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
  window = glfwCreateWindow(900, 600, "test", NULL, NULL);
  if (!window) {
    glfwTerminate();
    return -1;
  }

  /* Make the window's context current */
  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "GLAD initialize edilemedi!" << std::endl;
    return -1;
  }

  Shader shader("../res/shaders/basic.shader");
  shader.bind();
  {


  float positions[] = {
    -0.5f, -0.5f , 0.0f , 0.0f, 
    0.5f,  -0.5f , 1.0f , 1.0f,
    0.5f,  0.5f  , 0.0f , 1.0f,
    -0.5f, 0.5f  , 1.0f , 0.0f
  };

  unsigned int indices[] = {0, 1, 2, 0, 2, 3};

  VertexArray va;
  VertexBuffer vb(positions,4 * sizeof(float) * 4);
  
  VertexBufferLayout layout;
  layout.push<float>(2);
  layout.push<float>(2);
  va.addBuffer(vb,layout);
  
  IndexBuffer ib(indices,6);
  

  Texture texture("../res/textures/dirtTexture.png",GL_MIRRORED_REPEAT);
  texture.bind();
  shader.setUniform1i("u_DirtTexture",0);

  va.unBind();
  shader.unBind();
  vb.unBind();
  ib.unBind();
  
  std::cout << "sürüm" << " " << glGetString(GL_VERSION);
  Renderer renderer;
  /* Loop until the user closes the window */
  while (!glfwWindowShouldClose(window)) {
    /* Render here */
    renderer.clear();
    shader.bind();
    shader.setUniform4f("u_Color",0.0,1.0,1.0,1.0);
    renderer.draw(va,ib,shader);

    /* Swap front and back buffers */
    glfwSwapBuffers(window);

    /* Poll for and process events */
    glfwPollEvents();
  }

}
    
  return 0;
  glfwTerminate();
  std::cout << "test";
}
