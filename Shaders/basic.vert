#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

layout(location = 2) in vec2 texCoords;

uniform int mapMode;
uniform bool isOverlay;
uniform vec4 overlayRect;
uniform mat4 model;
uniform mat4 viewProjection;
uniform mat3 normalMatrix;

out vec2 uv;
out vec3 worldPosition;
out vec3 worldNormal;

void main()
{
    uv = texCoords;
    // Slojevi mape koriste ortogonalnu projekciju u matrici model.
    if (mapMode >= 1 && mapMode <= 4) {
        gl_Position = model * vec4(position.xy, 0.0, 1.0);
        return;
    }
    if (isOverlay) {
        // Kartica ostaje u uglu ekrana bez obzira na položaj kamere.
        gl_Position = vec4(overlayRect.xy + (position.xy + 0.5) * overlayRect.zw, 0.0, 1.0);
        return;
    }

    vec4 world = model * vec4(position, 1.0);
    worldPosition = world.xyz;
    worldNormal = normalMatrix * normal;
    gl_Position = viewProjection * world;
}
