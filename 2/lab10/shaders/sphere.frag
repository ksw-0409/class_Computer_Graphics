#version 450

// 버텍스 셰이더에서 넘어온 데이터 (보간됨)
in vec3 v_position;
in vec3 v_normal;

out vec4 FragColor;

struct LightInfo {
    vec4 Position; // Eye coords
    vec3 LightIntensity; // Id = Is = Ia (슬라이드 8 적용)
};
uniform LightInfo Light;

struct MaterialInfo {
    vec3 Ka, Kd;
    float Shininess;
};
uniform MaterialInfo Material;

void main() {
    // 래스터화 과정에서 길이가 변할 수 있으므로 다시 normalize
    vec3 N = normalize(v_normal);
    vec3 L = normalize(Light.Position.xyz - v_position);
    vec3 V = normalize(-v_position); // 카메라가 원점(0,0,0)이므로
    
    // 1. Ambient
    vec3 ambient = Material.Ka * Light.LightIntensity;

    // 2. Diffuse
    float dotLN = max(dot(L, N), 0.0);
    vec3 diffuse = Material.Kd * Light.LightIntensity * dotLN;

    // 3. Specular (Phong reflection 모델)
    // vec3 R = reflect(-L, N);
    //float dotRV = max(dot(R, V), 0.0);
    //vec3 specular = Light.LightIntensity * pow(dotRV, Material.Shininess);
    
    vec3 H=normalize(V+L);
    vec3 specular=Light.LightIntensity * pow(dot(H,N), Material.Shininess);

    // 최종 색상 합산
    FragColor = vec4(ambient + diffuse + specular, 1.0);
}