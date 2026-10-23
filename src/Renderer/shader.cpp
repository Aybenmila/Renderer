#include "shader.h"
#include "renderer.h"

#include <iostream>
#include <fstream> 
#include <sstream>



Shader::Shader(const std::string& filePath)
:m_FilePath(filePath),m_RendererId(0)
{
  ShaderProgramSource source = parseShader(filePath);
  m_RendererId = createShader(source.VertexSource,source.FragmentSource);


}

Shader::~Shader()
{
  GlCall(glDeleteProgram(m_RendererId));
};

unsigned int Shader::compileShader(unsigned int type,const std::string &source) {
  unsigned int id = glCreateShader(type);
  const char *src = source.c_str();
  glShaderSource(id, 1, &src, nullptr);
  glCompileShader(id);

  int result;
  glGetShaderiv(id, GL_COMPILE_STATUS, &result);
  if (result == GL_FALSE) {
    int lenght;
    glGetShaderiv(id, GL_INFO_LOG_LENGTH, &lenght);
    char *message = (char *)alloca(lenght * sizeof(char));
    glGetShaderInfoLog(id, lenght, &lenght, message);
    std::cout << message << "\n";
  }

  return id;
}

ShaderProgramSource Shader::parseShader(const std::string &filePath)
{
    enum class ShaderType
    {
      None = -1 , VERTEX = 0 , FRAGMENT = 1
    };

    std::ifstream stream(filePath);
    std::string line;
    std::stringstream ss[2];

    ShaderType type = ShaderType::None;
    while(getline(stream,line))
    {
        if(line.find("#shader") != std::string::npos)
        {
          if(line.find("vertex") != std::string::npos)
          {
            type = ShaderType::VERTEX;
          }
          else if(line.find("fragment") != std::string::npos)
          {
            type = ShaderType::FRAGMENT;

          }
        }
        else
        {
            ss[(int)type] << line << "\n";
        }
    }

    return {ss[0].str(),ss[1].str()};


}

unsigned int Shader::createShader(const std::string &vertexShader,const std::string &fragmentShader) {
  unsigned int program = glCreateProgram();
  unsigned int vs = compileShader(GL_VERTEX_SHADER, vertexShader);
  unsigned int fs = compileShader(GL_FRAGMENT_SHADER, fragmentShader);

  glAttachShader(program, vs);
  glAttachShader(program, fs);
  glLinkProgram(program);
  glValidateProgram(program);

  glDeleteShader(vs);
  glDeleteShader(fs);
  
  return program;
}


void Shader::bind() const 
{
  GlCall(glUseProgram(m_RendererId));
};

void Shader::unBind() const
{
  GlCall(glUseProgram(0));
};

void Shader::setUniform1i(const std::string &name, int value)
{
  GlCall(glUniform1i(getUniformLocation(name),value));
}

void Shader::setUniform1f(const std::string &name, float value)
{
  GlCall(glUniform1f(getUniformLocation(name),value));
}

void Shader::setUniform1fv(const std::string &name, float* value, int count)
{
  GlCall(glUniform1fv(getUniformLocation(name),count,value));
}

void Shader::setUniform3f(const std::string &name,float v0,float v1,float v2)
{
  GlCall(glUniform3f(getUniformLocation(name),v0,v1,v2))
}

void Shader::setUniform4f(const std::string &name,float v0,float v1,float v2,float v3)
{
  GlCall(glUniform4f(getUniformLocation(name),v0,v1,v2,v3))
}

void Shader::setUniformMat4f(const std::string &name,const glm::mat4 &matrix)
{
  GlCall(glUniformMatrix4fv(getUniformLocation(name),1,GL_FALSE,&matrix[0][0]));
}

unsigned int Shader::getUniformLocation(const std::string &name)
{
  if(m_LocationCache.find(name) != m_LocationCache.end()){return m_LocationCache[name];}
  GlCall(unsigned int location = glGetUniformLocation(m_RendererId,name.c_str()));
  m_LocationCache[name] = location;
  return location;
}

unsigned int Shader::GetRendererID()
{
  return m_RendererId;
}

void Shader::setUniform64(const::std::string &name , const uint64_t& handler)
{
  GlCall(glUniformHandleui64ARB(getUniformLocation(name),handler));
}


void Shader::setMaterial(const Material &material) {
    // Tüm değişkenlerin konumlarını (location) alıyoruz
    GLint kdLoc      = glGetUniformLocation(m_RendererId, "u_Material.Kd");
    GLint ksLoc      = glGetUniformLocation(m_RendererId, "u_Material.Ks");
    GLint nsLoc      = glGetUniformLocation(m_RendererId, "u_Material.Ns");
    GLint paddingLoc = glGetUniformLocation(m_RendererId, "u_Material.padding");
    GLint mapKdLoc   = glGetUniformLocation(m_RendererId, "u_Material.map_Kd");
    GLint mapKsLoc   = glGetUniformLocation(m_RendererId, "u_Material.map_Ks");
    GLint mapNrLoc   = glGetUniformLocation(m_RendererId, "u_Material.map_Nr");

    // Hepsini sırasıyla gönderiyoruz
    GlCall(glUniform3fv(kdLoc, 1, &material.Kd[0]));
    GlCall(glUniform3fv(ksLoc, 1, &material.Ks[0]));
    GlCall(glUniform1f(nsLoc, material.Ns));
    GlCall(glUniform1f(paddingLoc, material.padding));
    GlCall(glUniformHandleui64ARB(mapKdLoc, material.map_Kd));
    GlCall(glUniformHandleui64ARB(mapKsLoc, material.map_Ks));
    GlCall(glUniformHandleui64ARB(mapNrLoc, material.map_Nr));
}
