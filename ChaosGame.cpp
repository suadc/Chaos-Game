// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <ctime>
#include <cstdlib>

//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

int main()
{
	srand(time(0));
	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);
	Font font;
	font.loadFromFile("arial.ttf");
	Text instructions;
	instructions.setFont(font);
	instructions.setCharacterSize(30);
	instructions.setFillColor(Color::White);
	instructions.setPosition(20,20);
	instructions.setString("Click 3 points to create the triangle vertices");

	bool start = false;
	vector<Vector2f> vertices;
	vector<Vector2f> points;

	while (window.isOpen())
	{
		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		while (window.pollEvent(event))
		{
		    if (event.type == Event::Closed)
		    {
					// Quit the game when the window is closed
					window.close();
		    }
		    if (event.type == sf::Event::MouseButtonPressed)
		    {
			if (event.mouseButton.button == sf::Mouse::Left)
			{
			    std::cout << "the left button was pressed" << std::endl;
			    std::cout << "mouse x: " << event.mouseButton.x << std::endl;
			    std::cout << "mouse y: " << event.mouseButton.y << std::endl;
	
			    if(vertices.size() < 3)
			    {
				vertices.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
					if(vertices.size() == 1)
					{
						instructions.setString("Click vertex 2");
					}
					else if(vertices.size() == 2)
					{
						instructions.setString("Click vertex 3");
					}
					else if(vertices.size() == 3)
					{
						instructions.setString("Click a fourth point to start the algorithm");
					}
			    }
			    else if(points.size() == 0)
			    {
				///fourth click (suad!)
				///push back to points vector
					points.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
					instructions.setString("Generating Sierpinski Triangle...");
					start = true;
			    }
			}
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}
		/*
		****************************************
		Update
		****************************************
		*/
	
		if(start)
		{
		    ///generate more point(s)
		    ///select random vertex
		    ///calculate midpoint between random vertex and the last point in the vector
		    ///push back the newly generated coord
			for(int i = 0; i < 100; i++)
				{
					
					int randomVertex = rand() % 3;

					Vector2f lastPoint = points.back();
					
					Vector2f targetVertex = vertices[randomVertex];
					
					Vector2f newPoint;
					newPoint.x = (lastPoint.x + targetVertex.x) / 2.0f;
					newPoint.y = (lastPoint.y + targetVertex.y) / 2.0f;
					points.push_back(newPoint);
				}
		}
	
	
		/* suad!
		****************************************
		Draw
		****************************************
		*/
		window.clear();
		for(int i = 0; i < vertices.size(); i++)
		{
		    RectangleShape rect(Vector2f(10,10));
		    rect.setPosition(Vector2f(vertices[i].x, vertices[i].y));
		    rect.setFillColor(Color::Blue);
		    window.draw(rect);
		}
		///TODO:  Draw points
		for(int i = 0; i < points.size(); i++)
		{
			CircleShape dot(3);
			dot.setPosition(points[i].x, points[i].y);
			dot.setFillColor(Color::Red);
			window.draw(dot);
		}

		

		window.draw(instructions);
		window.display();
	}
}
