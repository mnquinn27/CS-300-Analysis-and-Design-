// Maddie Quinn
// December 13th 2026
// CS 300 Project 2
// ABCU Program using a Binary Search Tree

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <limits>
#include <unordered_set>
#include <utility>

using namespace std;

// Structure used to store course info
struct Course {
	string courseNumber;
	string courseTitle;
	vector<string> prerequisites;
};

// Node used by the BST
struct Node {
	Course course;
	Node* left;
	Node* right;

	// Default constructor
	Node() {
		left = nullptr;
		right = nullptr;
	}

	// Constructor that stores a course in the node
	Node(Course aCourse) {
		course = aCourse;
		left = nullptr;
		right = nullptr;
	}
};

// BST class to organize courses 
class BinarySearchTree {
private:
	Node* root;

	// Helper functions
	void addNode(Node* node, Course course);
	void inOrder(Node* node);
	void deleteTree(Node* node);

public:
	BinarySearchTree();
	~BinarySearchTree();

	// Prevent accitentially copying the tree
	BinarySearchTree(const BinarySearchTree&) = delete;
	BinarySearchTree& operator=(const BinarySearchTree&) = delete;

	void Insert(Course course);
	void PrintCourseList();
	Course Search(string courseNumber);
	void Clear();
	void Swap(BinarySearchTree& other);
};

// Initialize empty tree
BinarySearchTree::BinarySearchTree() {
	root = nullptr;
}

// Destructor to free allocated memory
BinarySearchTree::~BinarySearchTree() {
	Clear();
}

// Recursive helper that deletes all nodes
void BinarySearchTree::deleteTree(Node* node) {
	if (node != nullptr) {
		deleteTree(node->left);
		deleteTree(node->right);

		delete node;
	}
}

// Clear existing course data
void BinarySearchTree::Clear() {
	deleteTree(root);
	root = nullptr;
}

// Exchange trees when loading new course data
void BinarySearchTree::Swap(BinarySearchTree& other) {
	std::swap(root, other.root);
}

// Read course data from file and load into BST 
bool loadCourses(string fileName, BinarySearchTree& bst) {
	ifstream file(fileName);

	// Verify file opened successfully
	if (!file.is_open()) {
		cout << "Error opening file: " << fileName << endl;
		return false;
	}

	string line;
	vector<Course> courses;
	unordered_set<string> courseNumbers;

	// Read file line by line
	while (getline(file, line)) {

		if (line.empty()) {
			continue;
		}

		stringstream ss(line);
		string token;

		Course course;

		// Read course number and title
		getline(ss, course.courseNumber, ',');
		getline(ss, course.courseTitle, ',');

		// Verify course info is present
		if (course.courseNumber.empty() || course.courseTitle.empty()) {
			cout << "Error: Invalid course information." << endl;
			return false;
		}
		// Check for duplicate course numbers
		if (!courseNumbers.insert(course.courseNumber).second) {
			cout << "Error: Duplicate course "
				<< course.courseNumber << endl;
			return false;
		}

		// Read any remaining prerequisites
		while (getline(ss, token, ',')) {
			if (!token.empty()) {
				course.prerequisites.push_back(token);
			}
		}

		// Temp store course
		courses.push_back(course);
	}

	// Verify file contains course data
	if (courses.empty()) {
		cout << "Error: No courses found in file." << endl;
		return false;
	}

	// Validate each prerequisite exists
	for (const Course& course : courses) {
		for (const string& prerequisite : course.prerequisites) {
			if (courseNumbers.find(prerequisite) == courseNumbers.end()) {

				cout << "Error: Prerequisite " << prerequisite << " was not found." << endl;
				return false;
			}
		}
	}

	// Create a new tree for loaded courses
	BinarySearchTree newTree;

	for (const Course& course : courses) {
		newTree.Insert(course);
	}
	// Replace previous course data
	bst.Swap(newTree);
	cout << "Courses loaded successfully." << endl;
	return true;
}

// Insert a course into BST
void BinarySearchTree::Insert(Course course) {

	// If tree is empty, create root node
	if (root == nullptr) {
		root = new Node(course);
		return;
	}

	addNode(root, course);
}

// Recursive helper function for inserting nodes
void BinarySearchTree::addNode(Node* node, Course course) {

	// Insert to left subtree if course number is smaller
	if (course.courseNumber < node->course.courseNumber) {
		if (node->left == nullptr) {
			node->left = new Node(course);
		}
		else {
			addNode(node->left, course);
		}
	}
	// Insert to right subtree if course number is larger
	else {
		if (node->right == nullptr) {
			node->right = new Node(course);
		}
		else {
			addNode(node->right, course);
		}
	}
}

// In order traversal & print alphabetically
void BinarySearchTree::inOrder(Node* node) {
	if (node != nullptr) {
		inOrder(node->left);

		cout << node->course.courseNumber
			<< ", "
			<< node->course.courseTitle
			<< endl;

		inOrder(node->right);
	}
}

// Search course by course number
Course BinarySearchTree::Search(string courseNumber) {
	Node* current = root;

	while (current != nullptr) {
		if (current->course.courseNumber == courseNumber) {
			return current->course;
		}
		if (courseNumber < current->course.courseNumber) {
			current = current->left;
		}
		else {
			current = current->right;
		}
	}
	// Return empty course if not found
	return Course();
}

// Print individual course and prerequisite
void printCourse(BinarySearchTree& bst, string courseNumber) {
	Course course = bst.Search(courseNumber);

	// Display error if course not found
	if (course.courseNumber.empty()) {
		cout << courseNumber << " not found." << endl;
		return;
	}
	cout << endl;
	cout << course.courseNumber
		<< ", "
		<< course.courseTitle
		<< endl;

	// Display prerequisite info
	if (course.prerequisites.empty()) {
		cout << "Prerequisites: None" << endl;
	}
	else {
		cout << "Prerequisites: ";

		for (unsigned int i = 0; i < course.prerequisites.size(); i++) {
			Course prereq = bst.Search(course.prerequisites[i]);

			cout << prereq.courseNumber
				<< ", "
				<< prereq.courseTitle;

			if (i < course.prerequisites.size() - 1) {
				cout << "; ";
			}

		}
		cout << endl;
	}
}

// BST print course list in alphanumeric order
void BinarySearchTree::PrintCourseList() {
	cout << "\nHere is a sample schedule:\n" << endl;
	inOrder(root);
}

// Main menu
int main() {

	BinarySearchTree bst;
	
	int choice = 0;
	string fileName;
	string courseNumber;
	bool dataLoaded = false;

	cout << "Welcome to the course planner." << endl;

	// Continue menu until exit is chosen 
	while (choice != 9) {

		cout << "\n 1. Load Data Structure." << endl;
		cout << " 2. Print Course List." << endl;
		cout << " 3. Print Course." << endl;
		cout << " 9. Exit." << endl;

		cout << "\nWhat would you like to do? ";

		// Validate menu input
		if (!(cin >> choice)) {
			if (cin.eof()) {
				break;
			}
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Please enter 1, 2, 3, or 9." << endl;

			continue;
		}

		// Clear remaining input
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		switch (choice) {

		case 1: {
			// Prompt user for file name
			cout << "Enter the course file name: ";
			getline(cin, fileName);

			// Load courses
			if (loadCourses(fileName, bst)) {
				dataLoaded = true;
			}

			break;
		}
		

		case 2:
			// Print sorted course list
			if (!dataLoaded) {
				cout << "Please load course data first." << endl;
			}
			else {
				bst.PrintCourseList();
			}
			break;

		case 3:
			// Display info for specific course
			if (!dataLoaded) {
				cout << "Please load course data first." << endl;
			}
			else {
				cout << "What course do you want to know about? ";
				cin >> courseNumber;
				transform(courseNumber.begin(), courseNumber.end(), courseNumber.begin(), ::toupper);
				printCourse(bst, courseNumber);

				cin.clear();
			}
			break;
			
		case 9:
			// Exit program
			cout << "Thank you for using the course planner!" << endl;
			break;

		default:
			// Handle invalid menu selection 
			cout << choice << " is not a valid option." << endl;

		}
	}
	return 0;
}