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
    
    v_Normal = mat3(u_Model) * normals; 
    
    v_FragPos = vec3(u_Model * position); 
}



#shader fragment
#version 460 core

layout(location = 0) out vec4 color;

const int MAX_LIGHTS = 100;

in vec2 v_TexCoords;
in vec3 v_Normal;
in vec3 v_FragPos;

// main.cpp tarafındaki float dizisi (x, y, z sırasıyla)
uniform float u_LightList[MAX_LIGHTS * 3]; 
uniform int u_LightCount;

// main.cpp içindeki "u_Texture" ismiyle eşleştirildi
uniform sampler2D u_Texture; 
uniform float u_UseTexture;
uniform vec4 u_Color = vec4(1.0, 1.0, 1.0, 1.0);
uniform vec4 u_AmbientLight = vec4(0.2, 0.2, 0.2, 1.0); 

void main()
{
    // 1. Temel Obje / Kaplama Rengi Hesaplama
    vec4 baseColor = u_Color;
    if (u_UseTexture > 0.5)
    {
        baseColor = texture(u_Texture, v_TexCoords) * u_Color;
    }

    // 2. Işık Hesaplaması
    vec3 totalDiffuse = vec3(0.0);
    vec3 norm = normalize(v_Normal);

    if (u_LightCount > 0)
    {
        for (int i = 0; i < u_LightCount; i++)
        {
            // u_LightList dizisinden x, y, z koordinatlarını al
            vec3 lightPos = vec3(u_LightList[i * 3], u_LightList[i * 3 + 1], u_LightList[i * 3 + 2]); 
            
            vec3 lightDir = normalize(lightPos - v_FragPos);
            float diff = max(dot(norm, lightDir), 0.0);
            
            // Işıkları birbiri üstüne ekle (topla)
            totalDiffuse += diff * vec3(1.0, 1.0, 1.0); 
        }
    }

    // 3. Ortam Işığı (Ambient) + Toplam Yaylan Işık (Diffuse)
    vec3 resultLighting = u_AmbientLight.rgb + totalDiffuse;

    // 4. Nihai Renk Çıkışı
    color = vec4(baseColor.rgb * resultLighting, baseColor.a);
}