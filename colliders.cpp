#include "colliders.h"
#include <cmath>


/*
 * Generic function for collision response from contact plane
 */
void Collider::resolveCollision(Particle* p, const Collision& col, double kElastic, double kFriction) const
{
    // TODO
    //h = col.normal * p->pos + col.
    //try
    const double eps = 1e-4;
    p->pos = col.position + col.normal * (p->radius + eps);
    //
    //p->pos = col.position;
    Vec3 v = p->vel;
    double vn = v.dot(col.normal);
    Vec3 vN = vn * col.normal;
    Vec3 vT = v - vN;
    p->vel = -kElastic * vN + (1 - kFriction) * vT;
}



/*
 * Plane
 */
bool ColliderPlane::isInside(const Particle* p) const
{
    // TODO
    //𝐧 · 𝐱 +𝑑 = 0
    if(((planeN.dot(p->pos)) + planeD) > 0)
    {
        return false;
    }
    return true;
}


bool ColliderPlane::testCollision(const Particle* p, Collision& colInfo) const
{
    // TODO
    //ParticleSystem*
    Vec3 prevPos = p->prevPos;
    double f0 = planeN.dot(prevPos) + planeD;
    double f1 = planeN.dot(p->pos) + planeD;
    double f = f0*f1;
    if(f > 0)
    {
        return false;
    }

    double t = f0 / (f0 - f1);
    colInfo.position = p->prevPos + t * (p->pos - p->prevPos);
    colInfo.normal = planeN.normalized();
    return true;
}



/*
 * Sphere
 */
bool ColliderSphere::isInside(const Particle* p) const
{
    // TODO
    Vec3 diff = p->pos - center;
    double dist2 = diff.squaredNorm();
    double r2 = radius * radius;
    if(dist2 < r2)
    {
        return true;
    }
    return false;
}


bool ColliderSphere::testCollision(const Particle* p, Collision& colInfo) const
{
    // TODO
    Vec3 p0 = p->prevPos;
    Vec3 p1 = p->pos;
    Vec3 d = p1 - p0;
    Vec3 diff = p0 - center;

    double a = d.dot(d);
    double b = 2.0 * d.dot(diff);
    double c = diff.dot(diff) - radius * radius;

    double disc = b*b - 4*a*c;
    if(disc < 0)
    {
        return false;
    }

    double sqrtDisc = std::sqrt(disc);
    double lambda1 = (-b - sqrtDisc) / (2*a);
    double lambda2 = (-b + sqrtDisc) / (2*a);
    double lambda = -1;

    if(lambda1 >= 0 && lambda1 <= 1)
    {
        lambda = lambda1;
    }
    else if(lambda2 >= 0 && lambda2 <= 1)
    {
        lambda = lambda2;
    }

    if(lambda < 0)
    {
        return false;
    }

    Vec3 collisionPoint = p0 + lambda * d;
    colInfo.position = collisionPoint;
    colInfo.normal = (collisionPoint - center).normalized();

    return true;
}



/*
 * AABB
 */
bool ColliderAABB::isInside(const Particle* p) const
{
    // TODO
    if(p->pos[0] >= bmin[0] && p->pos[1] >= bmin[1] && p->pos[2] >= bmin[2] &&
        p->pos[0] <= bmax[0] && p->pos[1] <= bmax[1] && p->pos[2] <= bmax[2])
    {
        return true;
    }
    return false;
}


bool ColliderAABB::testCollision(const Particle* p, Collision& colInfo) const
{
    // TODO
    Vec3 p0 = p->prevPos;
    Vec3 p1 = p->pos;
    Vec3 d = p1 - p0;

    double tmin = 0.0;
    double tmax = 1.0;

    for (int i = 0; i < 3; ++i)
    {
        if (std::abs(d[i]) < 1e-8)
        {
            if(p0[i] < bmin[i] || p0[i] > bmax[i])
            {
                return false;
            }
        }
        else
        {
            double t1 = (bmin[i] - p0[i]) / d[i];
            double t2 = (bmax[i] - p0[i]) / d[i];
            if (t1 > t2) std::swap(t1, t2);
            tmin = std::max(tmin, t1);
            tmax = std::min(tmax, t2);

            if(tmin > tmax)
            {
                return false;
            }
        }
    }

    colInfo.position = p0 + tmin * d;

    Vec3 hitPoint = colInfo.position;
    Vec3 eps(1e-6, 1e-6, 1e-6);
    Vec3 normal(0, 0, 0);

    for (int i = 0; i < 3; ++i)
    {
        if(std::abs(hitPoint[i] - bmin[i]) < eps[i])
        {
            normal[i] = -1;
        }
        else if(std::abs(hitPoint[i] - bmax[i]) < eps[i])
        {
            normal[i] = 1;
        }
    }
    colInfo.normal = normal.normalized();

    return true;
}
