#version 410 core
out vec4 FragColor;

in vec3 vertexColor;
in vec2 texCoord;

uniform sampler2D texture0;
uniform sampler2D texture1;

void main(){
    vec4 texColor0=texture(texture0,texCoord);
    vec4 texColor1=texture(texture1,texCoord);
    FragColor=texColor0*texColor1;
}