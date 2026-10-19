#pragma once

#include <string>
#include <unordered_map>
#include <glm/glm.hpp>


struct ShaderProgramSource
{
  std::string VertexSource;
  std::string FragmentSource;
};

class Shader
{
    private:
        std::string m_FilePath;
        unsigned int m_RendererId;
        std::unordered_map<std::string , int> m_LocationCache;

    public:
    Shader(const std::string &filePath);
    ~Shader();

    void bind() const;
    void unBind() const;
    void setUniform1f(const std::string &name, float value);
    void setUniform1fv(const std::string &name, float* value,int count);
    void setUniform1i(const std::string &name, int value);
    void setUniform3f(const std::string &name, float v0 , float v1 , float v3);
    void setUniform4f(const std::string &name, float v0 , float v1 , float v3 , float v4);
    void setUniformMat4f(const std::string &name,const glm::mat4 &matrix);
    void setUniform64(const::std::string &name , const uint64_t& handler);
    void setMaterial(const uint64_t& diffuse , const uint64_t& specular, const float& shininess);
    unsigned int GetRendererID();

    private:
        unsigned int getUniformLocation(const std::string &name);
        unsigned int compileShader(unsigned int type,const std::string &source);
        ShaderProgramSource parseShader(const std::string &filePath);
        unsigned int createShader(const std::string &vertexShader,const std::string &fragmentShader);
};