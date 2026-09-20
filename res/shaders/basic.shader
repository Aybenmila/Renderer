#shader vertex
#version 460 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec3 normals;     
layout(location = 2) in vec2 texCoords;

out vec2 v_TexCoords;
out vec3 v_Normal;
out vec3 v_FragPos;

uniform mat4 u_Proj;
uniform mat4 u_View;
uniform mat4 u_Model;

void main()
{
    gl_Position = u_Proj * u_View * u_Model * position;
    v_TexCoords = texCoords;
    
    v_Normal =  mat3(transpose(inverse(u_Model))) * normals;
    
    v_FragPos = vec3(u_Model * position); 
}



#shader fragment
#version 460 core

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

layout(location = 0) out vec4 color;

const int MAX_LIGHTS = 100;

in vec2 v_TexCoords;
in vec3 v_Normal;
in vec3 v_FragPos;

uniform float u_LightList[MAX_LIGHTS * 3]; 
uniform int u_LightCount;

uniform sampler2D u_TextureSlot; 
uniform float u_UseTexture;
uniform vec4 u_Color = vec4(1.0, 1.0, 1.0, 1.0); 
uniform vec3 u_ViewPos;

// Dışarıdan (C++ tarafından) yüklenecek Material uniform'u
uniform Material u_Material;

void main()
{
    // 1. Temel Dokusal Renk
    vec4 baseColor = u_Color;
    if (u_UseTexture > 0.5)
    {
        baseColor = texture(u_TextureSlot, v_TexCoords) * u_Color;
    }

    vec3 totalDiffuse = vec3(0.0);
    vec3 totalSpecular = vec3(0.0);
    vec3 norm = normalize(v_Normal);
    vec3 viewDir = normalize(u_ViewPos - v_FragPos);

    // 2. Çoklu Işık Döngüsü
    if (u_LightCount > 0)
    {
        for (int i = 0; i < u_LightCount; i++)
        {
            vec3 lightPos = vec3(u_LightList[i * 3], u_LightList[i * 3 + 1], u_LightList[i * 3 + 2]); 
            vec3 lightDir = normalize(lightPos - v_FragPos);
            
            // Diffuse
            float diff = max(dot(norm, lightDir), 0.0);
            totalDiffuse += diff * u_Material.diffuse;

            // Specular
            if (diff > 0.0) 
            {
                vec3 reflectDir = reflect(-lightDir, norm);
                float spec = pow(max(dot(viewDir, reflectDir), 0.0), u_Material.shininess);
                totalSpecular += spec * u_Material.specular;
            }
        }
    }

    // 3. Ambient
    vec3 ambientResult =  u_Material.ambient;

    // 4. Renklerin Birleştirilmesi
    vec3 resultLighting = ambientResult + totalDiffuse;
    
    color = vec4(baseColor.rgb * resultLighting + totalSpecular, baseColor.a);
}