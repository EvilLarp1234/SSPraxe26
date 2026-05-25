#ifndef DG7SEG_HPP
#define DG7SEG_HPP
 
extern const unsigned char digits[];
 
void displaysetup(char pinA, char pinB, char pinC, char pinD, char pinE, char pinF, char pinG, char Dot, char D1, char D2, char D3, char D4);
void writedigit(char pinA, char pinB, char pinC, char pinD, char pinE, char pinF, char pinG, char Dot, unsigned char number);
void position(char D1, char D2, char D3, char D4, char position);
void multiplexor(char pinA, char pinB, char pinC, char pinD, char pinE, char pinF, char pinG, char Dot, char D1, char D2, char D3, char D4, int cislo);
 
#endif