#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 inTexCoords;
layout (location = 4) in vec3 instancePosition;

uniform mat4 projectionMatrix = mat4(1.0f);
uniform mat4 viewMatrix = mat4(1.0f);

out vec3 vertexColor;
out vec3 vertexNormal;
out vec3 vertexPosition;
out vec2 texCoords;

void main()
{
    if(gl_VertexID>36443) {
        vertexColor = clamp(0.2 + 1 * (abs(normal.y)), 0.0, 1.0) * vec3(0.2f, 0.5f, 0.f);
    } else {
        vertexColor = clamp(0.5 + 1 * (abs(normal.y)), 0.0, 1.0) * vec3(0.7f, 0.3f, 0.2f);
    }
    vertexNormal = normal;
    vertexPosition = position + instancePosition;
    texCoords = inTexCoords;
    gl_Position = projectionMatrix * viewMatrix * vec4(vertexPosition, 1.0);
}