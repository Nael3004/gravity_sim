#version 460 core
layout (location = 0) in vec3 aPos;
uniform mat4 uViewProj;
uniform int uHead;        // index of the newest vertex
uniform int uCount;       // vertices in the trail
uniform float uPointSize;
out float alpha;
void main() {
    gl_Position = uViewProj * vec4(aPos, 1.0);
    gl_PointSize = uPointSize;
    int age = (uHead - gl_VertexID + uCount) % uCount;
    float t = float(age) / float(max(uCount - 1, 1));
    alpha = pow(1.0 - t, 2.0);
}