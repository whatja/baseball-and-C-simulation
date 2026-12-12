#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
float height =1.7; // meters (Approximating shoulder height of a baseball player)
float rho = 1.15; // kg/m^3 (Density of Air)
float mu = 0.000018; // Pa*s (Viscosity of Air)
float Dp = 0.075; // m (Diameter of a baseball)
float m = 0.145; // kg (Mass of a baseball)
float g = 9.8; //m/s^2 (Gravity)
float increment = 0.0001; // seconds, step interval 1/10000th of a second
float Cd;
float Re;
float k;
float dvdt;
float new_v;
float total_d;

// Function prototype
float drag_coefficient(float V);

int main(int argc, char* argv[])
{
    float init_speed = strtof(argv[1], NULL);

    // Ensure correct input is entered
    if (argc < 2 || init_speed < 10 || init_speed > 110)
    {
        printf("Usage: Enter an inital speed between 10 and 110 MPH\n");
        return 1;
    }

    // Time it takes for ball to hit the ground
    float t = sqrtf(2 * height / g);

    // Cross sectional area of baseball
    float A = 3.14159 * powf(Dp, 2) / 4;

    // Create an array to store velocity calculations
    int v_len = t / increment; // Period for calculations are 1 ten-thousandth of a second.
    float velocities[v_len];

    // Set first velocity equal to given speed - (meters/second)
    velocities[0] = init_speed * 1603.344 / 3600;

    // Employ Eulers Method to calculate the velocity
    for (int i = 0; i < v_len; i++)
    {
        // Determine the drag coefficient "Cd"
        Cd = drag_coefficient(velocities[i]);

        // Calculate dv/dt
        k = A * rho * Cd / 2 / m;
        dvdt = k * powf(velocities[i], 2);

        // Cacluate current velocity
        new_v = velocities[i] - dvdt * increment;
        velocities[i + 1] = new_v;
    }

    // Integrate velocities wrt time using trapezoidal method
    for (int i = 0; i < v_len - 1; i++)
    {
        total_d = total_d + 0.5 * increment * (velocities[i] + velocities[i + 1]);
    }

    // Print the original speed and final speed (in miles per hour)
    float final_speed = velocities[v_len] * 3600 / 1603.344;
    printf("Initial Speed: %.2f mph\nFinal Speed: %.2f mph\n", init_speed, final_speed);

    // Convert total distance to feet and print result
    float distance = total_d / 0.3048;
    printf("The total distance traveled is %.2f feet.\n", distance);
}

// Calculate the drag coefficient
float drag_coefficient(float V)
{
    Re = Dp * rho * V / mu;

    if (Re < 0.3)
    {
        Cd = 24 / Re;
    }
    else if (Re >= 0.3 && Re < 1000)
    {
        Cd = 24 / Re * (1 + 0.14 * (powf(Re, 0.7)));
    }
    else if (Re >= 1000 && Re < 10000)
    {
        Cd = 0.4;
    }
    else if (Re >= 10000 && Re < 200000)
    {
        Cd = 0.49;
    }
    else
    {
        Cd = 0.1;
    }
    return Cd;
}