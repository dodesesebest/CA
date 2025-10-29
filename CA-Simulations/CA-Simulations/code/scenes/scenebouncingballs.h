#ifndef SCENEBOUNCINGBALLS_H
#define SCENEBOUNCINGBALLS_H

#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include "scene.h"
#include "widgetbouncingballs.h"
#include "particlesystem.h"
#include "integrators.h"
#include "colliders.h"

class SceneBouncingBalls : public Scene
{
    Q_OBJECT

public:
    SceneBouncingBalls();
    virtual ~SceneBouncingBalls();

    virtual void initialize();
    virtual void reset();
    virtual void update(double dt);
    virtual void paint(const Camera& cam);

    virtual void getSceneBounds(Vec3& bmin, Vec3& bmax) {
        bmin = Vec3(-10,  -10, -30);
        bmax = Vec3( 200, 150,  30);
    }
    virtual unsigned int getNumParticles() { return 3; }

    virtual QWidget* sceneUI() { return widget; }

protected:
    void updateTrajectoryCoordsBuffer(const std::list<Vec3>& trajectory, bool sameZ);

protected:
    WidgetBouncingBalls* widget = nullptr;

    QOpenGLShaderProgram* shaderPhong = nullptr;
    QOpenGLShaderProgram* shaderLines = nullptr;
    QOpenGLVertexArrayObject* vaoSphere = nullptr;
    QOpenGLVertexArrayObject* vaoFloor = nullptr;
    QOpenGLVertexArrayObject* vaoCube = nullptr;
    QOpenGLVertexArrayObject* vaoTrajectory = nullptr;
    QOpenGLVertexArrayObject* vaoPlane1    = nullptr;
    QOpenGLVertexArrayObject* vaoPlane2    = nullptr;
    QOpenGLBuffer* vboTrajectoryPoints = nullptr;
    unsigned int numSphereFaces = 0;
    const unsigned int MAX_TRAJ_POINTS = 1000;

    Integrator* integrator;
    ParticleSystem systemBouncingBalls;
    ForceConstAcceleration *fGravity = nullptr;
    ForceDrag *fDrag = nullptr;;

    std::list<Vec3> trajectoryBoundingBalls;

    double time = 0;
    double gravityAccel;
    double shotHeight, shotAngle, shotSpeed;
    double k_elastic, k_friction;


    ColliderPlane colliderWall1;
    ColliderPlane colliderWall2;
};
#endif // SCENEBOUNCINGBALLS_H
