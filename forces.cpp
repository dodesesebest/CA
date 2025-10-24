#include "forces.h"

void ForceConstAcceleration::apply() {
    for (Particle* p : particles) {
        // TODO
        Vec3 force = p->mass * acceleration;
        p->force += force;
    }
}

void ForceDrag::apply() {
    for (Particle* p : particles)
    {
        Vec3 force_stokes = p->vel * -klinear;
        Vec3 force_newton = p->vel * -kquadratic * p->vel.norm(); //norm(p->vel)
        p->force += force_stokes + force_newton;
    }
}

void ForceSpring::apply() {
    if(particles.size() < 2) return;
    Particle* p1 = getParticle1();
    Particle* p2 = getParticle2();

    // TODO
    /*
    double L = 0;   // resting length
    double ks = 0;  // spring coeff
    double kd = 0;  // damping coeff
     */
    Vec3 d = p2->pos - p1->pos;
    double dist = d.norm(); // ||P2 - P1||
    double eps = 1e-8;
    if (dist < eps) return;
    Vec3 dir = d / dist;
    Vec3 v_dif = p2->vel - p1->vel;
    double v_rel = v_dif.dot(dir); //relativ
    Vec3 f1 = ks * (dist - L) * dir + kd * v_rel * dir; //*dir? // + oder - kd?
    p1->force += f1;
    p2->force -= f1;
}

void ForceGravitation::apply() {
    for (size_t i = 0; i < particles.size(); i++)
    {
        Particle* p1 = particles[i];
        for (size_t j = i + 1; j < particles.size(); j++)
        {
            /*if(p1 == p2)
            {
                continue;
            }*/
            Particle* p2 = particles[j];
            Vec3 d = p1->pos - p2->pos;
            double dist = d.norm(); // ||P2 - P1||
            Vec3 dir = d / dist;
            double dist_2 = dist * dist;
            if(dist < 1e-8) continue;

            double F = G * p1->mass * p2->mass / dist_2; // * dist);
            //double exponent = exp(-sm_a * dist_2 / (sm_b * sm_b));
            //double smooth = (1.0 / dist) * (2 / (1.0 + exponent) - 1);
            double exponent = exp(-sm_a * dist_2 / (sm_b * sm_b));
            double smooth = 1.0 - 1.0 / (1.0 + exponent);
            F *= smooth;
            Vec3 F_total = F * dir; //d * F / dist;
            p1->force += F_total;
            p2->force -= F_total;
            //p1->force += F;
            //improvement: Apply on both at the same time? Did that
        }
    }
}
