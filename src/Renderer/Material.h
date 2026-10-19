#pragma once 

#include <string>

#include <glm/glm.hpp>

struct mat
{
    std::string name;
    glm::vec3 Kd;
    glm::vec3 Ks;
    float Ns;
    uint64_t map_Kd;
    uint64_t map_Ks;
    uint64_t map_Nr;
};

class Material
{
    Material();
    ~Material();
};
