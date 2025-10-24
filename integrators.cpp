#include "integrators.h"


void IntegratorEuler::step(ParticleSystem &system, double dt) {
    double t0 = system.getTime();
    Vecd x0 = system.getState();
    Vecd dx = system.getDerivative();
    Vecd x1 = x0 + dt*dx;
    system.setState(x1);
    system.setTime(t0+dt);
    system.updateForces();
}


void IntegratorSymplecticEuler::step(ParticleSystem &system, double dt) {
    double t0 = system.getTime();
    Vecd x0 = system.getState();
    Vecd v0 = system.getVelocities();
    system.updateForces();

    Vecd dv = system.getAccelerations();
    Vecd v1 = v0 + dt * dv;
    Vecd p1 = system.getPositions() + dt * v1;

    system.setVelocities(v1);
    system.setPositions(p1);
    system.setTime(t0 + dt);
    system.updateForces();
}


void IntegratorMidpoint::step(ParticleSystem &system, double dt) {
    // TODO
    // Euler
    double t0 = system.getTime();
    Vecd x0 = system.getState();
    Vecd dx = system.getDerivative();
    //Vecd dx2 = system.getSecondDerivative();
    //Vecd x1 = x0 + dt*dx;
    //Vecd x2 = x1 + dt*dx/2;
    //
    //system.setState(x2);
    //system.setTime(t0+dt);
    //system.updateForces();


    Vecd x_half = x0 + 0.5 * dt * dx;
    system.setState(x_half);
    system.updateForces();
    Vecd dx_half = system.getDerivative();
    Vecd x1 = x0 + dt * dx_half;

    system.setState(x1);
    system.setTime(t0 + dt);
    system.updateForces();
}


void IntegratorRK2::step(ParticleSystem &system, double dt) {
    double t0 = system.getTime();
    Vecd x0 = system.getState();
    Vecd k1 = system.getDerivative();

    Vecd x_temp = x0 + dt * k1;
    system.setState(x_temp);
    system.updateForces();
    Vecd k2 = system.getDerivative();
    Vecd x1 = x0 + (dt / 2.0) * (k1 + k2);

    system.setState(x1);
    system.setTime(t0 + dt);
    system.updateForces();
}


void IntegratorRK4::step(ParticleSystem &system, double dt) {
    double t0 = system.getTime();
    Vecd x0 = system.getState();
    Vecd k1 = system.getDerivative();

    Vecd x_temp = x0 + (dt / 2.0) * k1;
    system.setState(x_temp);
    system.updateForces();
    Vecd k2 = system.getDerivative();

    x_temp = x0 + (dt / 2.0) * k2;
    system.setState(x_temp);
    system.updateForces();
    Vecd k3 = system.getDerivative();

    x_temp = x0 + dt * k3;
    system.setState(x_temp);
    system.updateForces();
    Vecd k4 = system.getDerivative();
    Vecd x1 = x0 + (dt / 6.0) * (k1 + 2.0 * k2 + 2.0 * k3 + k4);

    system.setState(x1);
    system.setTime(t0 + dt);
    system.updateForces();
}

#include <iostream>

void IntegratorVerlet::step(ParticleSystem &system, double dt) {
    double t0 = system.getTime();
    //Vecd x0 = system.getState();
    Vecd x0 = system.getPositions();
    Vecd x_prev = system.getPreviousPositions();


    if(x_prev.size() != x0.size())
    {
        Vecd v0 = system.getVelocities();
        x_prev = x0 - v0 * dt;
       // x_prev = x0;
        system.setPreviousPositions(x_prev);
    }
    system.updateForces();
    Vecd a0 = system.getAccelerations();
    double k = 0.99;
    Vecd x1 = x0 + k * (x0 - x_prev) + a0 * (dt * dt);
    system.setPreviousPositions(x0);
    system.setPositions(x1);
    system.setTime(t0 + dt);

    Vecd v = (x1 - x_prev) / dt;
    system.setVelocities(v);
    system.updateForces();
}

void IntegratorImplicitEuler::step(ParticleSystem &system, double dt) {
    double t0 = system.getTime();
    Vecd x0 = system.getState();
    Vecd dx = system.getDerivative();
    Vecd x1 = x0 + dt*dx;

    const int maxIter = 5;
    const double tol = 1e-6;

    for(int i = 0; i < maxIter; i++)
    {
        system.setState(x1);
        system.updateForces();
        Vecd f_new = system.getDerivative();
        Vecd x_next = x1;
        for (int j = 0; j < x_next.size(); j++)
        {
            x_next[j] = x0[j] + dt * f_new[j];
        }
        double err = 0.0;
        for(int j = 0; j < x_next.size(); j++)
        {
            err += std::abs(x_next[j] - x1[j]);
        }
        x1 = x_next;
        if (err < tol) break;
    }

    system.setState(x1);
    system.setTime(t0+dt);
    system.updateForces();
}
