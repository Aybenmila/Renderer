#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include "renderer.h"
#include "vertexBuffer.h"
#include "indexBuffer.h"
#include "vertexArray.h"
#include "shader.h"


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


  float positions[] = {-0.5f, -0.5f, 
                        0.5f, -0.5f, 
                        0.5f, 0.5f, 
                        -0.5f, 0.5f};

  unsigned int indices[] = {0, 1, 2, 0, 2, 3};

  VertexArray va;
  VertexBuffer vb(positions,4 * sizeof(float) * 2);
  
  VertexBufferLayout layout;
  layout.push<float>(2);
  va.addBuffer(vb,layout);
  
  IndexBuffer ib(indices,6);
  



  va.unBind();
  shader.setUniform4f("u_Color",1.0,0.5,0.2,0);
  shader.unBind();
  vb.unBind();
  ib.unBind();
  
  std::cout << "sürüm" << " " << glGetString(GL_VERSION);
  
  /* Loop until the user closes the window */
  while (!glfwWindowShouldClose(window)) {
    /* Render here */
    glClear(GL_COLOR_BUFFER_BIT);
    shader.bind();
    shader.setUniform4f("u_Color",1.0,0.5,0.2,0);
    va.bind();
    ib.bind();

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

    /* Swap front and back buffers */
    glfwSwapBuffers(window);

    /* Poll for and process events */
    glfwPollEvents();
  }

}
    
  return 0;
  glfwTerminate();
}
