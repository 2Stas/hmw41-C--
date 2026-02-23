#include <iostream>
#include "httplib.h"


using namespace httplib;
using namespace std;

class Car {
	string mark;
	string model;
	string color;
	int power;
	int year;
public:
	Car(string mark, string model, string color, int power, int year) {
		this->mark = mark;
		this->model = model;
		this->color = color;
		this->power = power;
		this->year = year;
	}
	string getMark() {
		return mark;
	}
	string getModel() {
		return model;
	}
	string getColor() {
		return color;
	}
	int getPower() {
		return power;
	}
	int getYear() {
		return year;
	}

	void showCar(){
		cout << "Car: " << mark << " " << model << " color: " << color << " power: " << power << " year: " << year << endl;
	}
};



int main()
{
	Server server;

	server.Get("/task", [](const Request& req, Response& res) {
		if (!req.has_param("mark") || !req.has_param("model") || !req.has_param("color") || !req.has_param("power") || !req.has_param("year")) {
			res.set_content("Error... Yo bro.. What the flip?", "text/plain");
			return;
		}
		string mark = req.get_param_value("mark");
		string model = req.get_param_value("model");
		string color = req.get_param_value("color");
		int power = stoi(req.get_param_value("power"));
		int year = stoi(req.get_param_value("year"));
		Car car(mark, model, color, power, year);
		car.showCar();
		res.set_content("Car: " + car.getMark() + " " + car.getModel() + " color: " + car.getColor() + " power: " + to_string(car.getPower()) + " year: " + to_string(car.getYear()), "text/plain");

		});


	cout << "Server running at port 8080" << endl;
	server.listen("0.0.0.0", 8080);
}