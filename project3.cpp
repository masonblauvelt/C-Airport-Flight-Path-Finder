// Name: Mason Blauvelt
// File Name: project3.cpp
// Date: 25 October, 2026
// Program Description: Prints a flight path from a source airport to a destination using queues
#include <iostream>
#include <fstream>
using namespace std;

#include "Queue.h"

struct Flight { //flight sruct
	string src;
	string dest;
};

const int NUM_AIRPORTS = 6; //number of airports
string airports[NUM_AIRPORTS] = { //array of airports
	"MGW",
	"IAD",
	"PHL",
	"JFK",
	"CLT",
	"ATL",
};

int findAirportIndex(string code) { //finds the index of the airport
	for (int i = 0; i < NUM_AIRPORTS; i++) {
		if (airports[i] == code) {
			return i;
		}
	}
	return -1; //if not found returns -1
}

int main() {
	Flight flights[20]; //array of flights
	int flightCount = 0; //counter for number of flights

	ifstream inFile("flights.txt"); //gets flights text file

	if (!inFile) { //checks if file opened
		cout << "Error opening file.";
	}

	while (inFile >> flights[flightCount].src >> flights[flightCount].dest) { //reads in the flight src and des
		flightCount++; //increases flight count for each one
		if (flightCount >= 20) //for overflow
			break;
	}

	string startCode, endCode; //basically starting airport and ending airport but you enter the 3 length string
	cout << "Enter departure airport: " << endl; //starting airport
	cin >> startCode;
	cout << "Enter destination airport: " << endl; //ending airport
	cin >> endCode;

	int startIndex = findAirportIndex(startCode); //finds the index of the starting airport
	int endIndex = findAirportIndex(endCode); //finds index of end airport

	if (startIndex == -1 || endIndex == -1) { //checks if the airport is valid
		cout << "No route exists from " << startCode << " to " << endCode << "." << endl;
		return 0;
	}

	bool visited[NUM_AIRPORTS]; //array for visited
	int source[NUM_AIRPORTS]; //array for source which is used as the previous airport

	for (int i = 0; i < NUM_AIRPORTS; i++) { //sets all airports to false and source to -1
		visited[i] = false;
		source[i] = -1;
	}

	Queue q; //creates queue

	visited[startIndex] = true; //sets the first airport to true
	q.enqueue(startCode); //enqueues the first airport

	while (!q.isEmpty()&& !visited[endIndex]) { //while the queue is not empty & havent got to des
		
		string currentCode = q.dequeue(); //removes that airport from queue and stores it on current code
		int currentIndex = findAirportIndex(currentCode); //gets the index of the current code

		for (int i = 0; i < flightCount; i++) { //searches through flights
			if (flights[i].src == currentCode) { //if a flight at a index equals the current airport
				int nextIndex = findAirportIndex(flights[i].dest);//finding the destinations index

				if (nextIndex != -1 && !visited[nextIndex]) { //makes sure its valid and not visited
					visited[nextIndex] = true; //makes it visited
					source[nextIndex] = currentIndex; //records the airport from which the new airport was discovered
					q.enqueue(flights[i].dest); //enqueues newly found airport
				} 
			}
		}
	}

	int route[NUM_AIRPORTS]; //route array
	int routeLength = 0; //sets length to 0 at first
	int currentIndex = endIndex;//starts the reconstruction from the ending airport

	while (currentIndex != -1) { //runs until no predecessor
		route[routeLength] = currentIndex; //saves the current airport index in array
		routeLength++; //adds one to the route length
		if (currentIndex == startIndex) { //checks if its original departure airport
			break;
		}

		currentIndex = source[currentIndex]; //moves to the airport that came before current airport
	}

	cout << "Route: ";

	for (int i = routeLength - 1; i >= 0; i--) { //starts at end until the array is empty
		cout << airports[route[i]]; //prints the airport at the index
		if (i > 0) { //prints while i>0 so there is no -> after the last airport is printed
			cout << " -> ";
		}
	}
	cout << endl;

}