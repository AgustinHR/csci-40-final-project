/*
========================================================================
  Project: CSCI-40 Final Project
  Authors: Agustin Hernandez Reynoso & Erik Lerma 
  Version: 4.0 
  Date: September 2022 - December 2022 
  Description: This program is a movie review and movie ticket reservation
  program it will ask the user if they want to enter a movie review or
  reserve some seats for a movie and will guide the user to what to input
========================================================================
*/

#include "ClassFiles/Movies.h"
#include "ClassFiles/User.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

/*-----------------------------------------------
Defined the functions we are using at the top
so we can apply them at the bottom of the program
-------------------------------------------------*/
void mainMenu();
float calculatingPrice(int, int);
void movieTicketService();
void movieReviews(vector<Movie> &library);
void seatMenu(int, string &, string, string);
void printSeatingChart(string seatAvailable[5][5]);
void userChoice();
void checkPoint(string);
void accessMovieInformation(vector<string> information);
string accessingTimeSlots(vector<string>, int, string);

int main() {

  mainMenu();

  return 0;
}

/*--------------------------------------------------------------------
Program Executes & Welcomes User //FUNCTION
---------------------------------------------------------------------*/
void mainMenu() {
  string decision;
  vector<Movie> library;

  system("cls");

  cout << "-------------------------------- Welcome "
          "------------------------------------"
       << endl;
  cout << "Thank you for choosing our service! You will now have the ability "
          "to\nbook some reservation tickets for an upcoming movie or if that is not "
          "what\nyou looking for you can also give your own review about a "
          "recent movie\nyou have watched. Down below you should be able to "
          "choose the option you like\n";
  cout << "--------------------------------------------------------------------"
          "----------"
       << endl;
  cout << "1. Leave A Movie Review\n2. Reserve Movie Tickets" << endl;
  cout << "--------------------------------------------------------------------"
          "----------"
       << endl;

  cout << "Enter 1 or 2 To Continue" << endl;
  cin >> decision;
  cin.ignore();
  /*------------------------------------
  Checks if the user inputed 1 or 2 and
  if they didnt the program will prompt
  the user to input a valid number until
  a valid number is inputted
  -----------------------------------*/
  while (decision != "1" && decision != "2") {
    cout << "Please enter a valid number" << endl;
    cin >> decision;
    cin.ignore();
  }

  system("cls");

  if (decision == "1") {
    movieReviews(library);
  } else {
    movieTicketService();
  }
}

/*----------------------------
Calculates price for movie tickets
-----------------------------*/

float calculatingPrice(int adults, int kids) {
  return (adults * 12) + (kids * 8);
}

/*-------------------------------------------------
Gets users movie reviews and sets them into a file
---------------------------------------------------*/

void movieReviews(vector<Movie> &library) {

  fstream Myfile;
  Movie movies;
  float Rating;
  string Review;
  string movieTitle;
  string designChoice;
  int count = 1;
  string valid = "1";
  float sum = 0;
  float averageRating;
  string fileName;

  cout << "First name the file that your reviews will be outputted in" << endl;
  getline(cin >> ws, fileName);
  system("cls");

  Myfile.open("MovieReviews/"+fileName + ".txt", ios::out);

  do {
    cout << "Movie #" << count << endl;

    cout << "Now enter the movie you would like to rank and review" << endl;
    getline(cin >> ws, movieTitle);
    movies.setTitle(movieTitle);

    cout << "\nOn a scale from 0 - 10 what would you rate the movie?" << endl;
    

    /*--------------------------------------------------------------------
    Handles input that does not relate to one of the options the user is given
    ---------------------------------------------------------------------*/
    while(!(cin >> Rating)){
      cout << "Please enter a valid number" << endl;                        
      cin.clear();
      cin.ignore(123, '\n');
      
    }
    
    movies.setRating(Rating);

    cout << "\nYour review about the movie." << endl;
    getline(cin >> ws, Review);
    movies.setReview(Review);
    library.push_back(movies);

    cout << "\nWould you like to enter another movie, if yes enter 1, -1 to "
            "exit and print your movies"
         << endl;
    cin >> valid;

    /*--------------------------------------------------------------------
    Handles input that does not relate to one of the options the user is given
    ---------------------------------------------------------------------*/
    while (valid != "1" && valid != "-1") {
      cout << "enter a valid number" << endl;
      cin >> valid;
    }

    if (valid == "1") {
      count += 1;
    }

    system("cls");

  } while (valid != "-1");

  system("cls");

  /*--------------------------------------------------------------------
  Program will give the user the ability to choose the type of design they
  desire and will be printed in a text file.
  ---------------------------------------------------------------------*/

  cout << "Design #1: " << endl << library[0].print1() << endl;
  cout << "Design #2: " << endl << library[0].print2() << endl;
  cout << "Design #3: " << endl << library[0].print3() << endl;

  cout << "\nPlease pick a design you would like to apply to all reviews "
          "(input the design number)"
       << endl;
  cin >> designChoice;

  /*--------------------------------------------------------------------
  Handles input that does not relate to one of the options the user is given
  ---------------------------------------------------------------------*/
    
  while (designChoice != "1" && designChoice != "2" && designChoice != "3") {
     cout << "Please enter a valid number 1,2, or 3" << endl;
     cin >> designChoice;
   }

  /*------------------------------------------------------
  Outputs the movie reviews with the design the user picked
  in the file they named
  --------------------------------------------------------*/

  if (designChoice == "1") {
    for (int i = 0; i < library.size(); i++) {
      string data;
      data = library[i].print1();
      Myfile << data;
      cout << endl;
    }
  } else if (designChoice == "2") {
    for (int i = 0; i < library.size(); i++) {
      string data;
      data = library[i].print2();
      Myfile << data;
      cout << endl;
    }
  } else {
    for (int i = 0; i < library.size(); i++) {
      string data;
      data = library[i].print3();
      Myfile << data;
      cout << endl;
    }
  }
  /*--------------------------------------------------------------------------
  Gets the average rating of all the reviews and then outputs it into the file
  ----------------------------------------------------------------------------*/
  for (int i = 0; i < library.size(); i++) {
    sum += library[i].getRating();
  }

  averageRating = sum / library.size();
  Myfile << "Average Rating: " << setprecision(2) << fixed << averageRating;
  Myfile.close();

  system("cls");

  cout << "Your movie reviews are now in the text file called " << fileName << ".txt in the MovieReviews folder!" << endl;

  /*-------------------------------------------------------------------
  Asks the user if they want to go to the main menu or exit the program
  ---------------------------------------------------------------------*/
  userChoice();
}

/*-------------------------------------------------------------------------------
movieTicketService() Function simply runs the part
of the program that gives the user the ability to start seeing the
movies avalible and completing the transaction.
---------------------------------------------------------------------------------*/

void movieTicketService() {
  fstream myFile;
  ifstream movieFile;
  ifstream descriptionFile;
  ifstream timeFile;

  string currentTitle;
  string currentDescription;
  string currentTimeSlot;

  vector<string> movieTitles;
  vector<string> movieDescriptions;
  vector<string> movieTimeSlots;

  int const SIZE = 7;

  // string upComingMovies[SIZE][3] = {};
  string userFullName;
  string movieChosen;
  string timeSlotChosen;
  string userResponse;
  string seatsChosen = "";

  int numberOfAdults;
  int numberOfKids;
  int totalTickets = 0;
  int movieStrToInt;
  string finalCheckPoint;

  /*--------------------------------------------------------------------
  Handles Opening & Closing Files
  ---------------------------------------------------------------------*/

  movieFile.open("MovieInformation/movieTitle.txt");
  descriptionFile.open("MovieInformation/movieDescription.txt");
  timeFile.open("MovieInformation/movieTimes.txt");

  while (!movieFile.fail() && !descriptionFile.fail() && !timeFile.fail()) {
    getline(movieFile, currentTitle);
    movieTitles.push_back(currentTitle);

    getline(descriptionFile, currentDescription);
    movieDescriptions.push_back(currentDescription);

    getline(timeFile, currentTimeSlot);
    movieTimeSlots.push_back(currentTimeSlot);
  }

  movieFile.close();
  descriptionFile.close();
  timeFile.close();

  /*--------------------------------------------------------------------
  Decided to use an object instance in order to store the users input
  giving us the ability to access the Users Data throughout our program
  ---------------------------------------------------------------------*/
  User userInformation;
  cout << "Before Proceeding Please Enter Your Full Name: ";
  getline(cin >> ws, userFullName);

  userInformation.setName(userFullName);

  system("cls");

  cout << "--------------------------------------------------------------------"
          "----------\n";
  cout << "Movies Currently Playing\n";
  cout << "--------------------------------------------------------------------"
          "----------\n";

  accessMovieInformation(movieTitles);

  cout << "--------------------------------------------------------------------"
          "----------"
       << endl;

  cout << "Please enter a movie number " << endl;
  cin >> movieChosen;

  /*--------------------------------------------------------------------
  Handles input that does not relate to one of the options the user is given
  ---------------------------------------------------------------------*/
  while (movieChosen != "1" && movieChosen != "2" && movieChosen != "3" &&
         movieChosen != "4" && movieChosen != "5" && movieChosen != "6" &&
         movieChosen != "7") {
    cout << "Enter a valid number" << endl;
    cin >> movieChosen;
  }

  movieStrToInt = stoi(movieChosen);

  system("cls");
  /*-----------------------------
  Checks how many availalbe seats
  there are left in each theater
  -----------------------------*/
  fstream file;
  fstream file2;
  fstream file3;
  
  file.open("MovieSeats/" + movieChosen + "a" + ".txt");
  file2.open("MovieSeats/" + movieChosen + "b" + ".txt");
  file3.open("MovieSeats/" + movieChosen + "c" + ".txt");
  
  int sum = 25;
  
  for (int i = 0; i < 25; i++) {
    string num;
    file >> num;

    if (num == "**")
      sum -= 1;
  }
  
  file.close();

  int sum2 = 25;
  
  for (int i = 0; i < 25; i++) {
    string num;
    file2 >> num;

    if (num == "**")
      sum2 -= 1;
  }
  file2.close();

  int sum3 = 25;
  for (int i = 0; i < 25; i++) {
    string num;
    file3 >> num;

    if (num == "**")
      sum3 -= 1;
  }
  file3.close();

  /*--------------------------------------------------------------------
  Accesses Movie Information
  ---------------------------------------------------------------------*/
  cout << "MOVIE CHOSEN: " << movieTitles[movieStrToInt - 1] << endl << endl;
  // User information being stored
  userInformation.setTitleChosen(movieTitles[movieStrToInt - 1]);
  cout << "MOVIE DESCRIPTION: ";
  cout << movieDescriptions[movieStrToInt - 1] << endl << endl;
  cout << "TIME SLOTS AVAILABlE: ";
  cout << movieTimeSlots[movieStrToInt - 1] << endl << endl;
  
  /*--------------------------------------------------------------
  Lets the user know how many seats there are left in each theater
  ----------------------------------------------------------------*/
  cout << "SEATS AVAIlABlE FOR THEATER a: " << sum << endl;
  cout << "SEATS AVAIlABlE FOR THEATER b: " << sum2 << endl;
  cout << "SEATS AVAIlABlE FOR THEATER c: " << sum3 << endl;
  

  cout << "--------------------------------------------------------------------"
          "----------\n";
  /*--------------------------------------------------------------------
  Asking use if they would like to proceed
  ---------------------------------------------------------------------*/

  cout << "If You Enter (N) Takes You Back To The Main Menu\n";
  cout << "If You Enter (Y) you will continue with your reservation" << endl << endl;
  cout << "Would You Still Like To Buy Tickets?: ( Y / N): ";
  cin >> userResponse;
  transform(userResponse.begin(), userResponse.end(), userResponse.begin(),
            ::toupper);
  /*--------------------------------------------------------------------
  Handles input that does not relate to one of the options the user is given
  ---------------------------------------------------------------------*/
  while (userResponse != "Y" && userResponse != "N") {
    cout << "You entered a invalid letter please pick a valid one\n";
    getline(cin >> ws, userResponse);
    transform(userResponse.begin(), userResponse.end(), userResponse.begin(),
              ::toupper);
  }

  /*--------------------------------------------------------
  Handles the users input on whether they decide to buy the
  movie tickets
  ---------------------------------------------------------*/

  if (userResponse == "Y") {

    //system("cls");
    //cout << movieTimeSlots[movieStrToInt - 1] << endl << endl;

    cout << "\nChoose time slot from above (a, b, or c)\n";
    cin >> timeSlotChosen;
    transform(timeSlotChosen.begin(), timeSlotChosen.end(),
              timeSlotChosen.begin(), ::tolower);

    /*--------------------------------------------------------------------
    Handles input that does not relate to one of the options the user is given
    ---------------------------------------------------------------------*/
    while (timeSlotChosen != "a" && timeSlotChosen != "b" &&
           timeSlotChosen != "c") {
      cout << "Please enter a valid timeslot (a, b, or c)" << endl;
      cin >> timeSlotChosen;
      timeSlotChosen = timeSlotChosen;
      transform(timeSlotChosen.begin(), timeSlotChosen.end(),
                timeSlotChosen.begin(), ::tolower);
    }
    /*---------------------------------------------------------------------
    When the user selects a,b, or c it will go to the next console screen 
    and output the number of seats available for that theater with the integer
    outputSum
    -----------------------------------------------------------------------*/
    int outputSum;
    string testt1 = timeSlotChosen;
  
    if (testt1 == "a"){
      outputSum = sum;
    }
    else if (testt1 == "b"){
      outputSum = sum2;
    }
    else{
      outputSum = sum3;
    }

    timeSlotChosen = accessingTimeSlots(movieTimeSlots, movieStrToInt, timeSlotChosen);

    // Removes unwanted characters
    for (int i = 0; i < 3; i++) {
      timeSlotChosen[i] = ' ';
    }

    system("cls");

    // User information being stored
    userInformation.setTimeSlot(timeSlotChosen);

    cout << "Time Chosen: " << timeSlotChosen << endl;
    cout << "------------------------------------------------------------------"
            "------------\n";
    cout << "TICKET PRICING\n";
    cout << "Six Tickets Per Reservation\n";
    cout << "--> Adults: $12 each\n--> Kids: $8 each\n";
    cout << "Seats Available: " << outputSum << endl;
    cout << "------------------------------------------------------------------"
            "------------\n";
    cout << "Number Of Adults: " << endl;
    
    
    while(!(cin >> numberOfAdults)){
      cout << "Please enter a number" << endl;                
      cin.clear();
      cin.ignore(123, '\n');
    }

    cout << "Number Of Kids: " << endl;  
    
    while(!(cin >> numberOfKids)){
      cout << "Please enter a number" << endl;             
      cin.clear();
      cin.ignore(123, '\n');
      
    }
  totalTickets = numberOfAdults + numberOfKids;


  /*--------------------------------------------------------------------------------------------------------------
  if the total number of tickets is greater than the number of seats avaailable the user will get notified and a       choice of weather going back to the main menu or to find another movie
  -------------------------------------------------------------------------------------------------------------------*/
  while (totalTickets > outputSum){
    string userDecision;
    cout << "We are sorry but there arent that many available seats for you" << endl << endl;
    cout << "Would you like to go back to the main menu if so enter 1 or to pick another movie if so enter 2? " <<       endl;
    cin >> userDecision;
    
    while (userDecision != "1" && userDecision != "2"){
      cout << "Please enter a valid number" << endl;
      cin >> userDecision;
     
    }

    if (userDecision == "1"){
      mainMenu();
    }
    else{
      system("cls");
      movieTicketService();
    }

    
    
  }

    totalTickets = numberOfAdults + numberOfKids;

    system("cls");

    // User information being stored
    userInformation.setNumberOfTickets(totalTickets);

    cout << "------------------------------------------------------------------"
            "------------\n";
    cout << "Your total would be $"
         << calculatingPrice(numberOfAdults, numberOfKids) << endl;
    cout << "------------------------------------------------------------------"
            "------------\n";
    // User information being stored
    int totalCost = calculatingPrice(numberOfAdults, numberOfKids);
    userInformation.setTotalCost(totalCost);
    cout << "Would you still like to go with this transaction? \n\n( 1 for Yes "
            "| -1 for No (and returns to the main menu)\n\n";
    cout << "WARNING: ONCE YOU ENTER 1 NO REFUNDS\n\n";
    cout << "------------------------------------------------------------------"
            "------------\n";
    cin >> finalCheckPoint;

    while (finalCheckPoint != "1" && finalCheckPoint != "-1") {
      cout << "Please enter a valid number" << endl;
      cin >> finalCheckPoint;
    }

    if (finalCheckPoint == "1") {
      system("cls");
      seatMenu(totalTickets, seatsChosen, movieChosen, testt1);
    } else {
      mainMenu();
    }

  } else {
    mainMenu();
  }
  // User information
  userInformation.setSeats(seatsChosen);
  myFile.open("TicketReservations/" + userInformation.getName() + ".txt",
              ios::out);

  myFile << userInformation.print();
  myFile.close();

  cout << "------------------------------------------------------------------"
          "------------\n";
  cout << "Your Movie Ticket Reservations Are In A New File Under "
          "TicketReservations"
       << endl;
  cout << "------------------------------------------------------------------"
          "------------\n";

  cout << "Remember this is not an actualy reciept you have to pay at the "
          "front at the\ncash register\n";
  cout << "------------------------------------------------------------------"
          "------------\n";
  userChoice();
}

/*---------------------------------------------------
Retreives seating chart from a text file depending on
the movie the user chose and lets the user pick their
seats
----------------------------------------------------*/

void seatMenu(int totalSeats, string &seats, string movieChosen,
              string timeSlotChosen) {
  fstream seating;
  ofstream updatingSeats;
  bool seatFound = false;
  string currentSeat;
  string seatAvailable[5][5];

  seating.open("MovieSeats/" + movieChosen + timeSlotChosen +
               ".txt"); ////////////////////////////////////////
  /*--------------------------------------------------
  Gets the seats from the text file "seats.txt"
  and then puts them into the 2 D array seatAvailable
  ----------------------------------------------------*/
  if (!seating.fail()) {
    string num;

    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        seating >> num;
        seatAvailable[i][j] = num;
      }
    }
  }

  /*--------------------------------------------------------------------
  Iteration depends on how many tickets the user chose to buy
  ---------------------------------------------------------------------*/
  while (totalSeats >= 1) {

    cout << "Seats remaining: " << totalSeats << endl << endl;

    printSeatingChart(seatAvailable);

    cout << "Please choose a seat ( Enter a letter and # Ex: A1 )\n";
    cin >> currentSeat;
    transform(currentSeat.begin(), currentSeat.end(), currentSeat.begin(),
              ::toupper);
    /*--------------------------------------------------------------------
    Will iteratre through the entire 2D array and check if there is a seat
    available if not they are prompted to choose another seat. Once seat is
    chosen its replace with **
    ---------------------------------------------------------------------*/
    while (seatFound == false) {
      for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
          if (currentSeat == seatAvailable[i][j]) {
            seats += " " + currentSeat;
            seatAvailable[i][j] = "**";
            seatFound = true;
            totalSeats -= 1;
          }
        }
      }

      if (seatFound == true) {
        break;
      } else {
        system("cls");
        cout << "Seats remaining: " << totalSeats << endl << endl;
        printSeatingChart(seatAvailable);
        cout << "Invalid seat selection please input a valid seat" << endl;
        cin >> currentSeat;
        transform(currentSeat.begin(), currentSeat.end(), currentSeat.begin(),
                  ::toupper);
      }
    }

    system("cls");

    cout << "Seats remaining: " << totalSeats << endl << endl;
    printSeatingChart(seatAvailable);

    seatFound = false;
    system("cls");
  }
  /*-------------------------------------------------
  Updates the seats in the text file when user is
  finished putting in their seats that they wan
  ---------------------------------------------------*/
  updatingSeats.open("MovieSeats/" + movieChosen + timeSlotChosen +
                     ".txt"); /////////////////////////////

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      string num3;
      num3 = seatAvailable[i][j];
      updatingSeats << num3 << " ";
    }
  }
  updatingSeats.close();
}

/*---------------------------------------------------------
Prints seating chart that shows  available and taken seats //FUNCTION
-----------------------------------------------------------*/

void printSeatingChart(string seat[5][5]) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      cout << "|" << seat[i][j] << "|    ";
    }
    cout << endl;
    cout << "-------------------------------------";
    cout << endl << endl;
  }
}

/*-----------------------------------------------------------------------
Gives the user the option to go back to the main menu or exit the program
//FUNCTION
-------------------------------------------------------------------------*/

void userChoice() {
  string Decision;
  cout << "\nWould you like to go back to the main menu, select 1 for yes or "
          "-1 to exit the program"
       << endl;
  cin >> Decision;

  while (Decision != "1" && Decision != "-1") {
    cout << "Please enter a valid number" << endl;
    cin >> Decision;
  }

  if (Decision == "1") {
    mainMenu();
  } else {
    system("cls");
    cout << "Thanks for stopping bye" << endl;
  }
}

/*--------------------------------------------------------------------
There were multiple instances inside a few functions where this line of
code was repeating in order to check whether the user entered the right
//FUNCTION option so we decided to create a function to prevent ourselves from
reapting ourselves to much.
---------------------------------------------------------------------*/
void checkPoint(string checkingPoint) {
  while (checkingPoint != "1" && checkingPoint != "-1") {
    cout << "Please enter a valid number" << endl;
    cin >> checkingPoint;
  }
}

/*--------------------------------------------------------------------
This function gives us the ability to loop through a vector and access
//FUNCTION the information we are looking for
---------------------------------------------------------------------*/
void accessMovieInformation(vector<string> information) {
  for (int i = 0; i < information.size() - 1; i++) {
    cout << (i + 1) << ". " << information[i] << endl;
  }
}

/*--------------------------------------------------------------------
This function was created to parse a string that contain the time slots
of a movie and gave the user the ability to simply choose their time slot
//FUNCTION by simply indicating a, b, or c
---------------------------------------------------------------------*/
string accessingTimeSlots(vector<string> timeSlot, int position, string input) {
  string timeStamps[3];
  string timeAvailable = timeSlot[position - 1];
  istringstream inSS(timeAvailable);
  string userInput;

  for (int i = 0; i < 3; i++) {
    inSS >> timeStamps[i];
  }

  if (input == "a") {
    return timeStamps[0];
  } else if (input == "b") {
    return timeStamps[1];
  } else {
    return timeStamps[2];
  }
}
