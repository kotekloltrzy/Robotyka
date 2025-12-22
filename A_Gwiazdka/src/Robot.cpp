#include "Robot.h"

Robot::Robot(int x, int y, double koszt, double heurestyka)
    : parent(nullptr), x(x), y(y), koszt(koszt), heurestyka(heurestyka)
    {
        pelen_koszt = koszt + heurestyka;
    }

Robot::~Robot(){
    for(Robot* child: children){
        delete child;
    }
}

Robot* Robot::getParent() const{
    return parent;
}

const std::vector<Robot*>& Robot::getChildren() const {
    return children;
}

int Robot::getX() const { return x; }
int Robot::getY() const { return y; }
double Robot::getKoszt() const { return koszt; }
double Robot::getHeurestyka() const { return heurestyka; }
double Robot::getPelenKoszt() const { return pelen_koszt; }

void Robot::setX(int val) { x = val; }
void Robot::setY(int val) { y = val; }
void Robot::setKoszt(double val) {
    koszt = val;
    updatePelenKoszt();
}
void Robot::setHeurestyka(double val) {
    heurestyka = val;
    updatePelenKoszt();
}
void Robot::updatePelenKoszt(){
    pelen_koszt = koszt + heurestyka;
}

void Robot::addChild(Robot* child) {
    child->parent = this;
    children.push_back(child);
}
