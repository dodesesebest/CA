#version 330 core

in vec3  fvertex;
in vec3  fnormal;

uniform vec3  matdiffFront;
uniform vec3  matspecFront;
uniform float matshinFront;
uniform vec3  matdiffBack;
uniform vec3  matspecBack;
uniform float matshinBack;
uniform float alpha = 1;
uniform bool shading = true;

const vec3 ambientLight = vec3(0.2, 0.2, 0.2);
const int MAX_LIGHTS = 4;
uniform vec3 lightPos[MAX_LIGHTS];
uniform vec3 lightColor[MAX_LIGHTS];
uniform int  numLights;

out vec4 FragColor;

vec3 matdiff;
vec3 matspec;
float matshin;

uniform vec3 cameraPos;


vec3 Ambient() {
    return ambientLight*matdiff;
}

vec3 Lambert(vec3 NormSCO, vec3 L, int i)
{
    float diff = max(dot(NormSCO, L), 0.0);
    return lightColor[i] * matdiff * diff;
}

vec3 Phong(vec3 NormSCO, vec3 L, vec3 vertSCO, int i)
{
    if(matshin == 0.0) return vec3(0.0);
       vec3 R = reflect(-L, NormSCO);
       float spec = pow(max(dot(R, vertSCO), 0.0), matshin);
       return lightColor[i] * matspec * spec;;
}

float Fresnel(vec3 N, vec3 V) {
    float f = pow(1.0 - max(dot(N, V), 0.0), 3.0);
    return clamp(f, 0.0, 1.0);
}

void main()
{  	
    vec3 N = normalize(fnormal);
        vec3 V = normalize(cameraPos - fvertex);

        if (N.z < 0.0)
        {
            matdiff = matdiffBack;
            matspec = matspecBack;
            matshin = matshinBack;
            N = -N;
        }
        else
        {
            matdiff = matdiffFront;
            matspec = matspecFront;
            matshin = matshinFront;
        }

        // Farbe initialisieren
        vec3 color = vec3(0.0);

        if(shading){
            color += Ambient();

            for(int i = 0; i < numLights; ++i)
            {
                vec3 L = normalize(lightPos[i] - fvertex);
                color += Lambert(N, L, i);
                color += Phong(N, L, V, i);
            }
        }
        else
        {
            color = matdiff;
        }
        float fres = Fresnel(N, V);
        vec3 reflectionColor = vec3(0.7, 0.8, 1.0);
        color = mix(color, reflectionColor, fres * 0.5);
        color *= vec3(0.6, 0.8, 1.0);

        FragColor = vec4(color, alpha);
}
//Set camera_pos in Render-Code
