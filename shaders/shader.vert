#version 460 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in float aRadius;    // optional second attribute
uniform mat4 uViewProj;
uniform float uPointScale;
void main() {
    gl_Position = vec4(aPos * 0.5, 1.0);
    gl_PointSize = 10.0;
    //gl_Position = uViewProj * vec4(aPos, 1.0);
    //gl_PointSize = uPointScale * aRadius / gl_Position.w;
}