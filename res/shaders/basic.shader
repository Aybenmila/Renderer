#shader vertex
#version 460 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec3 normals;     // KESİNLİKLE vec3 OLMALI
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

in vec2 v_TexCoords;
in vec3 v_Normal;
in vec3 v_FragPos;

uniform vec4 u_LightPos; 
uniform sampler2D u_TextureSlot;
uniform float u_UseTexture;
uniform vec4 u_Color = vec4(1.0, 1.0, 1.0, 1.0);
uniform vec4 u_AmbientLight; // C++'tan gelen vec4 (ambient.r, ambient.g, ambient.b, ambient.a)

void main()
{
    vec3 lightPos = u_LightPos.xyz; 
    vec3 norm = normalize(v_Normal);
    vec3 lightDir = normalize(lightPos - v_FragPos);

    // Diffuse (Yayılan) Işık Hesaplaması
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * vec3(1.0, 1.0, 1.0); 
    
    // ÇÖZÜM: u_AmbientLight'ın sadece ilk 3 bileşenini (.rgb) diffuse (vec3) ile topluyoruz
    vec3 lightingResult = (u_AmbientLight.rgb + diffuse) * u_Color.rgb;

    if (u_UseTexture > 0.5)
    {
        // Doku rengini alırken dokunun kendi alpha kanalını korumak daha sağlıklıdır
        vec4 texColor = texture(u_TextureSlot, v_TexCoords);
        color = vec4(texColor.rgb * lightingResult, texColor.a);
    }
    else 
    {
        color = vec4(lightingResult, u_Color.a);
    }
}
