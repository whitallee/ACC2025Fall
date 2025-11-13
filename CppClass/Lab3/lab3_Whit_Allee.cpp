/***************************************************
 Whit Allee
 Lab 3 Solution

 This program includes a main menu and a collection
 of functions to read, display, sort, find, and edit
 a collection of CDs. 
***************************************************/

#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include <string>
#include <cctype>
using namespace std;

// CD Class Declaration
class CD {
  private:
    string title;
    string artist;
    int year;
  public:
    CD(string title, string artist, int year) : title(title), artist(artist), year(year) {}
    CD() : CD("", "", 0) {}
    string getArtist();
    string getTitle();
    int getYear();
    void setArtist(string artist);
    void setTitle(string title);
    void setYear(int year);
    bool readFromInputStream(ifstream &inputFile);
};
// CD Class Method Definitions

/***************************************************
 Funtion: getArtist
 Inputs: None
 Outputs: artist (string)
 Purpose: This function returns the artist of the CD.
***************************************************/
string CD::getArtist() { return artist; }

/***************************************************
 Funtion: getTitle
 Inputs: None
 Outputs: title (string)
 Purpose: This function returns the title of the CD.
***************************************************/
string CD::getTitle() { return title; }

/***************************************************
 Funtion: getYear
 Inputs: None
 Outputs: year (integer)
 Purpose: This function returns the year of the CD.
***************************************************/
int CD::getYear() { return year; }

/***************************************************
 Funtion: setTitle
 Inputs: newTitle (string)
 Outputs: None
 Purpose: This function sets the title of the CD.
***************************************************/
void CD::setTitle(string newTitle) { title = newTitle; }

/***************************************************
 Funtion: setArtist
 Inputs: newArtist (string)
 Outputs: None
 Purpose: This function sets the artist of the CD.
***************************************************/
void CD::setArtist(string newArtist) { artist = newArtist; }

/***************************************************
 Funtion: setYear
 Inputs: newYear (integer)
 Outputs: None
 Purpose: This function sets the year of the CD.
***************************************************/
void CD::setYear(int newYear) { year = newYear; }

// helper function to remove carriage return from strings
void removeCarriageReturn(string& s) {
  if (!s.empty() && s.back() == '\r') s.pop_back();
}

/***************************************************
 Funtion: readFromInputStream
 Inputs: inputFile (ifstream)
 Outputs: True if the CD was read successfully, false otherwise
 Purpose: This function reads a CD from an input stream.
***************************************************/
bool CD::readFromInputStream(ifstream &inputFile) {
  // Read artist from first line
  string tempArtist;
  if (!getline(inputFile, tempArtist)) return false;
  removeCarriageReturn(tempArtist);
  // Read title from second line
  string tempTitle;
  if (!getline(inputFile, tempTitle)) return false;
  removeCarriageReturn(tempTitle);    
  // Read year from third line
  string yearStr;
  if (!getline(inputFile, yearStr)) return false;
  removeCarriageReturn(yearStr);
  // Convert year string to int
  int tempYear = stoi(yearStr);
  // Assign values to member variables
  setTitle(tempTitle);
  setArtist(tempArtist);
  setYear(tempYear);
  return true;
}



// Main Menu Functions
void displayMainMenu();

// Read a Collection Functions
int readCollection(CD collection[], int &collectionSize, int maxSize);
void displayUnreadCollectionErrMsg();

// Display a Collection Functions
void displayCollection(CD collection[], int collectionSize);

// Sort a Collection Functions
void sortCollection(CD collection[], int collectionSize);
void swap(CD &a, CD &b);
void selectionSortArtists(CD collection[], int collectionSize);

// Find a CD Functions
void findCD(CD collection[], int collectionSize);
int linearSearchCDs(string title, string artist, CD collection[], int collectionSize);
string toLowerString(string str);

// Edit a CD Functions
void editCD(CD collection[], int collectionSize);

// Math Menu Functions
void mathBreak();
void displayMathMenu();
void evenOdd();
bool isEven(int number);
void primeNumber();
bool isPrime(int number);

// Generic Menu Functions
int getMenuChoice(int maxChoice);
bool isValidMenuChoice(int maxChoice, int choice);
void waitForUser();


// Main Menu Function Definitions vvvvv


/***************************************************
 Funtion: main
 Inputs: None
 Outputs: None
 Purpose: This function calls the displayMainMenu and
 getMenuChoice functions and controls the overall flow of the program.
***************************************************/
int main() {
  int MAIN_MENU_MAX_CHOICE = 7;
  enum MainMenuOptions {
    READ_COLLECTION = 1,
    DISPLAY_COLLECTION = 2,
    SORT_COLLECTION = 3,
    FIND_CD = 4,
    EDIT_CD = 5,
    MATH_BREAK = 6,
    QUIT = 7
  };
  int mainMenuChoice;

  int COLLECTION_MAX_SIZE = 40;
  CD collection[COLLECTION_MAX_SIZE];
  int collectionSize = 0;
  bool alreadyReadCollection = false;

  do {
    displayMainMenu();
    mainMenuChoice = getMenuChoice(MAIN_MENU_MAX_CHOICE);
    switch (mainMenuChoice) {
      case READ_COLLECTION: {
        int returnCode = readCollection(collection, collectionSize, COLLECTION_MAX_SIZE);
        if (returnCode == 0) {
          alreadyReadCollection = true;
        }
        break;
      }
      case DISPLAY_COLLECTION:
        if (!alreadyReadCollection) {
          displayUnreadCollectionErrMsg();
        } else {
          displayCollection(collection, collectionSize);
        }
        break;
      case SORT_COLLECTION:
        if (!alreadyReadCollection) {
          displayUnreadCollectionErrMsg();
        } else {
          sortCollection(collection, collectionSize);
        }
        break;
      case FIND_CD:
        if (!alreadyReadCollection) {
          displayUnreadCollectionErrMsg();
        } else {
          findCD(collection, collectionSize);
        }
        break;
      case EDIT_CD:
        if (!alreadyReadCollection) {
          displayUnreadCollectionErrMsg();
        } else {
          editCD(collection, collectionSize);
        }
        break;
      case MATH_BREAK:
        mathBreak();
        break;
      case QUIT:
        cout << "Goodbye!" << endl;
        break;
    }
  } while (mainMenuChoice != QUIT);
  return 0;
}

/***************************************************
 Funtion: displayMainMenu
 Inputs: None
 Outputs: None
 Purpose: This function displays the main menu.
***************************************************/
void displayMainMenu() {
  system("clear");
  cout << "Main Menu" << endl << "------------------" << endl;
  cout << "1. Read Collection" << endl;
  cout << "2. Display Collection" << endl;
  cout << "3. Sort Collection" << endl;
  cout << "4. Find CD" << endl;
  cout << "5. Edit CD" << endl;
  cout << "6. Math Break" << endl;
  cout << "7. Quit" << endl;
}


/**************************************************
Function: waitForUser
Inputs: None
Outputs: None
Purpose: This function waits for the
user to press enter.
**************************************************/
void waitForUser() {
  cout << "Press enter to continue...";
  cin.ignore();
  cin.get();
}

/***************************************************
 Funtion: getMenuChoice
 Inputs: maxChoice
 Outputs: choice (integer)
 Purpose: This function gets the user's choice for any menu,
 given the maximum number of choices in the menu, with validation.
***************************************************/
int getMenuChoice(int maxChoice) {
  cout << "Enter your choice: ";
  int choice;
  cin >> choice;
  while (!isValidMenuChoice(maxChoice, choice)) {
    cout << "Invalid menu option. Please enter a valid menu option." << endl;
    cout << "Enter your choice: ";
    cin >> choice;
  }
  return choice;
}


// Read a Collection Function Definitions vvvvv
/***************************************************
 Funtion: readCollection
 Inputs: collection (CD array), collectionSize (integer), maxSize (integer)
 Outputs: 0 if the collection was read successfully, 1 if the collection was not read successfully
 Purpose: This function allows the user to read a collection from a file.
***************************************************/
int readCollection(CD collection[], int &collectionSize, int maxSize) {
  cout << "Please enter the filename of the collection to read: ";
  string filename;
  cin >> filename;
  ifstream inputFile(filename);
  if (!inputFile) {
    cout << "Error: Could not open file." << endl;
    waitForUser();
    return 1;
  } else {
    collectionSize = 0;
    while (collectionSize < maxSize && collection[collectionSize].readFromInputStream(inputFile)) {
      collectionSize++;
    }
    inputFile.close();
    cout << "Collection read successfully with " << collectionSize << " CDs." << endl;
    waitForUser();
    return 0;
  }
}

/***************************************************
 Funtion: displayUnreadCollectionErrMsg
 Inputs: None
 Outputs: None
 Purpose: This function displays an error message if the user tries to display or sort a collection without reading one first.
***************************************************/
void displayUnreadCollectionErrMsg() {
  cout << "Please read a collection first." << endl;
  waitForUser();
}

// Display a Collection Function Definitions vvvvv
/***************************************************
 Funtion: displayCollection
 Inputs: collection (CD array), collectionSize (integer)
 Outputs: None
 Purpose: This function allows the user to display a collection.
***************************************************/
void displayCollection(CD collection[], int collectionSize) {
  system("clear");
  cout << "CD COLLECTION" << endl << "-------------" << endl;
  // 30 35 4 width for each section
  cout << left << setw(30) << "Artist" << setw(35) << "Title" << setw(4) << "Year Released" << endl;
  cout << left << setw(30) << "------" << setw(35) << "-----" << setw(4) << "-------------" << endl;
  for (int i = 0; i < collectionSize; i++) {
    cout << left << setw(30) << collection[i].getArtist();
    cout << setw(35) << collection[i].getTitle();
    cout << setw(4) << collection[i].getYear() << endl;
  }
  waitForUser();
}


// Sort a Collection Function Definitions vvvvv
/***************************************************
 Funtion: sortCollection
 Inputs: None
 Outputs: None
 Purpose: This function allows the user to sort a collection.
***************************************************/
void sortCollection(CD collection[], int collectionSize) {
  cout << "Sorting CD Collection by artist, alphabetically ascending." << endl;
  selectionSortArtists(collection, collectionSize);
  cout << "Collection sorted." << endl;
  waitForUser();
}

/***************************************************
 Funtion: swap
 Inputs: address of 'a' (CD), address of 'b' (CD)
 Outputs: None
 Purpose: swap the addresses of 2 CDs
***************************************************/
void swap(CD &a, CD &b) {
  CD temp = a;
  a = b;
  b = temp;
}

/***************************************************
 Funtion: selectionSortArtists
 Inputs: collection (array of CDs), size (integer length of the collection)
 Outputs: None
 Purpose: This function uses a selection sort algorithm to sort a CD collection in ascending order alphabetically by artist name.
***************************************************/
void selectionSortArtists(CD collection[], int collectionSize) {
  int minIndex;
  string minArtist, currentArtist;
  for (int start = 0; start < (collectionSize - 1); start++) {
    minIndex = start;
    minArtist = collection[start].getArtist();
    for (int index = (start + 1); index < collectionSize; index++) {
      currentArtist = collection[index].getArtist();
      if (currentArtist < minArtist) {
        minArtist = currentArtist;
        minIndex = index;
      }
    }
    swap(collection[start], collection[minIndex]);
  }
}

// Find a CD Function Definitions vvvvv
/***************************************************
 Funtion: findCD
 Inputs: None
 Outputs: None
 Purpose: This function allows the user to find a CD. 
***************************************************/
void findCD(CD collection[], int collectionSize) {
  // intialize varibales for search loop
  char again = 'y';
  string searchTitle;
  string searchArtist;

  do {
    // get user input for CD search
    system("clear");
    cout << "Find CD" << endl << "--------------------" << endl;
    cout << "Enter the title of the CD you are searching for and then press [Enter]..." << endl;
    cout << "Title: ";
    cin.ignore();
    getline(cin, searchTitle);
    cout << endl << "Enter the artist of the CD you are searching for and then press [Enter]..." << endl;
    cout << "Artist: ";
    getline(cin, searchArtist);

    // search for CD with linear search
    int position = linearSearchCDs(searchTitle, searchArtist, collection, collectionSize);
    if (position == -1) {
      // display "not fpund" message
      cout << endl << "No matching CD found in collection.";
    } else {
      // display found CD
      cout << endl << "CD found in position " << position << " in the collection." << endl;
      cout << "Artist: " << collection[position].getArtist() << endl;
      cout << "Title: " << collection[position].getTitle() << endl;
      cout << "Year: " << collection[position].getYear() << endl;
    }

    // ask about searching again
    cout << "Would you like to find another CD? (Y/N)";
    cin >> again;
    system("clear");
  } while (tolower(again) == 'y');
}

/***************************************************
 Funtion: linearSearchCDs
 Inputs: title, artist, collection (CD array), collectionSize (int)
 Outputs: integer position in the array of found CD, -1 if not found
 Purpose: This function performs a linear search on the CD array for a match to an input title and artist name.
***************************************************/
int linearSearchCDs(string title, string artist, CD collection[], int collectionSize) {
  // intialize variables in function
  int position = -1, index = 0;
  // search thru collection until match is found
  while (position == -1 && index < collectionSize) {
    if (toLowerString(title) == toLowerString(collection[index].getTitle()) && toLowerString(artist) == toLowerString(collection[index].getArtist())) {
      position = index;
    }
    index++;
  }
  return position;
}

/***************************************************
 Funtion: toLowerString
 Inputs: string address
 Outputs: str (lower case)
 Purpose: makes a whole string lower case.
***************************************************/
string toLowerString(string str) {
  // loop thru each character ina string and change it to lowercase
  for (char &c : str) {
    c = tolower(c);
  }
  return str;
}


// Edit a CD Function Definitions vvvvv
/***************************************************
 Funtion: editCD
 Inputs: collection (CD array), collectionsSize (integer length of collection)
 Outputs: None
 Purpose: This function allows the user to edit a CD. 
***************************************************/
void editCD(CD collection[], int collectionSize) {
  // intialize variable for searching loop
  char again = 'y';
  string searchTitle;
  string searchArtist;

  do {
    // Get user unput for what CD to edit
    system("clear");
    cout << "Edit CD" << endl << "--------------------" << endl;
    cout << "Enter the title of the CD you'd like to edit and then press [Enter]..." << endl;
    cout << "Title: ";
    cin.ignore();
    getline(cin, searchTitle);
    cout << endl << "Enter the artist of the CD you'd like to edit and then press [Enter]..." << endl;
    cout << "Artist: ";
    getline(cin, searchArtist);

    // search for CD to edit
    int position = linearSearchCDs(searchTitle, searchArtist, collection, collectionSize);
    if (position == -1) {
      cout << endl << "No matching CD found in collection.";
    } else {
      // Display CD to edit
      cout << endl << "CD to edit found in position " << position << " in the collection." << endl;
      cout << "Artist: " << collection[position].getArtist() << endl;
      cout << "Title: " << collection[position].getTitle() << endl;
      cout << "Year: " << collection[position].getYear() << endl;
      // go trhu each field and offer to edit
      cout << "Enter any changes to the following fields for this CD..." << endl;
      string newArtist;
      string newTitle;
      int newYear;

      cout << endl << "New Artist: ";
      getline(cin, newArtist);
      collection[position].setArtist(newArtist);

      cout << endl << "New Title: ";
      getline(cin, newTitle);
      collection[position].setTitle(newTitle);

      cout << endl << "New Year: ";
      cin >> newYear;
      collection[position].setYear(newYear);
    }

    // Offer to search and edit another CD
    cout << endl << "Would you like to edit another CD? (Y/N)";
    cin >> again;
    system("clear");
  } while (tolower(again) == 'y');
}



// Math Break Function Definitions vvvvv

/***************************************************
 Funtion: mathBreak
 Inputs: None
 Outputs: None
 Purpose: This function calls the displayMathMenu and
 getMenuChoice functions and controls the overall flow
 of the math break menu.
***************************************************/
void mathBreak() {
  int MATH_MENU_MAX_CHOICE = 3;
  enum MathMenuOptions {
    EVEN_OR_ODD = 1,
    PRIME_NUMBER = 2,
    END_MY_MATH_BREAK = 3
  };
  displayMathMenu();
  int mathMenuChoice = getMenuChoice(MATH_MENU_MAX_CHOICE);
  while (mathMenuChoice != END_MY_MATH_BREAK) {
    switch (mathMenuChoice) {
      case EVEN_OR_ODD:
         evenOdd();
         displayMathMenu();
         mathMenuChoice = getMenuChoice(MATH_MENU_MAX_CHOICE);
         break;
       case PRIME_NUMBER:
         primeNumber();
         displayMathMenu();
         mathMenuChoice = getMenuChoice(MATH_MENU_MAX_CHOICE);
         break;
       case END_MY_MATH_BREAK:
         break;
    }
  }
}

/***************************************************
 Funtion: displayMathMenu
 Inputs: None
 Outputs: None
 Purpose: This function displays the math break menu.
***************************************************/
void displayMathMenu() {
  system("clear");
  cout << "Math Break Menu" << endl << "---------------" << endl;
  cout << "1. Even or Odd" << endl;
  cout << "2. Prime Number" << endl;
  cout << "3. End My Math Break" << endl;
}

/***************************************************
 Funtion: evenOdd
 Inputs: None
 Outputs: None
 Purpose: This function allows the user to play the even or odd game.
***************************************************/
void evenOdd() {
  int number;
  do {
    system("clear");
    cout << "Even or Odd" << endl << "-----------" << endl;
    cout << "Enter a positive integer (or 0 to quit): ";
    cin >> number;
    while (number < 0) {
      cout << "Invalid entry." << endl << "Enter a positive integer (or 0 to quit): ";
      cin >> number;
    }
    if (number != 0) {
      cout << "The number " << number << " is " << (isEven(number) ? "even" : "odd") << "." << endl;
      waitForUser();
    }
  } while (number != 0);
}

/***************************************************
 Funtion: isEven
 Inputs: number (integer)
 Outputs: True if the number is even, false otherwise
 Purpose: This function checks if a number is even.
***************************************************/
bool isEven(int number) {
  return number % 2 == 0;
}

/***************************************************
 Funtion: primeNumber
 Inputs: None
 Outputs: None
 Purpose: This function allows the user to play the prime number game.
***************************************************/
void primeNumber() {
  int number;
  do {
    system("clear");
    cout << "Prime Number" << endl << "------------" << endl;
    cout << "Enter a positive integer (or 0 to quit): ";
    cin >> number;
    while (number < 0) {
      cout << "Invalid entry." << endl << "Enter a positive integer (or 0 to quit): ";
      cin >> number;
    }
    if (number != 0) {
      cout << "The number " << number << " is " << (isPrime(number) ? "prime" : "not prime") << "." << endl;
      waitForUser();
    }
  } while (number != 0);
}

/***************************************************
 Funtion: isPrime
 Inputs: number (integer)
 Outputs: True if the number is prime, false otherwise
 Purpose: This function checks if a number is prime.
***************************************************/
bool isPrime(int number) {
  if (number <= 1) {
    return false;
  }
  for (int i = 2; i * i <= number; i++) {
    if (number % i == 0) {
      return false;
    }
  }
  return true;
}


// Validation Function Definitions

/***************************************************
Funtion: isValidMenuChoice
Inputs: maxChoice (integer), choice (integer)
Outputs: True if the choice is valid, false otherwise
Purpose: This function checks if a menu choice is valid, given
the maximum number of choices in the menu.
***************************************************/
bool isValidMenuChoice(int maxChoice, int choice) {
  return choice >= 1 && choice <= maxChoice;
}
