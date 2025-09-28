
#include <iostream>
#include "SVGElements.hpp"
#include "external/tinyxml2/tinyxml2.h"
#include <sstream>

using namespace std;
using namespace tinyxml2;

namespace svg
{


    Point CreatePoint(string& stringPoint){

            Point point;

            std::istringstream iss(stringPoint);
            char comma = ','; 
            iss >> point.x >> comma >> point.y; 
            return point;

    }


    void readSVG(const string& svg_file, Point& dimensions, vector<SVGElement *>& svg_elements)
    {
        XMLDocument doc;
        XMLError r = doc.LoadFile(svg_file.c_str());
        if (r != XML_SUCCESS)
        {
            throw runtime_error("Unable to load " + svg_file);
        }

        XMLElement* xml_elem = doc.RootElement();
        vector<SVGElement*> shapes;

        dimensions.x = xml_elem->IntAttribute("width");
        dimensions.y = xml_elem->IntAttribute("height");

        //tinyxml2::XMLElement* firstElement = xml_elem -> FirstChildElement();

      for (XMLElement *row = xml_elem->FirstChildElement(); row != nullptr; row = row->NextSiblingElement())
    {
            tinyxml2::XMLElement *col = row->FirstChildElement();
   
            if (strcmp(row->Name(), "g") == 0)
            {
                while (col != NULL) {
                    

                    if(strcmp(row->Name(), "rect") == 0){
                        int xPostion = (row->IntAttribute("x"));
                        int yPosition = (row->IntAttribute("y"));
                        int width = (row->IntAttribute("width"));
                        int height = (row->IntAttribute("height"));

                        const char* strokeChar = row->Attribute("stroke");
                        Color stroke = parse_color(strokeChar);

                        Rectangle* rectangle = new Rectangle(stroke, xPostion, yPosition, width, height);
                        svg_elements.push_back(rectangle);
                    }
                    else if(strcmp(row->Name(), "polygon") == 0){
                        const string pointsAttribute = row->Attribute("points");
                        istringstream iss(pointsAttribute);
                        string token;
                        vector<Point> points;
                        while ( iss >> token){

                            points.push_back(CreatePoint(token));
                
                        }
                        const char* strokeChar = row->Attribute("stroke");
                        Color stroke = parse_color(strokeChar);
                        Polygon* polygon = new Polygon(stroke, points);

            
                        svg_elements.push_back(polygon);


                    }
                    else if(strcmp(row->Name(), "line") == 0){
                        Point start, end;
                        start.x=row->IntAttribute("x1");
                        start.y=row->IntAttribute("y1");
                        end.x=row->IntAttribute("x2");
                        end.y=row->IntAttribute("y2");
                        const char* strokeChar = row->Attribute("stroke");
                        Color stroke = parse_color(strokeChar);
                        Line* line = new Line(start, end, stroke);

                        svg_elements.push_back(line);
                    
                    }
                    else if(strcmp(row->Name(), "circle") == 0){
                        

                    }
                    else if(strcmp(row->Name(), "ellipse") == 0){
                    
                        Point center, radius;
                        center.x=row->IntAttribute("cx");
                        center.y=row->IntAttribute("cy");
                        radius.x=row->IntAttribute("rx");
                        radius.y=row->IntAttribute("ry");
                        const char* fillChar = row->Attribute("fill");
                        Color fill = parse_color(fillChar);
                        Ellipse* ellipse = new Ellipse(fill, center, radius);

                        svg_elements.push_back(ellipse);
                    
                    }
                    else if(strcmp(row->Name(), "polyline") == 0){
                        
                        
                    }



                    col = col->NextSiblingElement();
                }

            }
            
            if(strcmp(row->Name(), "rect") == 0){
                        int xPostion = (row->IntAttribute("x"));
                        int yPosition = (row->IntAttribute("y"));
                        int width = (row->IntAttribute("width"));
                        int height = (row->IntAttribute("height"));

                        const char* fillChar = row->Attribute("fill");
                        Color fill = parse_color(fillChar);
                        Rectangle* rectangle = new Rectangle(fill, xPostion, yPosition, width, height);
                        svg_elements.push_back(rectangle);

            }
            else if(strcmp(row->Name(), "polygon") == 0){
                const string pointsAttribute = row->Attribute("points");
                istringstream iss(pointsAttribute);
                string token;
                vector<Point> points;
                while ( iss >> token){

                    points.push_back(CreatePoint(token));
                    
        
                }
                const char* fillChar = row->Attribute("fill");
                Color fill = parse_color(fillChar);
                Polygon* polygon = new Polygon(fill, points);

    
                svg_elements.push_back(polygon);

            }
            else if(strcmp(row->Name(), "line") == 0){
              
                 Point start, end;
                        start.x=row->IntAttribute("x1");
                        start.y=row->IntAttribute("y1");
                        end.x=row->IntAttribute("x2");
                        end.y=row->IntAttribute("y2");
                        const char* strokeChar = row->Attribute("stroke");
                        Color stroke = parse_color(strokeChar);
                        Line* line = new Line(start, end, stroke);

                        svg_elements.push_back(line);
            }
            else if(strcmp(row->Name(), "circle") == 0){
                Point center;
                int radius;
                center.x = row->IntAttribute("cx");
                center.y = row->IntAttribute("cy");
                radius = row->IntAttribute("r");
                const char* Fillchar = row->Attribute("fill");
                Color fill = parse_color(Fillchar);
                Circle* circle = new Circle(fill, center, radius);


                 svg_elements.push_back(circle);
            }
            else if(strcmp(row->Name(), "ellipse") == 0){
               
                Point center, radius;
                        center.x=row->IntAttribute("cx");
                        center.y=row->IntAttribute("cy");
                        radius.x=row->IntAttribute("rx");
                        radius.y=row->IntAttribute("ry");
                        const char* fillChar = row->Attribute("fill");
                        Color fill = parse_color(fillChar);
                        Ellipse* ellipse = new Ellipse(fill, center, radius);

                        svg_elements.push_back(ellipse);
            }
            else if(strcmp(row->Name(), "polyline") == 0){
                const string pointsAttribute = row->Attribute("points");
                istringstream iss(pointsAttribute);
                string token;
                vector<Point> points;
                while ( iss >> token){

                    points.push_back(CreatePoint(token));
                    
        
                }
                const char* strokeChar = row->Attribute("stroke");
                Color stroke = parse_color(strokeChar);
                Polyline* polyline = new Polyline(fill, points);

                
    
                svg_elements.push_back(polyline);
                
                
                
                
            }

            
       }
    

        



/*! PARA O RETANGULO
   Point PointLeftEnd = {position.x + width - 1, position.y}; 
    Point PointRightStart =  {position.x, position.y + height - 1};      
    Point PointRightEnd = {position.x + width - 1, position.y + height - 1};   

  vector<Point> points = {
    position,     
    PointLeftEnd,
    PointRightStart,
    PointRightEnd                                             
                    
};

//!PARA O CIRCULO



        // Parsing rectangles
        XMLElement *rect_element = xml_elem->FirstChildElement("rect");
        while (rect_element)
        {
            double x = rect_element->DoubleAttribute("x");
            double y = rect_element->DoubleAttribute("y");
            double w = rect_element->DoubleAttribute("width");
            double h = rect_element->DoubleAttribute("height");
            int r = rect_element->IntAttribute("r"); // Optional rounded corner attribute, if present

            // Construct a Rectangle object and add it to the vector
            svg_elements.push_back(new Rectangle(Color(), Point(x, y), w, h));

            // Move to the next rect element
            rect_element = rect_element->NextSiblingElement("rect");
        }
        */


        // TODO complete code -->
        
    }
}