#version 330 core
out vec4 FragColor;

in vec3 vertexColour;
in vec2 textCoord;

uniform float change;

uniform sampler2D texture1;
uniform sampler2D texture2;

void main(){
    FragColor = mix(texture(texture1, textCoord),
                    texture(texture2, textCoord), change);
}