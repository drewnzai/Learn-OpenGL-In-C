#version 330 core
layout (location = 0) in vec3 aPos;

uniform float horizontalOffset;
out vec4 vertexColour;

void main(){
    gl_Position = vec4(aPos.x + horizontalOffset, aPos.y, aPos.z, 1.0);
    vertexColour = vec4(0.5, 0.0, 0.0, 1.0);
}