/***************************************************
 Whit Allee
 Lab 5 Solution

 This program includes a main menu and a collection
 of functions to read, display, sort, find, and edit
 a collection of CDs. It also allows users to add
 and delete tracks for each CD. It also allows users
 to play the even or odd game, the prime number game,
 and to reverse a string.
***************************************************/

#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include <string>
#include <cctype>
#include <vector>
using namespace std;

// CD Class Declaration
class CD {
  private:
    string title;
    string artist;
    int year;
    int maxTracks;
    int numTracks;
    string* tracks;
  public:
    CD(string title, string artist, int year) : title(title), artist(artist), year(year), maxTracks(0), numTracks(0), tracks(nullptr) {}
    CD() : CD("", "", 0) {}
    CD(const CD& other);
    ~CD();
    string getArtist();
    string getTitle();
    int getYear();
    void setArtist(string artist);
    void setTitle(string title);
    void setYear(int year);
    void setMaxTracks(int numberOfTracks);
    int getMaxTracks();
    int getNumTracks();
    vector<string> getAllTracks();
    bool setTrackName(string trackName);
    void deleteTracks();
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
 Funtion: CD (copy constructor)
 Inputs: other (CD object to copy)
 Outputs: None
 Purpose: This function creates a copy of a CD object,
 including dynamically allocated tracks array.
***************************************************/
CD::CD(const CD& other) {
  // Copy basic member variables
  title = other.title;
  artist = other.artist;
  year = other.year;
  maxTracks = other.maxTracks;
  numTracks = other.numTracks;
  // Allocate memory for tracks array if needed
  if (other.maxTracks > 0 && other.tracks != nullptr) {
    tracks = new string[other.maxTracks];
    // Copy each track name
    for (int i = 0; i < other.numTracks; i++) {
      tracks[i] = other.tracks[i];
    }
  } else {
    tracks = nullptr;
  }
}

/***************************************************
 Funtion: ~CD (destructor)
 Inputs: None
 Outputs: None
 Purpose: This function deallocates dynamically allocated
 memory for the tracks array if it exists.
***************************************************/
CD::~CD() {
  // Deallocate tracks array if it was allocated
  if (tracks != nullptr) {
    delete[] tracks;
    tracks = nullptr;
  }
  // Reset track counters
  maxTracks = 0;
  numTracks = 0;
}

/***************************************************
 Funtion: setMaxTracks
 Inputs: numberOfTracks (integer)
 Outputs: None
 Purpose: This function allocates memory for the tracks array
 based on the maximum number of tracks specified.
***************************************************/
void CD::setMaxTracks(int numberOfTracks) {
  // Only allocate if number is positive and tracks haven't been allocated yet
  if (numberOfTracks > 0 && tracks == nullptr) {
    maxTracks = numberOfTracks;
    tracks = new string[maxTracks];
  }
}

/***************************************************
 Funtion: getMaxTracks
 Inputs: None
 Outputs: maxTracks (integer)
 Purpose: This function returns the maximum number of tracks
 that can be stored for this CD.
***************************************************/
int CD::getMaxTracks() {
  return maxTracks;
}

/***************************************************
 Funtion: getNumTracks
 Inputs: None
 Outputs: numTracks (integer)
 Purpose: This function returns the current number of tracks
 stored for this CD.
***************************************************/
int CD::getNumTracks() {
  return numTracks;
}

/***************************************************
 Funtion: getAllTracks
 Inputs: None
 Outputs: vector of track names (vector<string>)
 Purpose: This function returns a vector containing all
 track names for this CD.
***************************************************/
vector<string> CD::getAllTracks() {
  vector<string> trackList;
  // Loop through all tracks and add them to the vector
  for (int i = 0; i < numTracks; i++) {
    trackList.push_back(tracks[i]);
  }
  return trackList;
}

/***************************************************
 Funtion: setTrackName
 Inputs: trackName (string)
 Outputs: True if track was added successfully, false otherwise
 Purpose: This function adds a track name to the tracks array
 if there is space available.
***************************************************/
bool CD::setTrackName(string trackName) {
  // Check if there is space in the tracks array
  if (numTracks < maxTracks && tracks != nullptr) {
    // Add the track name at the current position
    tracks[numTracks] = trackName;
    numTracks++;
    return true;
  }
  // No space available, return false
  return false;
}

/***************************************************
 Funtion: deleteTracks
 Inputs: None
 Outputs: None
 Purpose: This function deallocates the tracks array and
 resets the track counters.
***************************************************/
void CD::deleteTracks() {
  // Deallocate tracks array if it exists
  if (tracks != nullptr) {
    delete[] tracks;
    tracks = nullptr;
  }
  // Reset track counters
  maxTracks = 0;
  numTracks = 0;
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
void findCDRecursive(CD collection[], int collectionSize);
bool recursiveLinearSearchCDs(string title, string artist, CD collection[], int collectionSize, int index);
string toLowerString(string str);

// Edit a CD Functions
void editCD(CD collection[], int collectionSize);
void performEdit(CD* cdToEdit);

// Add Tracks Functions
void addTracks(CD collection[], int collectionSize);

// Delete Tracks Functions
void deleteAllTracks(CD collection[], int collectionSize);

// Math Menu Functions
void mathBreak();
void displayMathMenu();
void evenOdd();
bool isEven(int number);
void primeNumber();
bool isPrime(int number);
void stringReverse();
void recursiveStringReverse(string str, int index);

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
  int MAIN_MENU_MAX_CHOICE = 10;
  enum MainMenuOptions {
    READ_COLLECTION = 1,
    DISPLAY_COLLECTION = 2,
    SORT_COLLECTION = 3,
    FIND_CD = 4,
    FIND_CD_RECURSIVE = 5,
    EDIT_CD = 6,
    ADD_TRACKS = 7,
    DELETE_TRACKS = 8,
    MATH_BREAK = 9,
    QUIT = 10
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
      case FIND_CD_RECURSIVE:
        if (!alreadyReadCollection) {
          displayUnreadCollectionErrMsg();
        } else {
          findCDRecursive(collection, collectionSize);
        }
        break;
      case EDIT_CD:
        if (!alreadyReadCollection) {
          displayUnreadCollectionErrMsg();
        } else {
          editCD(collection, collectionSize);
        }
        break;
      case ADD_TRACKS:
        if (!alreadyReadCollection) {
          displayUnreadCollectionErrMsg();
        } else {
          addTracks(collection, collectionSize);
        }
        break;
      case DELETE_TRACKS:
        if (!alreadyReadCollection) {
          displayUnreadCollectionErrMsg();
        } else {
          deleteAllTracks(collection, collectionSize);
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
  cout << "5. Find CD (Recursive Version)" << endl;
  cout << "6. Edit CD" << endl;
  cout << "7. Add Tracks for a CD" << endl;
  cout << "8. Delete All Tracks for a CD" << endl;
  cout << "9. Math Break" << endl;
  cout << "10. Quit" << endl;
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
  // Variable declarations
  string filename;          // Name of the file to read
  ifstream inputFile;      // Input file stream
  string tempArtist;        // Temporary variable for artist
  string tempTitle;         // Temporary variable for title
  string yearStr;           // Temporary variable for year as string
  int tempYear;             // Temporary variable for year as integer
  int returnCode;           // Return code: 0 for success, 1 for failure
  
  // Get filename from user
  cout << "Please enter the filename of the collection to read: ";
  cin >> filename;
  
  // Open the input file
  inputFile.open(filename);
  
  // Check if file opened successfully
  if (!inputFile) {
    // File could not be opened: display error message
    cout << "Error: Could not open file." << endl;
    waitForUser();
    returnCode = 1;
  } else {
    // File opened successfully: read CDs from file
    collectionSize = 0;
    // Read the first artist line to check if data exists
    getline(inputFile, tempArtist);
    // Continue reading while there's space and more data to read
    while (collectionSize < maxSize && inputFile) {
      // Remove carriage return from artist if present
      removeCarriageReturn(tempArtist);
      
      // Read title from second line
      getline(inputFile, tempTitle);
      // Check if we successfully read the title
      if (inputFile) {
        removeCarriageReturn(tempTitle);
        
        // Read year from third line
        getline(inputFile, yearStr);
        // Check if we successfully read the year
        if (inputFile) {
          removeCarriageReturn(yearStr);
          
          // Convert year string to integer
          tempYear = stoi(yearStr);
          
          // Set the CD object's member variables
          collection[collectionSize].setArtist(tempArtist);
          collection[collectionSize].setTitle(tempTitle);
          collection[collectionSize].setYear(tempYear);
          
          // Increment collection size
          collectionSize++;
          
          // Read the next artist line for the next iteration
          getline(inputFile, tempArtist);
        }
      }
    }
    
    // Close the input file
    inputFile.close();
    
    // Display success message
    cout << "Collection read successfully with " << collectionSize << " CDs." << endl;
    waitForUser();
    returnCode = 0;
  }
  
  // Return the appropriate return code
  return returnCode;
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
    // Display CD information
    cout << left << setw(30) << collection[i].getArtist();
    cout << setw(35) << collection[i].getTitle();
    cout << setw(4) << collection[i].getYear() << endl;
    // Get tracks for this CD and display them if they exist
    vector<string> tracks = collection[i].getAllTracks();
    if (tracks.size() > 0) {
      // Display each track indented and numbered
      for (size_t j = 0; j < tracks.size(); j++) {
        cout << "         " << (j + 1) << ". " << tracks[j] << endl;
      }
    }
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
  // Inform user that sorting is beginning
  cout << "Sorting CD Collection by artist, alphabetically ascending." << endl;
  // Call selection sort function to sort the collection by artist name
  selectionSortArtists(collection, collectionSize);
  // Inform user that sorting is complete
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
  // Store the first CD in a temporary variable
  CD temp = a;
  // Assign the second CD to the first position
  a = b;
  // Assign the temporary (original first CD) to the second position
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
  // Outer loop: find the minimum element for each position starting from the beginning
  for (int start = 0; start < (collectionSize - 1); start++) {
    // Initialize the minimum index and artist for the current position
    minIndex = start;
    minArtist = collection[start].getArtist();
    // Inner loop: search through remaining unsorted elements to find the minimum
    for (int index = (start + 1); index < collectionSize; index++) {
      currentArtist = collection[index].getArtist();
      // Compare current artist with minimum found so far
      if (currentArtist < minArtist) {
        minArtist = currentArtist;
        minIndex = index;
      }
    }
    // Swap the minimum element found with the element at the current start position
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
  // Initialize variables to control the search loop
  char again = 'y';
  string searchTitle;
  string searchArtist;

  do {
    // Get user input for CD search criteria
    system("clear");
    cout << "Find CD" << endl << "--------------------" << endl;
    cout << "Enter the title of the CD you are searching for and then press [Enter]..." << endl;
    cout << "Title: ";
    cin.ignore();
    getline(cin, searchTitle);
    cout << endl << "Enter the artist of the CD you are searching for and then press [Enter]..." << endl;
    cout << "Artist: ";
    getline(cin, searchArtist);

    // Search for CD in the collection using linear search algorithm
    int position = linearSearchCDs(searchTitle, searchArtist, collection, collectionSize);
    if (position == -1) {
      // CD not found: display message to user
      cout << endl << "No matching CD found in collection.";
    } else {
      // CD found: display all information about the CD
      cout << endl << "CD found in position " << position << " in the collection." << endl;
      cout << "Artist: " << collection[position].getArtist() << endl;
      cout << "Title: " << collection[position].getTitle() << endl;
      cout << "Year: " << collection[position].getYear() << endl;
    }

    // Ask user if they want to search for another CD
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
  // Initialize position to -1 (not found) and start searching from index 0
  int position = -1, index = 0;
  // Continue searching through the collection until a match is found or all CDs are checked
  while (position == -1 && index < collectionSize) {
    // Compare the search title and artist (case-insensitive) with the current CD
    if (toLowerString(title) == toLowerString(collection[index].getTitle()) && toLowerString(artist) == toLowerString(collection[index].getArtist())) {
      // Match found: store the index position
      position = index;
    }
    // Move to the next CD in the collection
    index++;
  }
  // Return the position if found, or -1 if not found
  return position;
}

/***************************************************
 Funtion: toLowerString
 Inputs: string address
 Outputs: str (lower case)
 Purpose: makes a whole string lower case.
***************************************************/
string toLowerString(string str) {
  // Loop through each character in the string and convert it to lowercase
  for (char &c : str) {
    c = tolower(c);
  }
  // Return the string with all characters converted to lowercase
  return str;
}

/***************************************************
 Funtion: findCDRecursive
 Inputs: collection (CD array), collectionSize (integer)
 Outputs: None
 Purpose: This function allows the user to find a CD using
 a recursive linear search algorithm.
***************************************************/
void findCDRecursive(CD collection[], int collectionSize) {
  // Initialize variables to control the search loop
  char again = 'y';
  string searchTitle;
  string searchArtist;

  do {
    // Get user input for CD search criteria
    system("clear");
    cout << "Find CD (Recursive Version)" << endl << "--------------------" << endl;
    cout << "Enter the title of the CD you are searching for and then press [Enter]..." << endl;
    cout << "Title: ";
    cin.ignore();
    getline(cin, searchTitle);
    cout << endl << "Enter the artist of the CD you are searching for and then press [Enter]..." << endl;
    cout << "Artist: ";
    getline(cin, searchArtist);

    // Search for CD in the collection using recursive linear search algorithm
    bool found = recursiveLinearSearchCDs(searchTitle, searchArtist, collection, collectionSize, 0);
    if (!found) {
      // CD not found: display message to user
      cout << endl << "No matching CD found in collection.";
    } else {
      // CD found: display message to user
      cout << endl << "CD found in the collection." << endl;
    }

    // Ask user if they want to search for another CD
    cout << "Would you like to find another CD? (Y/N)";
    cin >> again;
    system("clear");
  } while (tolower(again) == 'y');
}

/***************************************************
 Funtion: recursiveLinearSearchCDs
 Inputs: title (string), artist (string), collection (CD array), 
         collectionSize (integer), index (integer - current position in array)
 Outputs: true if CD is found, false otherwise
 Purpose: This function performs a recursive linear search on the CD array
 for a match to an input title and artist name.
***************************************************/
bool recursiveLinearSearchCDs(string title, string artist, CD collection[], int collectionSize, int index) {
  // Base case: if we've searched through the entire collection, CD not found
  if (index >= collectionSize) {
    return false;
  }
  // Base case: if current CD matches the search criteria, CD found
  if (toLowerString(title) == toLowerString(collection[index].getTitle()) && 
      toLowerString(artist) == toLowerString(collection[index].getArtist())) {
    return true;
  }
  // Recursive case: check the next CD in the collection
  return recursiveLinearSearchCDs(title, artist, collection, collectionSize, index + 1);
}


// Edit a CD Function Definitions vvvvv
/***************************************************
 Funtion: editCD
 Inputs: collection (CD array), collectionsSize (integer length of collection)
 Outputs: None
 Purpose: This function allows the user to edit a CD. 
***************************************************/
void editCD(CD collection[], int collectionSize) {
  // Initialize variable to control the search and edit loop
  char again = 'y';
  string searchTitle;
  string searchArtist;

  do {
    // Get user input for which CD to edit
    system("clear");
    cout << "Edit CD" << endl << "--------------------" << endl;
    cout << "Enter the title of the CD you'd like to edit and then press [Enter]..." << endl;
    cout << "Title: ";
    cin.ignore();
    getline(cin, searchTitle);
    cout << endl << "Enter the artist of the CD you'd like to edit and then press [Enter]..." << endl;
    cout << "Artist: ";
    getline(cin, searchArtist);

    // Search for the CD in the collection using linear search
    int position = linearSearchCDs(searchTitle, searchArtist, collection, collectionSize);
    if (position == -1) {
      // CD not found: display error message
      cout << endl << "No matching CD found in collection.";
    } else {
      // CD found: pass pointer to the CD object to performEdit function
      performEdit(&collection[position]);
    }

    // Ask if user wants to search and edit another CD
    cout << endl << endl << "Would you like to edit another CD? (Y/N)";
    cin >> again;
    system("clear");
  } while (tolower(again) == 'y');
}

/***************************************************
 Funtion: performEdit
 Inputs: cdToEdit (pointer to CD object)
 Outputs: None
 Purpose: This function performs the actual editing of a CD,
 including finding out which fields to edit and getting the values.
***************************************************/
void performEdit(CD* cdToEdit) {
  // Display current CD information
  cout << endl << "CD to edit found in the collection." << endl;
  cout << "Artist: " << cdToEdit->getArtist() << endl;
  cout << "Title: " << cdToEdit->getTitle() << endl;
  cout << "Year: " << cdToEdit->getYear() << endl;
  
  // Ask user which fields they want to edit
  char editArtist, editTitle, editYear;
  string newArtist;
  string newTitle;
  int newYear;

  // Ask if user wants to edit the artist field
  cout << endl << "Would you like to edit the artist? (Y/N): ";
  cin >> editArtist;
  if (tolower(editArtist) == 'y') {
    cout << "New Artist: ";
    cin.ignore();
    getline(cin, newArtist);
    cdToEdit->setArtist(newArtist);
  }

  // Ask if user wants to edit the title field
  cout << endl << "Would you like to edit the title? (Y/N): ";
  cin >> editTitle;
  if (tolower(editTitle) == 'y') {
    cout << "New Title: ";
    cin.ignore();
    getline(cin, newTitle);
    cdToEdit->setTitle(newTitle);
  }

  // Ask if user wants to edit the year field
  cout << endl << "Would you like to edit the year? (Y/N): ";
  cin >> editYear;
  if (tolower(editYear) == 'y') {
    cout << "New Year: ";
    cin >> newYear;
    cdToEdit->setYear(newYear);
  }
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
  int MATH_MENU_MAX_CHOICE = 4;
  enum MathMenuOptions {
    EVEN_OR_ODD = 1,
    PRIME_NUMBER = 2,
    STRING_REVERSE = 3,
    END_MY_MATH_BREAK = 4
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
       case STRING_REVERSE:
         stringReverse();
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
  cout << "3. String Reverse" << endl;
  cout << "4. End My Math Break" << endl;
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

/***************************************************
 Funtion: stringReverse
 Inputs: None
 Outputs: None
 Purpose: This function reads a string from the user and
 calls a recursive function to print it in reverse order.
***************************************************/
void stringReverse() {
  string inputString;
  // Clear any leftover input from menu choice
  cin.ignore();
  do {
    system("clear");
    cout << "String Reverse" << endl << "--------------" << endl;
    cout << "Enter a string (or press [Enter] without entering a string to quit): ";
    getline(cin, inputString);
    if (!inputString.empty()) {
      cout << "Original string: " << inputString << endl;
      cout << "Reversed string: ";
      // Call recursive function to print string in reverse
      recursiveStringReverse(inputString, 0);
      cout << endl;
      cout << "Press enter to continue...";
      cin.get();
    }
  } while (!inputString.empty());
}

/***************************************************
 Funtion: recursiveStringReverse
 Inputs: str (string to reverse), index (integer - current position in string)
 Outputs: None
 Purpose: This function recursively prints a string in reverse order.
***************************************************/
void recursiveStringReverse(string str, int index) {
  // Base case: if we've reached the end of the string, return
  if (index >= static_cast<int>(str.length())) {
    return;
  }
  // Recursive case: process the rest of the string first, then print current character
  recursiveStringReverse(str, index + 1);
  // Print the character at the current index (this happens after recursion, so it prints in reverse)
  cout << str[index];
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

// Add Tracks Function Definitions vvvvv

/***************************************************
 Funtion: addTracks
 Inputs: collection (CD array), collectionSize (integer)
 Outputs: None
 Purpose: This function allows the user to add tracks to a CD.
***************************************************/
void addTracks(CD collection[], int collectionSize) {
  // Initialize variable to control the add tracks loop
  char again = 'y';
  string searchTitle;
  string searchArtist;

  do {
    // Get user input for which CD to add tracks to
    system("clear");
    cout << "Add Tracks for a CD" << endl << "--------------------" << endl;
    cout << "Enter the title of the CD you'd like to add tracks to and then press [Enter]..." << endl;
    cout << "Title: ";
    cin.ignore();
    getline(cin, searchTitle);
    cout << endl << "Enter the artist of the CD you'd like to add tracks to and then press [Enter]..." << endl;
    cout << "Artist: ";
    getline(cin, searchArtist);

    // Search for the CD in the collection using linear search
    int position = linearSearchCDs(searchTitle, searchArtist, collection, collectionSize);
    if (position == -1) {
      // CD not found: display error message
      cout << endl << "No matching CD found in collection.";
    } else {
      // CD found: check if it has tracks
      if (collection[position].getNumTracks() == 0) {
        // No tracks exist: ask for maximum number of tracks
        int maxTracks;
        cout << endl << "This CD has no tracks yet." << endl;
        cout << "Enter the maximum number of tracks for this CD: ";
        cin >> maxTracks;
        // Validate input
        while (maxTracks <= 0) {
          cout << "Invalid entry. Please enter a positive number: ";
          cin >> maxTracks;
        }
        // Set the maximum number of tracks (allocates memory)
        collection[position].setMaxTracks(maxTracks);
      }
      
      // Add tracks until user doesn't want to add more or array is full
      char addMore = 'y';
      string trackName;
      // Continue adding tracks while user wants to and there's space
      while (tolower(addMore) == 'y' && collection[position].getNumTracks() < collection[position].getMaxTracks()) {
        cout << endl << "Enter track name: ";
        cin.ignore();
        getline(cin, trackName);
        // Add track to the CD
        if (collection[position].setTrackName(trackName)) {
          cout << "Track added successfully." << endl;
        } else {
          cout << "Error: Could not add track." << endl;
        }
        // Check if there's still space for more tracks
        if (collection[position].getNumTracks() < collection[position].getMaxTracks()) {
          cout << "Would you like to add another track? (Y/N): ";
          cin >> addMore;
        } else {
          // Array is full
          cout << "Maximum number of tracks reached." << endl;
          addMore = 'n';
        }
      }
      // Inform user if they tried to add more tracks but array was full
      if (addMore == 'y' && collection[position].getNumTracks() >= collection[position].getMaxTracks()) {
        cout << "Maximum number of tracks reached. Cannot add more tracks." << endl;
      }
    }

    // Ask if user wants to add tracks to another CD
    cout << endl << "Would you like to add tracks to another CD? (Y/N): ";
    cin >> again;
    system("clear");
  } while (tolower(again) == 'y');
}

// Delete Tracks Function Definitions vvvvv

/***************************************************
 Funtion: deleteAllTracks
 Inputs: collection (CD array), collectionSize (integer)
 Outputs: None
 Purpose: This function allows the user to delete all tracks from a CD.
***************************************************/
void deleteAllTracks(CD collection[], int collectionSize) {
  // Initialize variable to control the delete tracks loop
  char again = 'y';
  string searchTitle;
  string searchArtist;

  do {
    // Get user input for which CD to delete tracks from
    system("clear");
    cout << "Delete All Tracks for a CD" << endl << "--------------------" << endl;
    cout << "Enter the title of the CD you'd like to delete tracks from and then press [Enter]..." << endl;
    cout << "Title: ";
    cin.ignore();
    getline(cin, searchTitle);
    cout << endl << "Enter the artist of the CD you'd like to delete tracks from and then press [Enter]..." << endl;
    cout << "Artist: ";
    getline(cin, searchArtist);

    // Search for the CD in the collection using linear search
    int position = linearSearchCDs(searchTitle, searchArtist, collection, collectionSize);
    if (position == -1) {
      // CD not found: display error message
      cout << endl << "No matching CD found in collection.";
    } else {
      // CD found: check if it has tracks
      if (collection[position].getNumTracks() == 0) {
        // No tracks to delete
        cout << endl << "This CD has no tracks to delete." << endl;
      } else {
        // Delete all tracks using the deleteTracks method
        collection[position].deleteTracks();
        cout << endl << "All tracks have been deleted from this CD." << endl;
      }
    }

    // Ask if user wants to delete tracks from another CD
    cout << endl << "Would you like to delete tracks from another CD? (Y/N): ";
    cin >> again;
    system("clear");
  } while (tolower(again) == 'y');
}
