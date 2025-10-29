#include "scenebouncingballs.h"
#include "glutils.h"
#include "model.h"
#include <QMatrix4x4>
#include <iostream>
#include <cmath>

SceneBouncingBalls::SceneBouncingBalls() {
    widget = new WidgetBouncingBalls();

    const std::vector<std::string> solvers = { "Euler", "Symplectic Euler", "Midpoint", "RK2" };
    widget->setSolverTypes(solvers);
    widget->setSolver1(1);
}

SceneBouncingBalls::~SceneBouncingBalls() {
    if (widget) delete widget;
    if (shaderPhong) delete shaderPhong;
    if (shaderLines) delete shaderLines;
    if (vaoSphere) delete vaoSphere;
    if (vaoFloor) delete vaoFloor;
    if (vaoPlane1) delete vaoPlane1;
    if (vaoPlane2) delete vaoPlane2;
    if (integrator) delete integrator;

    systemBouncingBalls.deleteParticles();
    systemBouncingBalls.deleteForces();
    clearBuffers();
}

void SceneBouncingBalls::initialize() {
    // --- SHADERS AND MODELS ---
    shaderPhong = glutils::loadShaderProgram(":/shaders/phong.vert", ":/shaders/phong.frag");
    shaderLines = glutils::loadShaderProgram(":/shaders/lines.vert", ":/shaders/lines.geom", ":/shaders/lines.frag");

    Model sphere = Model::createIcosphere(3);
    vaoSphere = glutils::createVAO(shaderPhong, &sphere, buffers);
    numSphereFaces = sphere.numFaces();
    glutils::checkGLError();

    Model quad = Model::createQuad();
    vaoPlane1 = glutils::createVAO(shaderPhong, &quad, buffers);
    vaoPlane2 = glutils::createVAO(shaderPhong, &quad, buffers);

    // --- FORCES AND SYSTEM ---
    gravityAccel = 9.81;
    k_elastic = 0.9;
    k_friction = 0.1;

    fGravity = new ForceConstAcceleration(Vec3(0, -gravityAccel, 0));
    fDrag = new ForceDrag(0.02, 0.001);

    // create particles
    for(int i = 0; i < 3; i++)
    {
        Vec3 pos = Vec3(0.0 + i * 4.0, 50.0 + i * 5.0, 0.0);
        Vec3 vel = Vec3((rand() % 100 - 50) / 50.0, 0, 0);
        Particle* p = new Particle(pos, vel, 1.0);
        p->radius = 2.0;
        p->color = Vec3(0.2 + 0.3 * i, 0.3, 0.8 - 0.2 * i);
        systemBouncingBalls.addParticle(p);
        fGravity->addInfluencedParticle(p);
        fDrag->addInfluencedParticle(p);
    }

    systemBouncingBalls.addForce(fGravity);
    systemBouncingBalls.addForce(fDrag);

    // walls
    colliderWall1.setPlane(Vec3(1, 0, 0), -50);
    colliderWall2.setPlane(Vec3(-1, 0, 0), -50);

    // integrator
    integrator = new IntegratorSymplecticEuler();

    time = 0;
}

void SceneBouncingBalls::reset() {
    systemBouncingBalls.deleteParticles();
    systemBouncingBalls.deleteForces();
    initialize();
}

void SceneBouncingBalls::update(double dt) {
    time += dt;

    integrator->step(systemBouncingBalls, dt);

    Collision col;
    for(unsigned int i = 0; i < systemBouncingBalls.getNumParticles(); i++)
    {
        Particle* p = systemBouncingBalls.getParticle(i);

        if(colliderWall1.testCollision(p, col))
        {
            colliderWall1.resolveCollision(p, col, k_elastic, k_friction);
        }
        if(colliderWall2.testCollision(p, col))
        {
            colliderWall2.resolveCollision(p, col, k_elastic, k_friction);
        }

        if(p->pos.y() - p->radius < 0)
        {
            p->pos.y() = p->radius;
            p->vel.y() = -p->vel.y() * k_elastic;
        }

        for(unsigned int j = i + 1; j < systemBouncingBalls.getNumParticles(); j++)
        {
            Particle* p2 = systemBouncingBalls.getParticle(j);
            Collision colPP;
            if(systemBouncingBalls.testParticleCollisionContinuouse(p, p2, colPP))
            {
                systemBouncingBalls.resolveParticleCollision(p, p2, colPP, k_elastic, k_friction);
            }
        }
    }
}

void SceneBouncingBalls::paint(const Camera& cam) {
    QOpenGLFunctions* glFuncs = QOpenGLContext::currentContext()->functions();

    shaderPhong->bind();

    QMatrix4x4 camProj = cam.getPerspectiveMatrix();
    QMatrix4x4 camView = cam.getViewMatrix();
    shaderPhong->setUniformValue("ProjMatrix", camProj);
    shaderPhong->setUniformValue("ViewMatrix", camView);

    const int numLights = 2;
    const QVector3D lightPosWorld[numLights] = {QVector3D(1000,1000,1000), QVector3D(-1000,1000,-1000)};
    const QVector3D lightColor[numLights] = {QVector3D(1,1,1), QVector3D(1,1,1)};
    QVector3D lightPosCam[numLights];
    for (int i = 0; i < numLights; i++)
        lightPosCam[i] = camView * lightPosWorld[i];

    shaderPhong->setUniformValue("numLights", numLights);
    shaderPhong->setUniformValueArray("lightPos", lightPosCam, numLights);
    shaderPhong->setUniformValueArray("lightColor", lightColor, numLights);

    // draw walls
    vaoPlane1->bind();
    QMatrix4x4 modelMat;
    modelMat.translate(-50, 50, 0);
    modelMat.scale(1, 100, 100);
    shaderPhong->setUniformValue("ModelMatrix", modelMat);
    shaderPhong->setUniformValue("matdiff", 0.5f, 0.5f, 0.8f);
    glFuncs->glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    vaoPlane1->release();

    vaoPlane2->bind();
    modelMat.setToIdentity();
    modelMat.translate(50, 50, 0);
    modelMat.scale(1, 100, 100);
    shaderPhong->setUniformValue("ModelMatrix", modelMat);
    shaderPhong->setUniformValue("matdiff", 0.5f, 0.8f, 0.5f);
    glFuncs->glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    vaoPlane2->release();

    // draw spheres
    vaoSphere->bind();
    for (unsigned int i = 0; i < systemBouncingBalls.getNumParticles(); i++) {
        const Particle* p = systemBouncingBalls.getParticle(i);
        QMatrix4x4 modelMat;
        modelMat.translate(p->pos.x(), p->pos.y(), p->pos.z());
        modelMat.scale(p->radius);

        shaderPhong->setUniformValue("ModelMatrix", modelMat);
        shaderPhong->setUniformValue("matdiff", (GLfloat)p->color.x(), (GLfloat)p->color.y(), (GLfloat)p->color.z());
        shaderPhong->setUniformValue("matspec", 1.0f, 1.0f, 1.0f);
        shaderPhong->setUniformValue("matshin", 100.0f);
        glFuncs->glDrawElements(GL_TRIANGLES, 3*numSphereFaces, GL_UNSIGNED_INT, 0);
    }
    vaoSphere->release();

    shaderPhong->release();
}
