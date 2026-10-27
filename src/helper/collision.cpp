#include "collision.h"

#include <vector>
#include <cmath>
#include <algorithm>
#include <cfloat>

std::vector<sf::Vector2f> getPointsOfHitbox(const sf::ConvexShape& s){
    std::vector<sf::Vector2f> v;
    for(int i=0;i<s.getPointCount();i++){
        v.push_back(s.getTransform().transformPoint(s.getPoint(i)));
    }
    return v;
}

bool checkCollision(const sf::ConvexShape& s1, const sf::ConvexShape& s2){
    std::vector<sf::Vector2f> a = getPointsOfHitbox(s1);
    std::vector<sf::Vector2f> b = getPointsOfHitbox(s2);

    for (int shape = 0; shape < 2; shape++)
    {
        const std::vector<sf::Vector2f>& polygon =
            (shape == 0) ? a : b;

        for (size_t i = 0; i < polygon.size(); i++)
        {
            sf::Vector2f p1 = polygon[i];
            sf::Vector2f p2 =
                polygon[(i + 1) % polygon.size()];

            // Edge
            sf::Vector2f edge = p2 - p1;

            // Perpendicular axis
            sf::Vector2f axis(-edge.y, edge.x);

            // Normalize axis
            float length =
                std::sqrt(axis.x * axis.x +
                          axis.y * axis.y);

            axis /= length;

            // Project both polygons
            float minA =  FLT_MAX;
            float maxA = -FLT_MAX;

            for (auto point : a)
            {
                float projection =
                    point.x * axis.x +
                    point.y * axis.y;

                minA = std::min(minA, projection);
                maxA = std::max(maxA, projection);
            }

            float minB =  FLT_MAX;
            float maxB = -FLT_MAX;

            for (auto point : b)
            {
                float projection =
                    point.x * axis.x +
                    point.y * axis.y;

                minB = std::min(minB, projection);
                maxB = std::max(maxB, projection);
            }

            // No overlap?
            if (maxA < minB || maxB < minA)
                return false;
        }
    }

    return true;
}

void makeIntoBox(sf::Vector2f size, sf::ConvexShape& shape){
    shape.setPointCount(4);
    shape.setPoint(0,{0,0});
    shape.setPoint(1,{size.x,0});
    shape.setPoint(2,{size.x,size.y});
    shape.setPoint(3,{0,size.y});
}