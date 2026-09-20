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
    float Shininess; // 퐁 셰이딩용
};

uniform MaterialInfo Material;


uniform vec2 resolution;

void main() {
    // 래스터화 과정에서 길이가 변할 수 있으므로 다시 normalize
    vec3 N = normalize(v_normal);
    vec3 L = normalize(Light.Position.xyz - v_position);
    vec3 V = normalize(-v_position); // 카메라가 원점(0,0,0)이므로

    vec3 finalColor = vec3(0.0);

    // 1. Ambient
    vec3 ambient = Material.Ka * Light.LightIntensity;
   // ★ 화면의 왼쪽 절반 (gl_FragCoord.x는 픽셀 단위 좌표값)
 //   if (gl_FragCoord.x < resolution.x * 0.5) {
        // ------------------ [Cartoon (Toon) Shading] ------------------
        float cosine = max(dot(L, N), 0.0);
        const int levels = 3;
        const float scaleFactor = 1.0 / float(levels);
        float toonValue = floor(cosine * float(levels)) * scaleFactor;
        
        vec3 diffuse = Material.Kd * Light.LightIntensity * toonValue;
        finalColor = ambient + diffuse; // Toon은 Specular 제외
  //  } 
    // ★ 화면의 오른쪽 절반
  //  else {
        // ------------------ [Standard Phong Shading] ------------------
        // 1. Diffuse (부드러운 그라데이션)
       // float dotLN = max(dot(L, N), 0.0);
       // vec3 diffuse = Material.Kd * Light.LightIntensity * dotLN;

        // 2. Specular (기존 Blinn-Phong 또는 Phong)
       // vec3 V = normalize(-v_position);
       // vec3 H = normalize(V + L);
       // vec3 specular = Light.LightIntensity * pow(max(dot(H, N), 0.0), Material.Shininess);
        
//finalColor = ambient + diffuse + specular;
   // }

    FragColor = vec4(finalColor, 1.0);
}