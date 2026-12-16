//============================================================================
// Name: ProjectTwo.cpp
// Author: Liam Lenhardt
// Version: 1.0
// Date: 2026-12-12
// Class: CS-300-11751
//============================================================================

#include <algorithm>
#include <climits>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

// Global definitions

const unsigned int DEFAULT_SIZE = 179;

// Structure to hold class information
struct Class {
	string courseId;
	string courseName;
	vector<string> prereqs;
};

// Hash Table class definition
class HashTable {

private:
	// Define structures to hold classes
	struct Node {
		Class classInfo;
		unsigned int key;
		Node* next;
		// default constructor
		Node() {
			key = UINT_MAX;
			next = nullptr;
		}
		// initialize with a class
		Node(Class aClass) : Node() {
			classInfo = aClass;
		}
		// initialize with a class and a key
		Node(Class aClass, unsigned int aKey) : Node(aClass) {
			key = aKey;
		}
	};

	vector<Node> nodes;

	unsigned int tableSize = DEFAULT_SIZE;

	unsigned int hash(string courseId);

public:
	HashTable();
	HashTable(unsigned int size);
	virtual ~HashTable();
	void Insert(Class aClass);
	void Print();
	Class Search(string courseId);
	size_t Size();
};

//Default constructor
HashTable::HashTable() {
	nodes.resize(tableSize);
}

//Constructor with size parameter
HashTable::HashTable(unsigned int size) {
	// Set the table size to the specified size using a this pointer
	this->tableSize = size;
	//resizes node
	nodes.resize(tableSize);
}

//Destructor
HashTable::~HashTable() {
	// Invokes clear method on nodes vector to free memory
	nodes.clear();
}

/**
* Custom hash function to calculate the hash value of a given courseId because the courseId
* starts with a letter therefore making atoi unusable.
**/
unsigned int HashTable::hash(string courseId) {
	unsigned int sum = 0;

	for (char c : courseId) {
		sum += c;
	}
	return sum % tableSize;
}

// Insert a node into the hash table
void  HashTable::Insert(Class aClass) {
	//creates a key using the hash function and the courseId of the class
	unsigned int key = hash(aClass.courseId);
	//retrieves the node at the key position in the nodes vector
	Node* node = &nodes.at(key);
	//if the node is empty, assign the key and classInfo to the node
	if (node->key == UINT_MAX) {
		node->key = key;
		node->classInfo = aClass;
		node->next = nullptr;
	}
	//if the node is not empty, move across the hash table until
	//an empty node is found and insert the new class there
	else {
		while (node->next != nullptr) {
			node = node->next;
		}
		Node* newNode = new Node(aClass, key);
		node->next = newNode;
	}
}

// Returns the size of the hash table
size_t HashTable::Size() {
	return tableSize;
}

// Search for a class in the hash table using the courseId
Class HashTable::Search(string courseId) {
	//creates a key for the courseId
	unsigned int key = hash(courseId);
	Node* node = &nodes.at(key);
	//while the node is not empty
	while (node != nullptr) {
		//if entry is found for the key, return the classInfo
		if (node->classInfo.courseId == courseId) {
			return node->classInfo;
		}
		node = node->next;
	}
	//exception if the course is not found
	throw invalid_argument("Course not found");
}

// Load courses from a CSV file into the hash table
void loadCourses(HashTable* hashTable) {
	cout << "Loading CSV file " << "CS 300 ABCU_Advising_Program_Input.csv" << endl;

	//opens the CSV file at the given path
	ifstream file("CS 300 ABCU_Advising_Program_Input.csv");

	string line;

	//loops through each line of the CSV file
	while (getline(file, line)) {

		Class course;

		stringstream ss(line);

		getline(ss, course.courseId, ',');
		getline(ss, course.courseName, ',');

		string prereq;
		//loops through the prerequisites and adds them to the prereqs vector
		while (getline(ss, prereq, ',')) {
			if (!prereq.empty()) {
				course.prereqs.push_back(prereq);
			}
		}
		//inserts each course into the hash table
		hashTable->Insert(course);
	}
}

//sorts then prints all courses in the hash table
void HashTable::Print() {
	vector<Class> courses;

	//loops through the hash table and adds all courses to the courses vector
	for (unsigned int i = 0; i < tableSize; i++) {
		Node* node = &nodes.at(i);
		//while the node is not empty, add the classInfo to the courses vector
		while (node != nullptr && node->key != UINT_MAX) {
			courses.push_back(node->classInfo);
			node = node->next;
		}
	}

	//sorts the courses by courseId
	sort(courses.begin(), courses.end(), [](const Class& a, const Class& b) {
		return a.courseId < b.courseId;
		});

	//prints the sorted courses
	for (const Class& course : courses) {
		cout << "Course ID: " << course.courseId << ", Course Name: " << course.courseName << endl;
	}
}

// The one, the only, main() method
int main(int argc, char* argv[]) {
	string csvPath, classKey;

	
	cout << "Welcome to the course planner." << endl;

	HashTable* hashTable = new HashTable();
	int choice = 0;

	//Keeps loop going until the user inputs 9 to exit the program
	while (choice != 9) {
		cout << "Menu:" << endl;
		cout << "  1. Load Courses" << endl;
		cout << "  2. Print a sorted list of all courses" << endl;
		cout << "  3. Print course title and prerequisites for a specific course" << endl;
		cout << "  9. Exit" << endl;
		cout << "Enter choice: ";
		cin >> choice;
		
		//switch statement to handle user input
		switch (choice) {
		
		//option to load courses from th given CSV file
		case 1:
			loadCourses(hashTable);
			cout << "Courses loaded." << endl;
			break;
		
		//option to print a sorted list of all courses in the hash table
		case 2:
			hashTable->Print();
			break;
		
		//option to print course title and prerequisites for a specific course
		case 3:
		
			cout << "Which class would you like to know about? ";
			cin >> classKey;

			//try catch block to handle invalid course input
			try {
				Class course = hashTable->Search(classKey);

				cout << course.courseId << ", " << course.courseName << endl;

				cout << "Prerequisites: ";

				//if the course has no prerequisites, print "None"
				if (course.prereqs.empty()) {
					cout << "None";
				}
				//else loops through the prerequisites and prints each one
				else {
					for (unsigned int i = 0; i < course.prereqs.size(); i++) {
						cout << course.prereqs[i];
						if (i < course.prereqs.size() - 1) {
							cout << ", ";
						}
					}
				}
				cout << endl;
				break;
			}
			//catches invalid inputs
			catch (invalid_argument&) {
				cout << "Course not found." << endl;
			}
			break;
		
		//exits the program
		case 9:
			cout << "Exiting the program." << endl;
			break;
		}
	}


	return 0;
}