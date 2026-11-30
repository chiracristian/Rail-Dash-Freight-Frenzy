#version 330

// Input
in vec3 frag_color;
in vec3 world_position;
in vec3 world_normal;

// Output
layout(location = 0) out vec4 out_color;

uniform int change_color_over_time;
uniform float change_color_progress;

// Lighting Uniforms
uniform vec3 light_direction;
uniform vec3 eye_position;
uniform float material_kd;
uniform float material_ks;
uniform int material_shininess;

void main()
{
    vec3 light_color = vec3(1.f, 1.f, 1.f);

	vec3 base_color = frag_color;
    if (change_color_over_time == 1) {
        vec3 red = vec3(1.f, 0.f, 0.f);
        base_color = mix(frag_color, red, change_color_progress);
    }

    // Ambient
    float ambient_strength = 0.55f;
    vec3 ambient = ambient_strength * light_color * base_color;

    // Diffuse
    vec3 N = normalize(world_normal);
    vec3 L = normalize(-light_direction);
    float diff = max(dot(N, L), 0.0);
    vec3 diffuse = material_kd * diff * light_color * base_color;

    // Specular
    vec3 V = normalize(eye_position - world_position);
    vec3 R = reflect(-L, N);
    float spec = pow(max(dot(V, R), 0.0), material_shininess);
    vec3 specular = material_ks * spec * light_color;

    vec3 final_color = ambient + diffuse + specular;
    out_color = vec4(final_color, 1.0);
}
