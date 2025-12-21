#ifndef ROBOT_H
#define ROBOT_H
#include <vector>

class Robot
{
    private:
        Robot* parent;
        std::vector<Robot*> children;

        int x,y;
        double koszt;
        double heurestyka;
        double pelen_koszt;

    public:
        Robot(int x=0, int y=0, double koszt=0, double heurestyka=0);
        ~Robot();
        Robot* getParent() const;
        const std::vector<Robot*>& getChildren() const;
        int getX() const;
        int getY() const;
        double getKoszt() const;
        double getHeurestyka() const;
        double getPelenKoszt() const;
        void setX(int val);
        void setY(int val);
        void setKoszt(double val);
        void setHeurestyka(double val);
        void updatePelenKoszt();
        void addChild(Robot* child);
};

#endif
