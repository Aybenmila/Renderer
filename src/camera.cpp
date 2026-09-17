#include "camera.h"

Camera::Camera(const glm::vec3& pos , const glm::vec3& target , glm::mat4& view): m_CameraPos(pos) , m_CameraTarget(target) 
{
    m_CameraDirection  = glm::normalize(m_CameraPos- m_CameraTarget);
    m_Up = glm::vec3(0.0f,1.0f,0.0f);
    m_CameraRight = glm::normalize(glm::cross(m_Up,m_CameraDirection));
    m_CameraUp = glm::cross(m_CameraDirection,m_CameraRight);
    m_CameraFront = glm::vec3(0.0f,0.0f,-1.0f);

    view = glm::lookAt(m_CameraPos,m_CameraPos + m_CameraFront,m_CameraUp);
}