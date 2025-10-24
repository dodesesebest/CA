#include "scenecloth.h"
#include "glutils.h"
#include "model.h"
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLBuffer>


SceneCloth::SceneCloth() {
    widget = new WidgetCloth();
    connect(widget, SIGNAL(updatedParameters()), this, SLOT(updateSimParams()));
    connect(widget, SIGNAL(freeAnchors()), this, SLOT(freeAnchors()));
}

SceneCloth::~SceneCloth() {
    if (widget)      delete widget;
    if (shaderPhong) delete shaderPhong;
    if (vaoSphereS)  delete vaoSphereS;
    if (vaoSphereL)  delete vaoSphereL;
    if (vaoCube)     delete vaoCube;
    if (vaoMesh)     delete vaoMesh;
    if (vaoPlane)     delete vaoPlane;
    if (vboMesh)     delete vboMesh;
    if (iboMesh)     delete iboMesh;

    system.deleteParticles();
    if (fGravity)  delete fGravity;
    for (ForceSpring* f : springsStretch) delete f;
    for (ForceSpring* f : springsShear) delete f;
    for (ForceSpring* f : springsBend) delete f;
}

void SceneCloth::initialize() {

    // load shaders
    shaderPhong = glutils::loadShaderProgram(":/shaders/phong.vert", ":/shaders/phong.frag");
    shaderCloth = glutils::loadShaderProgram(":/shaders/cloth.vert", ":/shaders/cloth.geom", ":/shaders/cloth.frag");

    // create sphere VAOs
    Model sphere = Model::createIcosphere(3);
    vaoSphereL = glutils::createVAO(shaderPhong, &sphere, buffers);
    numFacesSphereL = sphere.numFaces();
    glutils::checkGLError();

    sphere = Model::createIcosphere(1);
    vaoSphereS = glutils::createVAO(shaderPhong, &sphere, buffers);
    numFacesSphereS = sphere.numFaces();
    glutils::checkGLError();

    // create cube VAO
    Model cube = Model::createCube();
    vaoCube = glutils::createVAO(shaderPhong, &cube, buffers);
    glutils::checkGLError();

    Model plane = Model::createQuad();
    vaoPlane = glutils::createVAO(shaderPhong, &plane, buffers);
    numFacesPlane = plane.numFaces();
    glutils::checkGLError();


    // create cloth mesh VAO
    vaoMesh = new QOpenGLVertexArrayObject();
    vaoMesh->create();
    vaoMesh->bind();
    vboMesh = new QOpenGLBuffer(QOpenGLBuffer::Type::VertexBuffer);
    vboMesh->create();
    vboMesh->bind();
    vboMesh->setUsagePattern(QOpenGLBuffer::UsagePattern::DynamicDraw);
    vboMesh->allocate(1000*1000*3*3*sizeof(float)); // sync with widget max particles
    shaderCloth->setAttributeBuffer("vertex", GL_FLOAT, 0, 3, 0);
    shaderCloth->enableAttributeArray("vertex");
    iboMesh = new QOpenGLBuffer(QOpenGLBuffer::Type::IndexBuffer);
    iboMesh->create();
    iboMesh->bind();
    iboMesh->setUsagePattern(QOpenGLBuffer::UsagePattern::StaticDraw);
    iboMesh->allocate(1000*1000*2*3*sizeof(unsigned int));
    vaoMesh->release();

    // create gravity force
    fGravity = new ForceConstAcceleration();
    system.addForce(fGravity);

    // TODO: in my solution setup, these were the colliders
    colliderBall.setCenter(Vec3(-45,-40,0));
    colliderBall.setRadius(30);
    colliderCube.setFromCenterSize(Vec3(-45,-5,0), Vec3(30, 20, 30));
    //colliderWalls.setFromCenterSize(Vec3(0, 0, 0), Vec3(200, 200, 200));
    //colliderWall.setPlane(Vec3(0, 0, 0), 100);
    colliderWall.setPlane(Vec3(0,1,0), -50);
}

void SceneCloth::reset()
{
    // we only update numParticles on resets
    updateSimParams();

    // reset particles
    system.deleteParticles();

    // reset forces
    system.clearForces();
    fGravity->clearInfluencedParticles();
    for (ForceSpring* f : springsStretch) delete f;
    springsStretch.clear();
    for (ForceSpring* f : springsShear) delete f;
    springsShear.clear();
    for (ForceSpring* f : springsBend) delete f;
    springsBend.clear();

    // cloth props
    Vec2 dims = widget->getDimensions();
    Vec2i dimParticles = widget->getNumParticles();
    numParticlesX = dimParticles.x();
    numParticlesY = dimParticles.y();
    clothWidth  = dims[0];
    clothHeight = dims[1];
    double edgeX = dims[0]/numParticlesX;
    double edgeY = dims[1]/numParticlesY;
    particleRadius = widget->getParticleRadius();

    // create particles
    numParticles = numParticlesX * numParticlesY;
    fixedParticle = std::vector<bool>(numParticles, false);

    for (int i = 0; i < numParticlesX; i++) {
        for (int j = 0; j < numParticlesY; j++) {

            int idx = i*numParticlesY + j;

            // TODO: you can play here with different start positions and/or fixed particles
            fixedParticle[idx] = false;
            if(i == 0) fixedParticle[idx] = true; //Setup Dragging
            if(j == numParticlesY-1) fixedParticle[idx] = true;
            double tx = i*edgeX - 0.5*clothWidth;
            double ty = j*edgeY - 0.5*clothHeight;
            //Vec3 pos = Vec3(ty+edgeY + 50, 100, tx - edgeX); //Setup Ball
            Vec3 pos = Vec3(ty+edgeY - 50, 100, tx - edgeX); //Setup Box

            Particle* p = new Particle();
            p->id = idx;
            p->pos = pos;
            p->prevPos = pos;
            p->vel = Vec3(0,0,0);
            p->mass = 1;
            p->radius = particleRadius;
            p->color = Vec3(235/255.0, 51/255.0, 36/255.0);

            system.addParticle(p);
            fGravity->addInfluencedParticle(p);
        }
    }

    // forces: gravity
    system.addForce(fGravity);

    // TODO: create spring forces
    double ks = widget->getStiffness();
    double kd = widget->getDamping();
    for(int i = 0; i < numParticlesX; i++)
    {
        for(int j = 0; j < numParticlesY; j++)
        {
            Particle* p1 = system.getParticle(i * numParticlesY + j);
            for(int k = i; k <= i + 2; ++k)
            {
                for(int l = j; l <= j + 2; ++l)
                {
                    if(k >= numParticlesX || l >= numParticlesY) continue;
                    if (k == i && l == j) continue;

                    int di = std::abs(k - i);
                    int dj = std::abs(l - j);
                    Particle* p2 = system.getParticle(k * numParticlesY + l);
                    double L = (p2->pos - p1->pos).norm();
                    ForceSpring* f = nullptr;

                    if((di == 1 && dj == 0) || (di == 0 && dj == 1)) {
                        f = new ForceSpring(p1, p2, L, ks, kd);
                        springsStretch.push_back(f);
                    }
                    else if(di == 1 && dj == 1) {
                        f = new ForceSpring(p1, p2, L, ks, kd);
                        springsShear.push_back(f);
                    }
                    else if((di == 2 && dj == 0) || (di == 0 && dj == 2)) {
                        f = new ForceSpring(p1, p2, L, ks, kd);
                        springsBend.push_back(f);
                    }
                    if(f)
                    {
                        system.addForce(f);
                    }
                }
            }
        }

    }

    // Code for PROVOT layout
    updateSprings();

    // update index buffer
    iboMesh->bind();
    numMeshIndices = (numParticlesX - 1)*(numParticlesY - 1)*2*3;
    int* indices = new int[numMeshIndices];
    int idx = 0;
    for (int i = 0; i < numParticlesX-1; i++) {
        for (int j = 0; j < numParticlesY-1; j++) {
            indices[idx  ] = i*numParticlesY + j;
            indices[idx+1] = (i+1)*numParticlesY + j;
            indices[idx+2] = i*numParticlesY + j + 1;
            indices[idx+3] = i*numParticlesY + j + 1;
            indices[idx+4] = (i+1)*numParticlesY + j;
            indices[idx+5] = (i+1)*numParticlesY + j + 1;
            idx += 6;
        }
    }
    void* bufptr = iboMesh->mapRange(0, numMeshIndices*sizeof(int),
                                     QOpenGLBuffer::RangeInvalidateBuffer | QOpenGLBuffer::RangeWrite);
    memcpy(bufptr, (void*)(indices), numMeshIndices*sizeof(int));
    iboMesh->unmap();
    iboMesh->release();
    delete[] indices;
    glutils::checkGLError();
}


void SceneCloth::updateSprings()
{
    double ks = widget->getStiffness();
    double kd = widget->getDamping();

    // here I update all ks and kd parameters.
    // idea: if you want to enable/disable a spring type, you can set ks to 0 for these
    for (ForceSpring* f : springsStretch)
    {
        f->setSpringConstant(ks);
        f->setDampingCoeff(kd);
    }
    for (ForceSpring* f : springsShear)
    {
        f->setSpringConstant(ks);
        f->setDampingCoeff(kd);
    }
    for (ForceSpring* f : springsBend)
    {
        f->setSpringConstant(ks);
        f->setDampingCoeff(kd);
    }
}

void SceneCloth::updateSimParams()
{
    double g = widget->getGravity();
    fGravity->setAcceleration(Vec3(0, -g, 0));

    updateSprings();

    for (Particle* p : system.getParticles()) {
        p->radius = widget->getParticleRadius();
    }

    showParticles = widget->showParticles();
}

void SceneCloth::freeAnchors()
{
    fixedParticle = std::vector<bool>(numParticles, false);
}

void SceneCloth::paint(const Camera& camera)
{
    QOpenGLFunctions* glFuncs = nullptr;
    glFuncs = QOpenGLContext::currentContext()->functions();

    shaderPhong->bind();
    shaderPhong->setUniformValue("normalSign", 1.0f);

    // camera matrices
    QMatrix4x4 camProj = camera.getPerspectiveMatrix();
    QMatrix4x4 camView = camera.getViewMatrix();
    shaderPhong->setUniformValue("ProjMatrix", camProj);
    shaderPhong->setUniformValue("ViewMatrix", camView);

    // lighting
    const int numLights = 1;
    const QVector3D lightPosWorld[numLights] = {QVector3D(80,80,80)};
    const QVector3D lightColor[numLights] = {QVector3D(1,1,1)};
    QVector3D lightPosCam[numLights];
    for (int i = 0; i < numLights; i++) {
        lightPosCam[i] = camView.map(lightPosWorld[i]);
    }
    shaderPhong->setUniformValue("numLights", numLights);
    shaderPhong->setUniformValueArray("lightPos", lightPosCam, numLights);
    shaderPhong->setUniformValueArray("lightColor", lightColor, numLights);

    // draw the particle spheres
    QMatrix4x4 modelMat;
    if (showParticles) {
        vaoSphereS->bind();
        shaderPhong->setUniformValue("matspec", 1.0f, 1.0f, 1.0f);
        shaderPhong->setUniformValue("matshin", 100.f);
        for (int i = 0; i < numParticles; i++) {
            const Particle* particle = system.getParticle(i);
            Vec3   p = particle->pos;
            Vec3   c = particle->color;
            if (fixedParticle[i])      c = Vec3(63/255.0, 72/255.0, 204/255.0);
            if (i == selectedParticle) c = Vec3(1.0,0.9,0);

            modelMat = QMatrix4x4();
            modelMat.translate(p[0], p[1], p[2]);
            modelMat.scale(particle->radius);
            shaderPhong->setUniformValue("ModelMatrix", modelMat);
            shaderPhong->setUniformValue("matdiff", GLfloat(c[0]), GLfloat(c[1]), GLfloat(c[2]));
            glFuncs->glDrawElements(GL_TRIANGLES, 3*numFacesSphereS, GL_UNSIGNED_INT, 0);
        }
    }

    // TODO: draw colliders and walls
    Vec3 c = Vec3(95/255.0, 85/255.0, 204/255.0);

    if(widget->collider_1())
    {
        Vec3 pos_ball = colliderBall.getCenter();

        vaoSphereL->bind();
        shaderPhong->setUniformValue("matspec", 1.0f, 1.0f, 1.0f);
        shaderPhong->setUniformValue("matshin", 50.f);
        shaderPhong->setUniformValue("matdiff", GLfloat(c[0]), GLfloat(c[1]), GLfloat(c[2]));

        modelMat = QMatrix4x4();
        modelMat.translate(pos_ball[0], pos_ball[1], pos_ball[2]);
        modelMat.scale(colliderBall.getRadius());

        shaderPhong->setUniformValue("ModelMatrix", modelMat);
        glFuncs->glDrawElements(GL_TRIANGLES, 3 * numFacesSphereL, GL_UNSIGNED_INT, 0);

        vaoSphereL->release();
    }

    //Cube
    if(widget->collider_2())
    {
        Vec3 pos_cube = colliderCube.getCenter();
        c = Vec3(200/255.0, 85/255.0, 20/255.0);

        vaoCube->bind();

        shaderPhong->setUniformValue("matdiff", GLfloat(c[0]), GLfloat(c[1]), GLfloat(c[2]));

        modelMat = QMatrix4x4();
        modelMat.translate(pos_cube[0], pos_cube[1], pos_cube[2]);
        Vec3 s = colliderCube.getSize();
        //modelMat.scale(s[0], s[1], s[2]);
        modelMat.scale( 0.5f * s[0], 0.5f * s[1], 0.5f * s[2]); //For the right scale

        shaderPhong->setUniformValue("ModelMatrix", modelMat);
        glFuncs->glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        vaoCube->release();
    }

    //Wall
    if(widget->collider_3())
    {
        //Vec3 pos_wall = colliderWall.planeN
        c = Vec3(255/255.0, 255/255.0, 255/255.0);
        //Vec3 pos_plane = colliderWall.getN() * colliderWall.getD();
        Vec3 pos_plane = colliderWall.getN() * (-colliderWall.getD() / colliderWall.getN().y());
        vaoPlane->bind();

        shaderPhong->setUniformValue("matdiff", GLfloat(c[0]), GLfloat(c[1]), GLfloat(c[2]));

        modelMat = QMatrix4x4();
        modelMat.translate(pos_plane[0], pos_plane[1], pos_plane[2]);

        modelMat.scale(100.0f, 1.0f, 100.0f);

        shaderPhong->setUniformValue("ModelMatrix", modelMat);
        glFuncs->glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);


        vaoPlane->release();
    }
    shaderPhong->release();


    // update cloth mesh VBO coords
    vboMesh->bind();
    float* pos = new float[3*numParticles];
    for (int i = 0; i < numParticles; i++) {
        pos[3*i  ] = system.getParticle(i)->pos.x();
        pos[3*i+1] = system.getParticle(i)->pos.y();
        pos[3*i+2] = system.getParticle(i)->pos.z();
    }
    void* bufptr = vboMesh->mapRange(0, 3*numParticles*sizeof(float),
                                     QOpenGLBuffer::RangeInvalidateBuffer | QOpenGLBuffer::RangeWrite);
    memcpy(bufptr, (void*)(pos), 3*numParticles*sizeof(float));
    vboMesh->unmap();
    vboMesh->release();
    delete[] pos;

    // draw mesh
    shaderCloth->bind();
    shaderCloth->setUniformValue("ProjMatrix", camProj);
    shaderCloth->setUniformValue("ViewMatrix", camView);
    shaderCloth->setUniformValue("NormalMatrix", camView.normalMatrix());
    shaderCloth->setUniformValue("matdiffFront", 0.7f, 0.0f, 0.0f);
    shaderCloth->setUniformValue("matspecFront", 1.0f, 1.0f, 1.0f);
    shaderCloth->setUniformValue("matshinFront", 100.0f);
    shaderCloth->setUniformValue("matdiffBack", 0.7f, 0.3f, 0.0f);
    shaderCloth->setUniformValue("matspecBack", 0.0f, 0.0f, 0.0f);
    shaderCloth->setUniformValue("matshinBack", 0.0f);
    shaderCloth->setUniformValue("numLights", numLights);
    shaderCloth->setUniformValueArray("lightPos", lightPosCam, numLights);
    shaderCloth->setUniformValueArray("lightColor", lightColor, numLights);
    vaoMesh->bind();
    glFuncs->glDrawElements(GL_TRIANGLES, numMeshIndices, GL_UNSIGNED_INT, 0);
    vaoMesh->release();
    shaderCloth->release();

    glutils::checkGLError();
}


void SceneCloth::update(double dt)
{
    // fixed particles: no velocity, no force acting
    for (int i = 0; i < numParticles; i++) {
        if (fixedParticle[i]) {
            Particle* p = system.getParticle(i);
            p->vel = Vec3(0,0,0);
            p->force = Vec3(0,0,0);
            p->pos = p->prevPos;
        }
    }

    // integration step
    Vecd ppos = system.getPositions();
    integrator.step(system, dt);
    system.setPreviousPositions(ppos);

    // user interaction
    if (selectedParticle >= 0) {
        Particle* p = system.getParticle(selectedParticle);
        // p->pos = ?; TODO: assign cursor world position (see code, it's already computed)
        p->pos = cursorWorldPos;
        p->vel = Vec3(0,0,0);

        // TODO: test and resolve for collisions during user movement
        Collision col;
        double k_elastic = 0.1;
        double k_friction = 0.2;
        if(colliderBall.testCollision(p, col) && widget->collider_1())
        {
            colliderBall.resolveCollision(p, col, k_elastic, k_friction);
        }
        k_elastic = 0.1;
        k_friction = 0.2;
        if(colliderCube.testCollision(p, col) && widget->collider_2())
        {
            colliderCube.resolveCollision(p, col, k_elastic, k_friction);
        }
        k_elastic = 0.9;
        k_friction = 0.9;
        if(colliderWall.testCollision(p, col) && widget->collider_3())
        {
            colliderWall.resolveCollision(p, col, k_elastic, k_friction);
        }

    }

    // TODO: relaxation
    // Provot relaxation
    const int numIterations = 3;
    for(int i = 0; i < numIterations; i++)
    {
        for(ForceSpring* f : springsStretch)
        {
            Particle* p1 = f->getParticle1();
            Particle* p2 = f->getParticle2();
            Vec3 delta = p2->pos - p1->pos;
            double dist = delta.norm();
            double L0 = f->getRestLength();

            if(dist > L0)
            {
                Vec3 correction = 0.5 * (dist - L0) * (delta / dist);
                if(!fixedParticle[p1->id]) p1->pos += correction;
                if(!fixedParticle[p2->id]) p2->pos -= correction;
            }
        }

        for(ForceSpring* f : springsShear)
        {
            Particle* p1 = f->getParticle1();
            Particle* p2 = f->getParticle2();
            Vec3 delta = p2->pos - p1->pos;
            double dist = delta.norm();
            double L0 = f->getRestLength();
            if(dist > L0)
            {
                Vec3 correction = 0.5 * (dist - L0) * (delta / dist);
                if(!fixedParticle[p1->id]) p1->pos += correction;
                if(!fixedParticle[p2->id]) p2->pos -= correction;
            }
        }

        for(ForceSpring* f : springsBend)
        {
            Particle* p1 = f->getParticle1();
            Particle* p2 = f->getParticle2();
            Vec3 delta = p2->pos - p1->pos;
            double dist = delta.norm();
            double L0 = f->getRestLength();
            if(dist > L0)
            {
                Vec3 correction = 0.5 * (dist - L0) * (delta / dist);
                if(!fixedParticle[p1->id]) p1->pos += correction;
                if(!fixedParticle[p2->id]) p2->pos -= correction;
            }
        }
    }

    // collisions
    for (Particle* p : system.getParticles()) {
        // TODO: test and resolve collisions
        Collision col;
        double k_elastic = 0.1;
        double k_friction = 0.2;
        if(colliderBall.testCollision(p, col) && widget->collider_1())
        {
            colliderBall.resolveCollision(p, col, k_elastic, k_friction);
        }
        k_elastic = 0.3;
        k_friction = 0.2;
        if(colliderCube.testCollision(p, col) && widget->collider_2())
        {
            colliderCube.resolveCollision(p, col, k_elastic, k_friction);
        }
        k_elastic = 0.9;
        k_friction = 0.9;
        if(colliderWall.testCollision(p, col) && widget->collider_3())
        {
            colliderWall.resolveCollision(p, col, k_elastic, k_friction);
        }
    }

    // needed after we have done collisions and relaxation, since spring forces depend on p and v
    system.updateForces();
}


void SceneCloth::mousePressed(const QMouseEvent* e, const Camera& cam)
{
    grabX = e->pos().x();
    grabY = e->pos().y();
    qDebug() << "Mouse pressed in SceneCloth at" << e->pos();

    if (!(e->modifiers() & Qt::ControlModifier)) {
        qDebug() << "Mouse pressed in SceneCloth2 at" << e->pos();
        Vec3 rayDir = cam.getRayDir(grabX, grabY);
        Vec3 origin = cam.getPos();

        selectedParticle = -1;
        //double dir2 = rayDir.dot(rayDir);
        double len = rayDir.norm();
        if(len < 1e-9)
        {
            return;
        }
        rayDir /= len;

        double minDist2 = 1e10;
        for (int i = 0; i < numParticles; i++) {
            // TODO: point-ray dist to check if we select one particle
            //p = p0 + lambda * r
            Particle* p = system.getParticle(i);
            double t = (p->pos - origin).dot(rayDir);// / dir2;
            if(t < 0.0)
            {
                continue;
            }
            Vec3 closeP = origin + rayDir * t;
            double dist2 = (p->pos - closeP).squaredNorm();

            if(dist2 < p->radius * p->radius)
            {
                if(dist2 < minDist2)
                {
                    minDist2 = dist2;
                    selectedParticle = i;
                }
            }
        }
        if (selectedParticle >= 0) {
            cursorWorldPos = system.getParticle(selectedParticle)->pos;
        }
    }
}

void SceneCloth::mouseMoved(const QMouseEvent* e, const Camera& cam)
{
    int dx = e->pos().x() - grabX;
    int dy = e->pos().y() - grabY;
    grabX = e->pos().x();
    grabY = e->pos().y();

    if (e->modifiers() & Qt::ControlModifier) {

    }
    else if (e->modifiers() & Qt::ShiftModifier) {

    }
    else {
        if (selectedParticle >= 0) {
            double d = -(system.getParticle(selectedParticle)->pos - cam.getPos()).dot(cam.zAxis());
            double dragStrength = 10;
            Vec3 disp = cam.worldSpaceDisplacement(dx, -dy, d) * 10;
            cursorWorldPos += disp;
        }
    }
}

void SceneCloth::mouseReleased(const QMouseEvent*, const Camera&)
{
    selectedParticle = -1;
}

void SceneCloth::keyPressed(const QKeyEvent* e, const Camera&)
{
    if (selectedParticle >= 0 && e->key() == Qt::Key_F) {
        fixedParticle[selectedParticle] = true;
        Particle* p = system.getParticle(selectedParticle);
        p->prevPos = p->pos;
        p->vel = Vec3(0,0,0);
        p->force = Vec3(0,0,0);
    }
}
