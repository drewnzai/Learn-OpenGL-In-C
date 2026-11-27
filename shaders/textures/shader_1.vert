#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColour;
layout (location = 2) in vec2 aTexture;


out vec3 vertexColour;
out vec2 textCoord;

void main(){
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
    vertexColour = aColour;
    textCoord = aTexture;
}