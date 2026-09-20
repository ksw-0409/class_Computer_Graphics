#version 450
//call per pixel
//running on GPU

in vec3 Position;
in vec3 Normal;
in vec2 uv;
in mat3 TBN;

//반드시 fragment shader는 하나 이상의 vec4 타입의 out이 있어야 함
out vec4 fragColor;

uniform sampler2D Tex1;
uniform sampler2D NormalMap;  

//uniform mat3 nmat;
uniform mat4 vm;

struct LightInfo
{
    vec4 Position;
    vec3 Ia;
    vec3 Id;
    vec3 Is;
};

uniform LightInfo Light;

struct MaterialInfo
{
    vec3 Ka; // Ambient reflectivity 
    vec3 Kd; // Diffuse reflectivity 
    vec3 Ks; // Specular reflectivity
    float Shiness; // Specular shininess factor (phong exponent)
};

uniform MaterialInfo Material;



void main()
{
    // 2. 노말 매핑 핵심 로직 추가
    // 노말 맵에서 [0, 1] 범위의 RGB 값을 읽어옴
    vec3 localNormal = texture(NormalMap, uv).rgb;
    // RGB 값 [0, 1]을 실제 벡터 범위인 [-1, 1]로 변환 및 정규화
    localNormal = normalize(localNormal * 2.0 - 1.0);
    

    // 탄젠트 공간의 노말에 TBN 행렬을 곱해 뷰 공간(또는 월드 공간)의 노말로 변환
    vec3 N = normalize(TBN * localNormal);

    vec3 L = normalize(Light.Position.xyz - Position);
    vec3 V = normalize(vec3(0, 0, 0) - Position);
    vec3 R = normalize(reflect(-L, N));
    vec3 H = normalize(L + V);

    vec3 ambient = Material.Ka * Light.Ia;

    vec3 diffuse = Material.Kd * Light.Id * max(dot(L,N), 0.0); //Calculate Kd*Id*(L·N) 

    //float specular_color = max(dot(R,V), 0.0);
    float specular_color = max(dot(H,N), 0.0);
    specular_color = pow(specular_color, Material.Shiness);//phong

    vec3 specular = Material.Ks *Light.Is * specular_color; 
  

    vec4 texColor = texture( Tex1, uv );

    vec4 c = vec4(ambient + diffuse, 1.0)*texColor + vec4(specular,1.0);
    fragColor = c;

}