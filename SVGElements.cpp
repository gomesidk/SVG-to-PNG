#include "SVGElements.hpp"
#include <iostream>
using namespace std;
#include <vector> 
#include "Point.hpp"

namespace svg
{
    // These must be defined!
    SVGElement::SVGElement() {}
    SVGElement::~SVGElement() {}

    // Ellipse (initial code provided)
    Ellipse::Ellipse(const Color &fill,
                     const Point &center,
                     const Point &radius)
        : fill(fill), center(center), radius(radius)
    {
    }
    void Ellipse::draw(PNGImage &img) const
    {
        img.draw_ellipse(center, radius, fill);
    }
    // @todo provide the implementation of SVGElement derived classes
    // HERE -->

    Circle::Circle(const Color &fill,
                        const Point &center,
                        const int &radius)
            : Ellipse(fill, center, {radius, radius})
        {
        }

    Polyline::Polyline(const color &stroke, const std::vector<Point> &points) {
        for (size_t i = 0; i < (points.size() - 1); i++) {
            img.draw_line(points[i], points[i + 1], stroke);
        }
    }

    Polygon::Polygon(const Color &fill, const std::vector<Point> &points)
        : fill(fill), points(points)
    {
    }

    void Polygon::draw(PNGImage &img) const
    {
        img.draw_polygon(points, fill);
    }

    Rectangle::Rectangle(const Color &stroke, const int &xPosition, const int &yPosition, const int &width, const int &height)
        : Polygon(stroke, std::vector<Point>{
        {xPosition, yPosition},
        {xPosition + width - 1, yPosition},
        {xPosition + width - 1, yPosition + height - 1},
        {xPosition, yPosition + height - 1}
    
    })
    {
    }


    Line::Line(const Point &start, const Point &end, const Color &stroke)
        : start(start), end(end), stroke(stroke)
    {
    }

    void Line::draw(PNGImage &img) const
    {
        img.draw_line(start, end, stroke);
    }

    }
