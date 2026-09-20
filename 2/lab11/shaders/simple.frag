#version 450

// 버텍스 셰이더에서 넘어온 데이터 (보간됨)
in vec3 v_position;
in vec3 v_normal;

out vec4 FragColor;

struct Spot
{ 
vec4 position; 
vec3 direction; 
vec3 intensity; 
float exponent; 
float cutoff; 
float innercutoff; 
}; 
uniform Spot spot; 

const float constantAttenuation = 1.0; 
const float linearAttenuation = 0.01f; 
const float quadraticAttenuation = 0.001f;

struct MaterialInfo {
    vec3 Ka, Kd, Ks;
    float Shininess;
};
uniform MaterialInfo Material;

void main() {
    // 래스터화 과정에서 길이가 변할 수 있으므로 다시 normalize
    vec3 N = normalize(v_normal);
    vec3 L = normalize(spot.position.xyz - v_position);
    vec3 V = normalize(-v_position); // 카메라가 원점(0,0,0)이므로
    vec3 H = normalize(V + L);

    float dist = length(spot.position.xyz - v_position);
    float attenuation = 1.0 / (constantAttenuation + (linearAttenuation * dist) + (quadraticAttenuation * dist * dist));
    
    float spotDot = dot(-L, normalize(spot.direction)); //e 
    float spotAttenuation;
    if(spotDot > cos(spot.innercutoff)){
    spotAttenuation = 1.0;  //attenuation을 그대로 이용
    }
    else{    
    float spotValue = smoothstep(cos(spot.cutoff), cos(spot.innercutoff), spotDot);
    spotAttenuation = pow(spotValue, spot.exponent);
    }
    attenuation *= spotAttenuation;


    float dotLN = max(dot(L, N), 0.0);    
    vec3 ambient = Material.Ka * spot.intensity * attenuation;
    vec3 diffuse = Material.Kd * spot.intensity * dotLN * attenuation;
    vec3 spec = Material.Ks * spot.intensity * pow(max(dot(H, N), 0.0), Material.Shininess) * attenuation;

    // 최종 색상 출력
    FragColor = vec4(ambient + diffuse + spec, 1.0);
}