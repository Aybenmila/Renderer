#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "renderer.h"

class Camera
{
private:
    glm::vec3 m_CameraPos;
    glm::vec3 m_CameraTarget;
    glm::vec3 m_CameraDirection;
    glm::vec3 m_Up;
    glm::vec3 m_CameraRight;
    glm::vec3 m_CameraUp;
    glm::vec3 m_CameraFront;

public:
    enum class DataType
    {
        Position,
        Target,
        Direction,
        Up,
        Right,
        CameraUp,
        Front
    };

    Camera(const glm::vec3& pos, const glm::vec3& target, glm::mat4& view);

    void setData(const glm::vec3& value, DataType type);
    glm::vec3 getData(DataType type) const;

};
