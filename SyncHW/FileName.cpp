#include <iostream>
#include <thread>
#include <mutex>
#include <windows.h>
#include <fstream>

using namespace std;

mutex m;

void writeDocumentToFile() {
	m.lock();
	ofstream out("Text.txt");
	if (out.is_open())
	{
		for (size_t i = 1; i < 100; i++)
		{
			out << i << endl;
		}
		out.close();
	}
	else
	{
		cout << "Could not open the file" << endl;
	}
	m.unlock();
}

void readDocumentFromFile() {
	int buffer;
	m.lock();
	ifstream in("Text.txt");
	if (in.is_open())
	{

		while (!in.eof())
		{
			in >> buffer;
			cout << buffer << endl;
			Sleep(100);
		}

		in.close();
	}
	else
	{
		cout << "Could not open the file" << endl;
	}
}



int main(){
	ofstream out("Text.txt");
	if (out.is_open())
	{
		for (size_t i = 1; i < 100; i++)
		{
			out << i << endl;
		}
		out.close();
	}
	else
	{
		cout << "Could not open the file" << endl;
	}

	thread t1(writeDocumentToFile);
	thread t2(readDocumentFromFile);
	t1.join();
	t2.join();
}