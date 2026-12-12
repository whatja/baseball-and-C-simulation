# baseball.c
#### Video Demo: https://youtu.be/eFbhYRi_M70
#### Description:
My project contains 3 files, baseball.c, baseball, and README.md. This file is README.md
baseball.c is the source code, and baseball is the compiled code.

My Explanation of My Project is as Follows:

My project is a simulation of a baseball being thrown. The user enters an initial speed (in mph) and the program returns the speed of the ball by the time it hits the ground, and the distance
the ball traveled. The program utilizes principles from fluid dynamics, differential equations, and integral calculus. With any simulation some assumptions must made, and this program is no
exception. These assumptions will result in differing outcomes between the program and real-world tests.

Some assumptions that are not taken into account in this program are the material properties of the baseball and the lack of spinning from the baseball. The stitching and leather of the baseball
do have an effect on the aerodynamics. This program basically assumes the "baseball" is a smooth, spherical object. Spinning also effects an actual baseball, making it travel further than it
otherwise would.

This program fundamentally solves a fluid dynamics problem. For an object submerged in a fluid, in this case a baseball submberged in air, the drag force on a submerged object is defined as:
F/A = Cd * p * V^2 / 2
Where:
F = Drag force
Cd = Drag coefficient
A = Cross sectional area of object
p = Density of the fluid
V = Velocity of the object (relative to fluid)

Since force is equal to mass(m) * acceleration(dV/dt) (in differential nomenclature, acceleration can be written as dV/dt), the relationship between the
acceleration (drag) and velocity can be written as: dV/dt = - A * Cd * p * V^2 / (2 * m). (The " - " indicates that the velocity will be decreasing)

Since the change in the velocity is a function of the velocity, this is a differential equation. This equation as written can actually be solved analytically, but that makes a single assumption.
That assumption is that the drag coefficient, Cd, is constant. From a mathematical standpoint, this is true. However, it is not entirely accurate. The drag coefficient actually changes depending
on the speed of the object. My program takes this detail into account. Empirical relationships between the drag coefficient and a quantity called the Reynolds number (Re) exist. My program
utilizes this relationship to determine the drag coefficient. The relationship depends on the shape of the object, and for my program, I chose to use the relationship for that of a "smooth sphere",
as that is what most resembles a baseball.

The Reynolds number for a particle is defined as:
Re = Dp * p * V / mu
Where:
Re = Reynolds number
Dp = Particle diameter
p = Density of the fluid
V = Velocity of the object (relative to fluid)
mu = Viscosity of the fluid

For constants other than Cd, (density, viscosity, etc) appropriate values were chosen that reflect real world conditions.

The total time for which the ball flies is determined by assuming that there is negligible resistance in the y-direction, and so the time it takes for the ball to hit the ground is constant.
In physics, one learns that movement in the horizontal direction is independent of movement in the y direction, and vice-versa. That is what allows for this assumption.
The "free-fall" time is determined by assuming the average shoulder height for the baseball "thrower", and then calculating how long it will take for the ball to reach the ground from a simple drop.

To solve the differential equation, my program uses a numerical technique called Euler's method. For a given time interval, the program will determine what the current velocity is, and
determine the appropriate Reynolds number for that speed. I chose to use a time interval of 1/10000th of a second as it was 3 orders of magnitude smaller than the timescale this simulation
is solving for. Generally, the smaller the interval the more accurate the calculation. The change in velocity can then be applied to the old velocity, creating a new velocity.
This is applied several thousand times until the ball "hits" the ground.

In order to solve a differential equation, one must have an "Initial Condition" - This is what the user provides!

For all the constants, (density of air, viscosity, etc) appropriate values were chosen that represent real world conditions.

Once the velocity at every time interval has been determined, the distance traveled by the ball is determined by integrating the velocity curve with respect to time.
This program uses the trapezoidal method to integrate. The result from the integration is total distance traveled by the ball.






