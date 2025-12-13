/*********************************************************************/
/* Lab 2                                                             */
/* This program diplays a main menu of options to manage a small CD  */
/* collection with the following options:                            */
/*       1. Read Collection                                          */
/*       2. Display Collection                                       */
/*       3. Sort Collection                                          */
/*       4. Find a CD                                                */
/*       5. Edit a CD                                                */
/*       6. Math Break                                               */
/*       7. Quit                                                     */
/*                                                                   */
/* It will be implemented in stages.                                 */
/* This stage has the following optiions implemented:                */
/*       1. Read Collection                                          */
/*       2. Display Collection                                       */
/*       3. Sort Collection (stub)                                   */
/*       4. Find a CD (stub)                                         */
/*       5. Edit a CD (stub)                                         */
/*       6. Math Break                                               */
/*       7. Quit                                                     */
/*                                                                   */
/* Math Break has its own menu:                                      */
/*       1. Even or Odd                                              */
/*       2. Prime Number                                             */
/*       3. Quit                                                     */
/*********************************************************************/
#include <iostream>
#include <fstream>
#include <iomanip>
#include <math.h>

using namespace std;

/**************************************************/
/* CD Class Decclaration                          */
/* Private member variables:                      */
/*      artist			CD artist                 */
/*      title			CD title                  */
/*      yearReleased	Year CD was released      */
/* Public member functions:                       */
/*     Mutators:                                  */
/*      setArtist                                 */
/*      setTitle                                  */
/*      setYearReleased                           */
/*    Accessors:                                  */
/*		getArtist                                 */
/*		getTitle                                  */
/*		getYearReleased                           */
/**************************************************/
class CD
{
	private:
		string 	artist,			// CD artist
				title;			// CD title
		int		yearReleased;	// Year CD was released
		
	public:
		CD();
		// Mutators
		void setArtist(string);
		void setTitle(string);
		void setYearReleased(int);
		
		// Accessors
		string getArtist();
		string getTitle();
		int getYearReleased();
};

CD::CD()
{
	artist = "";
	title = "";
	yearReleased = 0;
}

void CD::setArtist(string a)
{ artist = a; }

void CD::setTitle(string t)
{ title = t; }

void CD::setYearReleased(int y)
{ yearReleased = y; }

string CD::getArtist()
{ return artist; }

string CD::getTitle()
{ return title; }

int CD::getYearReleased()
{ return yearReleased; }

// Function prototypes
int getMainMenuOption();
int readCollection(CD []);
void displayCollection(CD [], int);
void sortCollection(CD [], int);
void findCD(CD [], int);
void editCD(CD [], int);
void mathBreak();
int getMathBreakOption();
void evenOdd();
void primeNumber();
int getPositiveInt();
int isEven(int);
int isPrime(int);

// Global constants
const int	MAX_CDS = 35;	// Number of CDs in collection
const int	READ = 1,		// Menu option for Read Collection
 	 		DISPLAY = 2,	// Menu option for Display Collection
			SORT = 3,		// Menu option for Sort Collection
			FIND = 4,		// Menu option for Find a CD	
			EDIT = 5,		// Menu option for Edit a CD
			MATH = 6,		// Menu option for Math Break
			QUIT = 7;		// Menu option for Quit

int main()
{
    // Variable Declarations
    CD albums[MAX_CDS];		// array to hold the CD objects
    int numCDs = 0;			// number of cds in the file
    int option;				// option returned by function
        
	// Get the first option
    option = getMainMenuOption();
    
    // Continue to display the main menu
    // until user chooses to quit
    while (option != QUIT)
    {
    	switch (option)
    	{
    		case READ:
    			// Read the collection option
    			numCDs = readCollection(albums);
    			break;
    		case DISPLAY:
    			// Display the collection option
    			if (numCDs)
    				displayCollection(albums, numCDs);
    			else
    				cout << "\n*** Must read collection first ***\n";
    			break;
    		case SORT:
    			// Display the collection option
    			if (numCDs)
    				sortCollection(albums, numCDs);
    			else
    				cout << "\n*** Must read collection first ***\n";
    			break;
    		case FIND:
    			// Display the collection option
    			if (numCDs)
    				findCD(albums, numCDs);
    			else
    				cout << "\n*** Must read collection first ***\n";
    			break;
    		case EDIT:
    			// Display the collection option
    			if (numCDs)
    				editCD(albums, numCDs);
    			else
    				cout << "\n*** Must read collection first ***\n";
    			break;
    		case MATH:
    			// Math Break option
    			mathBreak();
    			break;
    	}
    		
    	// Get the next option
    	option = getMainMenuOption();
    
    } // end while option is not quit
    
} // end main

/*****************************************************/
/* Function:   getMainMenuOption                     */
/* Inputs:     none                                  */
/* Outputs:    a valid user option                   */
/* Purpose:    This function displays a menu, reads  */
/*             the user's option, validates          */
/*             and returns it.                       */
/*             Menu options:                         */
/*             1. Display Test CD                    */
/*             1. Math Break                         */
/*             2. Quit                               */
/*****************************************************/
int getMainMenuOption()
{
	// Variable Declarations
    int option;				// option entered by user
    

    // Display main menu
    cout << "\n*************\n";
    cout << "Main Menu\n";
    cout << "-----------\n";
    cout << "1. Read Collection\n";
    cout << "2. Display Collection\n";
    cout << "3. Sort Collection\n";
    cout << "4. Find a CD\n";
    cout << "5. Edit a CD\n";
    cout << "6. Math Break\n";
    cout << "7. Quit\n";
    
    // Read the first option
    cout << "Option: ";
    cin >> option;
    
    // Validate the option
    while (option < READ || option > QUIT)
    {
    	cout << "Invalid option - try again\n";
    	cin >> option;
    }
		    
	// Return the valid option
	return option;
	
} // end getMainMenuOption()

/**************************************************************/
/* Function:	readCollection                                */
/* Inputs:		Array of CD objects                           */
/* Outputs:		The number of CDs read                        */
/* Description:	This function reads 10 records out of a file  */
/*           	and stores them in an array of CD objects.    */
/**************************************************************/
int readCollection(CD cds[])
{
	ifstream inputFile;			// Input file
	string	artist,				// CD artist
			title;				// CD title
	int		year;				// Year CD was released
	int     i=0;
	
	// Open the file     
    inputFile.open("cd.txt");

	// If file opened
	if (inputFile)
    {
		// Read records
		
		while (getline(inputFile, artist))
		{
			// Read the artist, title and year released
			//getline(inputFile, artist);
			getline(inputFile, title);
			inputFile >> year;
			// Move past the newline that was not
			// processed when year was read
			inputFile.ignore(100, '\n');
			
			//cout << "\n    ***** " << artist << "\n" << title << "\n" << year << endl << endl;
			
			// Set the member variables
			cds[i].setArtist(artist);
			cds[i].setTitle(title);
			cds[i].setYearReleased(year);
		
			i++;
        } // end for
        
        // Close the input file
        inputFile.close();
        cout << "\nCD collection has been read\n\n";
        
    } // end if input file opened
    else
    	cout << "Error: Could not open input file\n";
    
	// Return the number of CDs read from file	
    return i;
    	
} // end readCollection()

/*************************************************************/
/* Function:	displayCollection                            */
/* Inputs:		Array of CD objects, number of CDs           */
/* Outputs:		none                                         */
/* Description:	This function displays the collection of 10  */
/*           	CDs stored in an array of CD objects.        */
/*************************************************************/
void displayCollection(CD cds[], int count)
{
	// Display title
	cout << "\n\nCD COLLECTION\n";
	cout << "-------------\n";
	
	// Display column headings
	cout << left << setw(30) << "Artist" << setw(35) << "Title" 
		 << setw(10) << "Year Released\n";
	cout << left << setw(30) << "------" << setw(35) << "-----"
	 	 << setw(10) << "-------------\n";
		 
	// Display the CDs
	for(int i = 0; i < count; i++)
		cout << left << setw(30) << cds[i].getArtist() 
		     << left << setw(35) << cds[i].getTitle() 
			 << left << setw(10) << cds[i].getYearReleased() << endl;
			 
} // end displayCollection()

/*************************************************************/
/* Function:	sortCollection                               */
/* Inputs:		Array of CD objects, number of CDs           */
/* Outputs:		none                                         */
/* Description:	Not yet implemented                          */
/*************************************************************/
void sortCollection(CD cds[], int count)
{
	cout << "\nSort CD not yet implemented\n";
	
} // end sortCD()

/*************************************************************/
/* Function:	findCD                                       */
/* Inputs:		Array of CD objects, number of CDs           */
/* Outputs:		none                                         */
/* Description:	Not yet implemented                          */
/*************************************************************/
void findCD(CD tunes[], int count)
{
	cout << "\nFind CD not yet implemented\n";
} // end findCD()

/*************************************************************/
/* Function:	editCD                                       */
/* Inputs:		Array of CD objects, number of CDs           */
/* Outputs:		none                                         */
/* Description:	Not yet implemented                          */
/*************************************************************/
void editCD(CD cds[], int count)
{
	cout << "\nEdit CD not yet implemented\n";
} // end editCD()

/*****************************************************/
/* Function:   mathBreak                             */
/* Inputs:     none                                  */
/* Outputs:    none                                  */
/* Purpose:    This function displays a menu, reads  */
/*             the user's option and plays the game. */
/*             Menu options:                         */
/*             1. Even or Odd                        */
/*             2. Prime Number                       */
/*             3. Quit                               */
/*****************************************************/
void mathBreak()
{	
    // Variable Declarations
	int option;				// option entered by user
	
	// Get the first option
	option = getMathBreakOption();
    	
	// Check for option to quit
	while(option != 3)
	{
		switch (option)
		{
			case 1:		// Even or Odd
				evenOdd();
				break;
			case 2:		// Prime Number
				primeNumber();
				break;
				
		} // end switch
		
		// Get the next option	
		option = getMathBreakOption();
			
	} // end while option is not quit
		
} // end mathBreak()

/*****************************************************/
/* Function:   getMathBreakOption                    */
/* Inputs:     none                                  */
/* Outputs:    a valid user option                   */
/* Purpose:    This function displays a menu, reads  */
/*             the user's option, validates          */
/*             and returns it.                       */
/*             Menu options:                         */
/*             1. Math Break                         */
/*             2. Quit                               */
/*****************************************************/
int getMathBreakOption()
{
	// Variable Declarations
    int option;				// option entered by user
    
	do
	{
		// Display main menu
    	cout << "\n***************\n";
		cout << "Math Break Menu\n";
		cout << "---------------\n";
    	cout << "1. Even or Oddk\n";
    	cout << "2. Prime Number\n";
    	cout << "3. Quit\n";
    	
        // Read the option
        cout << "Option: ";
    	cin >> option;
    	
    	// Display error message for invalid options
    	if ((option < 1) || (option > 3))
			cout << "Invalid option\n\n";
			
	} while ((option < 1) || (option > 3));
	
	return option;
	
} // end getMathBreakOption()

/*****************************************************/
/* Function:   evenOdd                               */
/* Inputs:     none                                  */
/* Outputs:    none                                  */
/* Purpose:    This function prompts the user for a  */
/*             positive integer and displays a       */
/*             message identifying whether the int   */
/*             is even or odd.                       */ 
/*****************************************************/
void evenOdd()
{
	// Variable Declarations
	int num;	// User input
	
	// Display heading for the game
	cout << "\n     Even or Odd\n";
	cout << "********************\n";
	
	// Read first integer
    num = getPositiveInt();
    
    // Continue to ask for numbers 
    // until the user enters zero
    while (num > 0)
    {
    	// Identify whether the number
    	// is even or odd
    	if (isEven(num))
    		cout << num << " is even\n";
    	else
    		cout << num << " is odd\n";
    		
    	// Read next integer
    	num = getPositiveInt();
		
	} // end while number is > 0
	
} // end evenOdd()

/*****************************************************/
/* Function:   isEven                                */
/* Inputs:     integer to be tested                  */
/* Outputs:    1 if even, 0 if odd                   */
/* Purpose:    This function takes one integer input */
/*             and determines if it is even or odd . */
/*****************************************************/
int isEven(int number)
{
	// return 1(true) if number is even
	// or 0(false) if the number is odd
	return !(number % 2);
}

/*****************************************************/
/* Function:   primeNumber                           */
/* Inputs:     none                                  */
/* Outputs:    none                                  */
/* Purpose:    This function prompts the user for a  */
/*             positive integer and displays a       */
/*             message identifying whether the int   */
/*             is prime or not.                      */ 
/*****************************************************/
void primeNumber()
{
	// Variable Declarations
	int num;	// User input
	
	cout << "\n     Prime Number\n";
	cout << "********************\n";
	
	// Read first integer
    num = getPositiveInt();
    
    while (num > 0)
    {
    	// Prime numbers start at 2
    	if (num == 1)
    		cout << "Prime numbers start at 2\n";
    	else if (isPrime(num))
    		cout << num << " is prime\n";
    	else
    		cout << num << " is not prime\n";
    		
    	// Read next integer
    	num = getPositiveInt();
		
	} // end while num > 0
	
} // end primeNumber()

/*****************************************************/
/* Function:   isPrime                               */
/* Inputs:     integer to test                       */
/* Outputs:    1 if prime, 0 if not prime            */
/* Purpose:    This function takes one integer input */
/*             and determines if it is prime or not. */
/*****************************************************/
int isPrime(int number)
{
    // Variable declarations
    int limit,  // Upper limit for loop
        i;		// Loop control variable
    
    // Set the limit for the loop -
    // No need to interate through all the numbers
    // between 2 and the number.
    // This makes the loop more efficient.
    limit = sqrt(number) + 1;
    
    // See if any nmber between 2 and 
    // the square root of the number
    // evenly divides into the number
    for(i=2; (i < limit) && (number % i); i++);
    
    // If 'i' reaches the value of number,
    // it is prime; any value of 'i'
    // less than that means it is not prime.
    return !(i<limit);
} // end isPrime()

/*****************************************************/
/* Function:   getPositiveInt                        */
/* Inputs:     none                                  */
/* Outputs:    a positive integer                    */
/* Purpose:    This function returns a positive      */
/*             integer > 0                           */
/*****************************************************/
int getPositiveInt()
{
	// Variable declarations
	int num;	// user input
	
	// Read integer
    cout << "Enter a positive integer or 0 to quit: ";
    cin >> num; 
    
    // Validate the input
    // numbers must be 0 or larger
    while(num < 0)
    {
    	cout << "Invalid input; must be 0 or larger\n";
    	cout << "Enter a positive integer or 0 to quit: ";
    	cin >> num;
	} // end while input is invalid
	
	// Return valid input
	return num;
	
} // end getPositiveInt()
