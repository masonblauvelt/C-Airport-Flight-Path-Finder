#include <iostream>
using namespace std;

#include "Queue.h"

// constructor
Queue::Queue(int s)
{
	size = s;
	arr = new string[size];
	front = 0;
	rear = -1;
	count = 0;
}

// destructor
Queue::~Queue()
{
	delete[] arr;
}

//enqueue
void Queue::enqueue(string item)
{
	// should take care of overflow
	if (count < size)
	{
		rear = (rear + 1) % size; //moves rear if needed
		arr[rear] = item;
		count++;
	}
}

//dequeue
string Queue::dequeue()
{
	// should take care of underflow
	if (count > 0)
	{
		string item = arr[front]; 
		front = (front + 1) % size; //moves front if needed
		count--;
		return item;
	}
	else
		return "";
}

//peeks front item
string Queue::peek()
{
	// should take care of underflow
	if (count > 0)
		return arr[front];
	else
		return "";
}

//checks if full
bool Queue::isEmpty()
{
	if (count == 0)
		return true;
	else
		return false;
}
//gets count
int Queue::getCount()
{
	return count;
}
//checks of full
bool Queue::isFull()
{
	if (count == size)
		return true;
	else
		return false;
}