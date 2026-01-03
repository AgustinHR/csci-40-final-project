#include "User.h"
#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>
using namespace std;

string User::print() {

  /*-----------------------------------------------
  Gets whatever is stored in getTickets()
  and stores it into a new string called getTickets.
  -------------------------------------------------*/
  stringstream num;
  num << getTickets();
  string getTickets = num.str();

  /*--------------------------------------------
  Gets whatever is stored in getCost() and stores 
  it into a new string called getCost.
  ----------------------------------------------*/
  stringstream num2;
  num2 << getCost();
  string getCost = num2.str();

  
  /*-------------------------------------
  The design for the reservation ticket 
 that the program will output in a new file
  ---------------------------------------*/
  
  return "---------------------------------------------------------------------\n"
    "                      " + getTitleChosen() + "\n\n" +

   "                         " +getName() + "\n\n"        
   "                         Cost: " + "$" +getCost + "\n\n" +

    "Movie Time:" + getTimeSlot() + "                       " + "Seats: " + getSeats() + "\n\n\n\n" +

    "                THIS IS NOT AN OFFICAL RECIEPT " + "\n" +
    "                    PAY AT THE REGISTER"



    
    "\n---------------------------------------------------------------------\n";

  
    
    
    
    
  }
