#include "Movies.h"
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

/*----------------------------------------------
Each print are designs that the user can choose
to apply to all movie reviews and output into
the file they named.
------------------------------------------------*/

string Movie::print1() {

  /*-----------------------------------------
  Converts the integer Rating to a string so we
  can output it into the file
  -------------------------------------------*/
  stringstream num;
  num << Rating;
  string rating = num.str();

  /*---------
  Design 1
  -----------*/
  return "Movie: " + movieTitle + "\nRating: " + rating + "\nReview: " + "\n" +
         Review + "\n\n";
}

string Movie::print2() {

  /*-----------------------------------------
  Converts the integer Rating to a string so we
  can output it into the file
  -------------------------------------------*/
  stringstream num;
  num << Rating;
  string rating = num.str();

  /*---------
  Design 2
  -----------*/
  return "Rating: " + rating +
         "\n"
         "------------------------------------------------------------------\n"
         "Movie: " +
         movieTitle +
         "\n"
         "------------------------------------------------------------------\n"
         "Review: " +
         "\n" + Review + "\n" +
         "------------------------------------------------------------------"
         "\n\n";
}

string Movie::print3() {

  /*-----------------------------------------
  Converts the integer Rating to a string so we
  can output it into the file
  -------------------------------------------*/
  stringstream num;
  num << Rating;
  string rating = num.str();

  /*---------
  Design 3
  -----------*/

  return "Rating: " + rating +
         "\n"
         "******************************************************************\n"
         "Movie: " +
         movieTitle +
         "\n"
         "******************************************************************\n"
         "Review: " +
         "\n" + Review + "\n" +
         "******************************************************************"
         "\n\n";
}
