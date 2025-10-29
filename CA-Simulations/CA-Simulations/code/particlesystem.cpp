#include "particlesystem.h"

Vecd ParticleSystem::getState() const {
    Vecd state(this->getStateSize());
    for (unsigned int i = 0; i < particles.size(); i++) {
        state[Particle::PhaseDimension*i    ] = particles[i]->pos[0];
        state[Particle::PhaseDimension*i + 1] = particles[i]->pos[1];
        state[Particle::PhaseDimension*i + 2] = particles[i]->pos[2];
        state[Particle::PhaseDimension*i + 3] = particles[i]->vel[0];
        state[Particle::PhaseDimension*i + 4] = particles[i]->vel[1];
        state[Particle::PhaseDimension*i + 5] = particles[i]->vel[2];
    }
    return state;
}

Vecd ParticleSystem::getDerivative() const {
    Vecd deriv(this->getStateSize());
    for (unsigned int i = 0; i < particles.size(); i++) {
        deriv[Particle::PhaseDimension*i    ] = particles[i]->vel[0];
        deriv[Particle::PhaseDimension*i + 1] = particles[i]->vel[1];
        deriv[Particle::PhaseDimension*i + 2] = particles[i]->vel[2];
        deriv[Particle::PhaseDimension*i + 3] = particles[i]->force[0]/particles[i]->mass;
        deriv[Particle::PhaseDimension*i + 4] = particles[i]->force[1]/particles[i]->mass;
        deriv[Particle::PhaseDimension*i + 5] = particles[i]->force[2]/particles[i]->mass;
    }
    return deriv;
}

Vecd ParticleSystem::getSecondDerivative() const {
    Vecd deriv(this->getStateSize());
    for (unsigned int i = 0; i < particles.size(); i++) {
        deriv[Particle::PhaseDimension*i + 0] = particles[i]->force[0]/particles[i]->mass;
        deriv[Particle::PhaseDimension*i + 1] = particles[i]->force[1]/particles[i]->mass;
        deriv[Particle::PhaseDimension*i + 2] = particles[i]->force[2]/particles[i]->mass;
        deriv[Particle::PhaseDimension*i + 3] = 0;
        deriv[Particle::PhaseDimension*i + 4] = 0;
        deriv[Particle::PhaseDimension*i + 5] = 0;
    }
    return deriv;
}

void ParticleSystem::setState(const Vecd& state) {
    for (unsigned int i = 0; i < particles.size(); i++) {
        particles[i]->pos[0]  = state[Particle::PhaseDimension*i    ];
        particles[i]->pos[1]  = state[Particle::PhaseDimension*i + 1];
        particles[i]->pos[2]  = state[Particle::PhaseDimension*i + 2];
        particles[i]->vel[0]  = state[Particle::PhaseDimension*i + 3];
        particles[i]->vel[1]  = state[Particle::PhaseDimension*i + 4];
        particles[i]->vel[2]  = state[Particle::PhaseDimension*i + 5];
    }
}

void ParticleSystem::updateForces() {
    // clear force accumulators
    for (unsigned int i = 0; i < particles.size(); i++) {
        particles[i]->force = Vec3(0.0, 0.0, 0.0);
    }
    // apply forces
    for (unsigned int i = 0; i < forces.size(); i++) {
        forces[i]->apply();
    }
}

Vecd ParticleSystem::getPositions() const {
    Vecd res(3*this->getNumParticles());
    for (unsigned int i = 0; i < particles.size(); i++) {
        res[3*i  ] = particles[i]->pos[0];
        res[3*i+1] = particles[i]->pos[1];
        res[3*i+2] = particles[i]->pos[2];
    }
    return res;
}

Vecd ParticleSystem::getVelocities() const {
    Vecd res(3*this->getNumParticles());
    for (unsigned int i = 0; i < particles.size(); i++) {
        res[3*i  ] = particles[i]->vel[0];
        res[3*i+1] = particles[i]->vel[1];
        res[3*i+2] = particles[i]->vel[2];
    }
    return res;
}

Vecd ParticleSystem::getAccelerations() const {
    Vecd res(3*this->getNumParticles());
    for (unsigned int i = 0; i < particles.size(); i++) {
        res[3*i  ] = particles[i]->force[0]/particles[i]->mass;
        res[3*i+1] = particles[i]->force[1]/particles[i]->mass;
        res[3*i+2] = particles[i]->force[2]/particles[i]->mass;
    }
    return res;
}

Vecd ParticleSystem::getPreviousPositions() const {
    Vecd res(3*this->getNumParticles());
    for (unsigned int i = 0; i < particles.size(); i++) {
        res[3*i  ] = particles[i]->prevPos[0];
        res[3*i+1] = particles[i]->prevPos[1];
        res[3*i+2] = particles[i]->prevPos[2];
    }
    return res;
}

void ParticleSystem::setPositions(const Vecd& pos) {
    for (unsigned int i = 0; i < particles.size(); i++) {
        particles[i]->pos[0] = pos[3*i    ];
        particles[i]->pos[1] = pos[3*i + 1];
        particles[i]->pos[2] = pos[3*i + 2];
    }
}

void ParticleSystem::setVelocities(const Vecd& vel) {
    for (unsigned int i = 0; i < particles.size(); i++) {
        particles[i]->vel[0] = vel[3*i    ];
        particles[i]->vel[1] = vel[3*i + 1];
        particles[i]->vel[2] = vel[3*i + 2];
    }
}

void ParticleSystem::setPreviousPositions(const Vecd& ppos) {
    for (unsigned int i = 0; i < particles.size(); i++) {
        particles[i]->prevPos[0] = ppos[3*i    ];
        particles[i]->prevPos[1] = ppos[3*i + 1];
        particles[i]->prevPos[2] = ppos[3*i + 2];
    }
}

bool ParticleSystem::testParticleCollisionDiscrete(const Particle* p1, const Particle* p2, Collision& colInfo) const
{
    Vec3 pos_p1 = p1->pos;
    Vec3 pos_p2 = p2->pos;

    Vec3 dist = pos_p1 - pos_p2;
    double dist2 = dist.dot(dist);
    double mindist = p1->radius + p2->radius;

    if(dist2 >= mindist * mindist)
    {
        return false;
    }

    double dis = std::sqrt(dist2);
    Vec3 normal;
    if(dis > 1e-8)
    {
        normal = dist / dis;
    }
    else
    {
        normal = Vec3(1.0, 0.0, 0.0);
    }

    colInfo.normal = normal;
    colInfo.position = p1->pos + normal * p1->radius;
}

bool ParticleSystem::testParticleCollisionContinuouse(const Particle* p1, const Particle* p2, Collision& colInfo) const
{
    Vec3 v1 = p1->pos - p1->prevPos;
    Vec3 v2 = p2->pos - p2->prevPos;
    Vec3 diffVel = v1 - v2;

    Vec3 diffPos = p1->prevPos - p2->prevPos;
    double r = p1->radius + p2->radius;

    double a = diffVel.dot(diffVel);
    double b = 2.0 * diffPos.dot(diffVel);
    double c = diffPos.dot(diffPos) - r * r;

    double discriminant = b * b - 4.0 * a * c;
    if(discriminant < 0.0)
    {
        return false;
    }
    double sqrtD = std::sqrt(discriminant);
    double t1 = (-b - sqrtD) / (2.0 * a);
    double t2 = (-b + sqrtD) / (2.0 * a);

    double t = -1.0;
    if(t1 >= 0.0 && t1 <= 1.0)
    {
        t = t1;
    }
    else if (t2 >= 0.0 && t2 <= 1.0)
    {
        t = t2;
    }

    if(t < 0.0)
    {
        return false;
    }

    Vec3 p1_hit = p1->prevPos + t * v1;
    Vec3 p2_hit = p2->prevPos + t * v2;
    Vec3 delta = p2_hit - p1_hit;
    double dist = delta.norm();

    Vec3 normal;
    if(dist > 1e-8)
    {
        normal = delta / dist;
    }
    else
    {
        normal = Vec3(1.0, 0.0, 0.0);
    }

    colInfo.normal = normal;
    colInfo.position = p1_hit + normal * p1->radius;
}

void ParticleSystem::resolveParticleCollision(Particle* p1, Particle* p2, const Collision& col, double kElastic, double kFriction) const
{
    Vec3 v1 = p1->vel;
    Vec3 v2 = p2->vel;
    double m1 = p1->mass;
    double m2 = p2->mass;

    Vec3 n = col.normal.normalized();
    Vec3 diff_vel = v1 - v2;

    double vn = diff_vel.dot(n);

    if (vn > 0.0)
    {
        return;
    }

    double j = -(1.0 + kElastic) * vn / (1.0/m1 + 1.0/m2);
    Vec3 impulse = j * n;

    p1->vel += impulse / m1;
    p2->vel -= impulse / m2;

    Vec3 tangent = diff_vel - vn * n;
    double tLen = tangent.norm();
    if(tLen > 1e-8)
    {
        tangent /= tLen;
    }

    Vec3 frictionImpulse = -kFriction * j * tangent;
    p1->vel += frictionImpulse / m1;
    p2->vel -= frictionImpulse / m2;

    double corr = 0.5;
    Vec3 correction = corr * n; //penetration?
    p1->pos += correction;
    p2->pos -= correction;
}
