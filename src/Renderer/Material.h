#pragma once 

#include <string>
#include <vector>

#include <glm/glm.hpp>

struct Material 
{
    std::string name;
    glm::vec3 Kd;
    glm::vec3 Ks;
    float Ns;
    float padding = 0;
    uint64_t map_Kd;
    uint64_t map_Ks;
    uint64_t map_Nr;
};

struct MaterialList
{   
    std::vector<Material> materialList; 

};

class MaterialClass
{

};
