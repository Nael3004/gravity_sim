#version 460 core
out vec4 FragColor;
in float alpha;
void main() {
    vec2 p = gl_PointCoord * 2.0 - 1.0;     // map to -1..1
    float d2 = dot(p, p);
    if (d2 > 1.0) discard;                  // outside the circle → no pixel
    float z = sqrt(1.0 - d2);               // fake sphere normal for shading
    FragColor = vec4(vec3(0.3 + 0.7 * z), 1.0);
    FragColor = FragColor * alpha;
}