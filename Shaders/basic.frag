#version 330 core

in vec2 uv;
in vec3 worldPosition;
in vec3 worldNormal;

uniform sampler2D imageTexture;
uniform int mapMode;
uniform int digit;
uniform bool isOverlay;
uniform float opacity;
uniform vec3 faceColor;
uniform vec3 lightPosition;
uniform vec3 cameraPosition;
uniform vec3 screenPosition;
uniform vec3 screenDirection;

out vec4 fragmentColor;

vec3 screenLight(vec3 N, vec3 V)
{
    vec3 offset = screenPosition - worldPosition;
    float d = length(offset);
    if (d < 0.001 || d >= 1.0) return vec3(0.0);

    vec3 L = offset / d;
    float incidence = max(dot(N, L), 0.0);
    float emission = max(dot(screenDirection, -L), 0.0);
    float attenuation = (1.0 - smoothstep(0.55, 1.0, d)) / (1.0 + 6.0 * d * d);
    float shine = pow(max(dot(reflect(-L, N), V), 0.0), 16.0);
    vec3 color = vec3(0.22, 0.82, 1.0);
    return color * emission * attenuation * incidence * (1.6 * faceColor + 0.25 * shine);
}

void main()
{
    // Redoslijed odgovara enum Mode u Map.cpp.
    if (mapMode == 1 || mapMode == 2) {
        if (mapMode == 2 && distance(uv, vec2(0.5)) > 0.5) discard;
        fragmentColor = vec4(faceColor, 1.0);
        return;
    }
    if (mapMode == 3 || mapMode == 5) {
        fragmentColor = texture(imageTexture, uv);
        return;
    }
    if (mapMode == 4) {
        fragmentColor = texture(imageTexture, vec2((uv.x + float(digit)) / 10.0, uv.y));
        return;
    }
    if (isOverlay) {
        vec4 pixel = texture(imageTexture, uv);
        fragmentColor = vec4(pixel.rgb, pixel.a * opacity);
        return;
    }

    vec3 N = normalize(worldNormal);
    vec3 L = normalize(lightPosition - worldPosition);
    vec3 V = normalize(cameraPosition - worldPosition);

    vec3 ambient = 0.40 * faceColor;
    float incidence = max(dot(N, L), 0.0);
    vec3 diffuse = 0.80 * incidence * faceColor;

    float shine = 0.0;
    if (incidence > 0.0) {
        vec3 R = reflect(-L, N);
        shine = pow(max(dot(R, V), 0.0), 32.0);
    }
    vec3 specular = vec3(0.12 * shine);

    fragmentColor = vec4(ambient + diffuse + specular + screenLight(N, V), opacity);
}
