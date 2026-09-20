    #version 450 

    layout(location = 0) in vec3 coord3d; // 0 : attribu # (pos)
    layout(location = 1) in vec3 normal;// 1 : attribu # (color)
    layout(location = 2) in vec2 TexCoord;
    layout(location = 3) in vec3 aTangent;
    layout(location = 4) in vec3 aBitangent;

    out vec3 Position;
    out vec3 Normal;
    out vec2 uv;
    out mat3 TBN;

    uniform mat3 nmat;
    uniform mat4 vm;

    uniform mat4 mvp_sphere; 

    void main()
    {
        uv = TexCoord;
        Position = vec3(vm * vec4(coord3d,1.0f));
        Normal = nmat * normal;

        gl_Position = mvp_sphere * vec4(coord3d, 1.0f);
        vec3 T = normalize(nmat * aTangent);
        vec3 B = normalize(nmat * aBitangent);
        vec3 N = normalize(nmat * normal);
        TBN = mat3(T, B, N);
    }
