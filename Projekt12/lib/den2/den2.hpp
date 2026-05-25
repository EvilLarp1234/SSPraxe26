#ifndef DEN2_HPP
#define DEN2_HPP
 
class mytimerClass {
  private:
    unsigned long toch = 0;
  public:
    bool timepassed(int timetowait);
};
 
struct Mytimer {
  long toch;
};
 
bool timepassed_ptr(unsigned long *toch, int timetowait);
void blik1(int pin);
bool timepassed_withStruct(Mytimer& timer, int timetowait);
 
#endif