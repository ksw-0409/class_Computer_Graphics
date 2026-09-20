#version 450 

//call per vertex
//running on GPU 

layout(location=0)in vec3 pos; //atrribut num 0
layout(location=1)in vec3 normal; //atrribut num 1 

//data to frag shader
out vec3 LightIntensity;

struct LightInfo {
vec4 Position; // Light position in eye coords.
vec3 Ia;       // Ambient light intensity
vec3 Id;       // Diffuse light intensity
vec3 Is;       // Specular light intensity
};
uniform LightInfo Light;

struct MaterialInfo{
vec3 Ka;            // Ambient reflectivity
vec3 Kd;            // Diffuse reflectivity
//vec3 Ks;            // Specular reflectivity
float Shiness;    // Specular shininess factor (phong exponent)
};
uniform MaterialInfo Material;

uniform mat4 ModelViewMatrix; //view*model 행렬
uniform mat3 normalMatrix; //노말 행렬
uniform mat4 mvp; //mvp

void main()
{   
    vec3 N = normalize( normalMatrix * normal);
    vec4 P = ModelViewMatrix * vec4(pos, 1.0);  //어떻게 하면 local -> camera 좌표계 혹은 world좌표계 로 변환하나
    vec4 lp = ModelViewMatrix* Light.Position;

  
    vec3 L = normalize(lp.xyz - P.xyz);
    vec3 V=normalize(-P.xyz);
    //V: 카메라 좌표계 공간에서 카메라 위치는 원점이기 때문에 이런 식이 나옴
 
  
    vec3 ambient = vec3(0,0,0);
    vec3 diffuse = vec3(0,0,0);
    vec3 specular = vec3(0,0,0);
  
    //1. calcultate ambient 
    ambient=Material.Ka*Light.Ia;

    //2. caluclate diffuse 
    float dotLN=dot(L,N);
    diffuse =  Material.Kd*Light.Id*max(dotLN,0);  //Calculate Kd*Id*(L·N)   만일 if (L·N) < 0,  0으로 설정해야 함


    vec3 R = normalize(reflect(-L,N));   
    //3. calculate specular
    float dotRV = dot(R,V);
    specular=Light.Is*pow(max(dotRV,0.0),Material.Shiness);

    LightIntensity=ambient+diffuse+specular;
    gl_Position = mvp * vec4(pos, 1.0);
}
