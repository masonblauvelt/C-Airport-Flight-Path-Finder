#ifndef QUEUE_H
#define QUEUE_H //queue headerfile


#include <iostream>
using namespace std;

class Queue //queue class
{
private:
	string* arr; // each item is a string
	int size, count, front, rear; //fields
public:
	Queue(int s = 20); //size of queue
	~Queue(); //destructor
	void enqueue(string item); //enqueue
	string dequeue(); //dequeue
	string peek(); //peek
	bool isEmpty(); //checks if empty
	bool isFull(); //checks if full
	int getCount(); //gets count
};

#endif