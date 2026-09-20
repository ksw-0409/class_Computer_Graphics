#version 450
//call per pixel
//running on GPU

in vec3 Position;
in vec3 Normal;
in vec2 TexCoord;

//반드시 fragment shader는 하나 이상의 vec4 타입의 out이 있어야 함
out vec4 fragColor;

uniform sampler2D Tex1;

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
    vec4 Ip = vm * Light.Position;
    vec3 L = normalize(Ip.xyz - Position);
    vec3 N = normalize(Normal);
    vec3 V = normalize(vec3(0, 0, 0) - Position);
    vec3 R = normalize(reflect(-L, N));
    vec3 H = normalize(L + V);

    vec3 ambient = Material.Ka * Light.Ia;

    vec3 diffuse = Material.Kd * Light.Id * max(dot(L,N), 0.0); //Calculate Kd*Id*(L·N) //만일 if (L·N) < 0, 0으로 설정해야 함

    //float specular_color = max(dot(R,V), 0.0);
    float specular_color = max(dot(H,N), 0.0);
    specular_color = pow(specular_color, Material.Shiness);//phong

    vec3 specular = Material.Ks *Light.Is * specular_color; //Ks 안 곱해도 됨 
  
    vec4 texColor = texture( Tex1, TexCoord );

    vec4 c = vec4(ambient + diffuse, 1.0)*texColor + vec4(specular,1.0);
    fragColor = c;

}