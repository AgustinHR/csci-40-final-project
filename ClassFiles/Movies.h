#ifndef MOVIES_H
#define MOVIES_H
#include <string>
using namespace std;

class Movie {
private:
  string movieTitle;
  string Review;
  float Rating;

public:
  /*--------------------------------------------------
  Accesors so that we can get them inside the function
  ---------------------------------------------------*/
  string getMovie() const { return movieTitle; }
  string getReview() const { return Review; }
  float getRating() const { return Rating; }

  /*--------------------------------------------------
  Mutators so that we can set them inside the function
  ---------------------------------------------------*/
  void setTitle(string movie) { movieTitle = movie; }
  void setReview(string review) { Review = review; }
  void setRating(float rating) { Rating = rating; }

  /*--------------------------------------------
  3 designs for the output of the movie reviews
  ----------------------------------------------*/
  string print1();
  string print2();
  string print3();
};

#endif
