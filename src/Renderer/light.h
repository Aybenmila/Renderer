#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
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
    return -1.0;
}

struct LightList
{   
    std::vector<float> lightList; 

    LightList(const int& size);
   ~LightList();
};

struct Light{
    void createLight(LightList& lightList,const glm::vec3& position ,const glm::vec3& diffuseLevel ,const glm::vec3& specularLevel ,const float& ambientLevel ,const float& Constant ,const float& Linear ,const float& Quadratic ,const LightType& lightType = LightType::Point, const glm::vec3 &spotDir = glm::vec3(0.0,0.0,0.0), const float& cutOff = 0.0f , const float& outerCutOff = 0.0f)
    { 

        float type = returnLightType(lightType); 

        lightList.lightList.insert(lightList.lightList.end(), &position.x, &position.x + 3);
        lightList.lightList.insert(lightList.lightList.end(), 3, ambientLevel);
        lightList.lightList.insert(lightList.lightList.end(), &diffuseLevel.x, &diffuseLevel.x + 3);
        lightList.lightList.insert(lightList.lightList.end(), &specularLevel.x, &specularLevel.x + 3);  
        lightList.lightList.insert(lightList.lightList.end(), 1 , type );
        lightList.lightList.insert(lightList.lightList.end(), 1, Constant);
        lightList.lightList.insert(lightList.lightList.end(), 1, Linear);
        lightList.lightList.insert(lightList.lightList.end(), 1, Quadratic);
        lightList.lightList.insert(lightList.lightList.end(), &spotDir.x, &spotDir.x + 3);
        lightList.lightList.insert(lightList.lightList.end(),1, cutOff);
        lightList.lightList.insert(lightList.lightList.end(),1, outerCutOff);

    
    }
};

