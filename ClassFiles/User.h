#ifndef USER_H
#define USER_H
#include <string>
using namespace std;

class User {
private:
  string name;
  string titleChosen;
  string timeSlot;
  string seats;
  int totalNumberOfTickets;
  int totalCost;

public:
  /*--------------------------------------------------
  Mutators so that we can set them inside the function
  ---------------------------------------------------*/
  void setName(string userName) { name = userName; }
  void setTitleChosen(string title) { titleChosen = title; }
  void setTimeSlot(string slotChosen) { timeSlot = slotChosen; }
  void setNumberOfTickets(int tickets) { totalNumberOfTickets = tickets; }
  void setTotalCost(int total) { totalCost = total; }
  void setSeats(string seatsChosen) { seats = seatsChosen; }

  /*--------------------------------------------------
  Accesors so that we can get them inside the function
  ---------------------------------------------------*/
  string getName() const { return name; }
  string getTitleChosen() const { return titleChosen; }
  string getTimeSlot() const { return timeSlot; }
  int getTickets() const { return totalNumberOfTickets; }
  int getCost() const { return totalCost; }
  string getSeats() const { return seats; }

  /*------------------------------------------------------
  print statment makes the reservation ticket for the user
  --------------------------------------------------------*/
  string print();
};
#endif
