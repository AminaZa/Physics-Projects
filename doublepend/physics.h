//declarations, strucsts, constants,
#ifndef PHYSICS_H
#define PHYSICS_H
#include <vector>
#include <utility>
#include <cmath>
using namespace std;

struct DoublePendulum
{
double theta1,theta2;
double w1,w2;
double dt=0.01;
double L1,L2;
const double G = 9.81;
double m1,m2;

std::vector<std::pair<double,double>>trail;

void update(double dt);
};




#endif 
