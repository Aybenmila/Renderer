#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

enum class LightType
{
    Directional,
    Point,
    Spot
};

inline float returnLightType(LightType type)
{
    switch (type) {
        
        case LightType::Directional:
            return 0.0f;
        case LightType::Point:
            return 1.0f;
        case LightType::Spot:
            return 2.0f;

    }
}

struct LightList
{   

    std::vector<float> lightList; 

    LightList(const int& size);
   ~LightList();
};

struct Light{
    void createLight(LightList& lightList, glm::vec3 position , glm::vec3 diffuseLevel , glm::vec3 specularLevel , float ambientLevel , float Constant , float Linear , float Quadratic , LightType lightType)
    { 

        float type = returnLightType(lightType); 

        lightList.lightList.insert(lightList.lightList.end(), &position.x, &position.x + 3);
        lightList.lightList.insert(lightList.lightList.end(), 3, ambientLevel);
        lightList.lightList.insert(lightList.lightList.end(), &diffuseLevel.x, &diffuseLevel.x + 3);
        lightList.lightList.insert(lightList.lightList.end(), &specularLevel.x, &specularLevel.x + 3);  
        lightList.lightList.insert(lightList.lightList.end(), 1, 1.0f);    lightList.lightList.insert(lightList.lightList.end(), 1, 0.0014f);    lightList.lightList.insert(lightList.lightList.end(), 1, 0.000007f);
        lightList.lightList.insert(lightList.lightList.end(), 1 , 1.0f );
    
    }
};

