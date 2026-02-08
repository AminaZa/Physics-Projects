#include "physics.h"
#include <cmath>

void DoublePendulum::update(double dt)
{
double w1_1= (-G*(2*m1+m2)*sin(theta1)-m2*G*sin(theta1-2*theta2)-2*sin(theta1-theta2)*m2*(w2*w2*L2+w1*w1*L1*cos(theta1-theta2)))/(L1*(2*m1+m2-m2*cos(2*theta1-2*theta2)));

double w2_1 = (2*sin(theta1-theta2)*(w1*w1*L1*(m1+m2)+G*(m1+m2)*cos(theta1)+w2*w2*L2*m2*cos(theta1-theta2)))/(L2*(2*m1+m2-m2*cos(2*theta1-2*theta2)));


w1+=w1_1 *dt;
w2+=w2_1 *dt;


theta1 += w1*dt;
theta2 += w2*dt;

}

