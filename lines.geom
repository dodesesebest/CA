#version 330 core

layout(points) in;
layout(triangle_strip, max_vertices = 4) out;

uniform mat4 ProjMatrix;
uniform mat4 ViewMatrix;
uniform float radius;     // size of each particle

out vec3 fvertex;
out vec3 fnormal;

// Utility: get camera right and up vectors from the view matrix
vec3 getCameraRight() {
    return vec3(ViewMatrix[0][0], ViewMatrix[1][0], ViewMatrix[2][0]);
}

vec3 getCameraUp() {
    return vec3(ViewMatrix[0][1], ViewMatrix[1][1], ViewMatrix[2][1]);
}

void main()
{
    vec3 center = gl_in[0].gl_Position.xyz;
    vec3 camRight = getCameraRight();
    vec3 camUp = getCameraUp();

    vec3 offset1 = (-camRight - camUp) * radius;
    vec3 offset2 = ( camRight - camUp) * radius;
    vec3 offset3 = (-camRight + camUp) * radius;
    vec3 offset4 = ( camRight + camUp) * radius;

    mat4 ViewProj = ProjMatrix * ViewMatrix;
    vec3 normal = normalize(-center);  // rough approximation for now

    // Vertex 1
    fvertex = (ViewMatrix * vec4(center + offset1, 1.0)).xyz;
    fnormal = normal;
    gl_Position = ProjMatrix * vec4(fvertex, 1.0);
    EmitVertex();

    fvertex = (ViewMatrix * vec4(center + offset2, 1.0)).xyz;
    fnormal = normal;
    gl_Position = ProjMatrix * vec4(fvertex, 1.0);
    EmitVertex();

    fvertex = (ViewMatrix * vec4(center + offset3, 1.0)).xyz;
    fnormal = normal;
    gl_Position = ProjMatrix * vec4(fvertex, 1.0);
    EmitVertex();

    fvertex = (ViewMatrix * vec4(center + offset4, 1.0)).xyz;
    fnormal = normal;
    gl_Position = ProjMatrix * vec4(fvertex, 1.0);
    EmitVertex();

    EndPrimitive();
}
