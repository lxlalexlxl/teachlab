#include <iostream>
#include <fstream>
using namespace std;

int M[9][9];

void PrintRes() {
     ofstream f2 ("sudoku.sol");

     for (int r=0; r<9; r++) {
     for (int c=0; c<9; c++) 
        f2<<M[r][c]<<' ';
     f2<<endl;
     }
     f2<<endl;
     };
     
     
bool Mona(int R,int C,int K) {
     bool rez=true;
     
     for (int r=0; r<9; r++) 
       if (M[r][C]==K) rez=false;
     for (int c=0; c<9; c++) 
       if (M[R][c]==K) rez=false;
     for (int r=0; r<3; r++) 
     for (int c=0; c<3; c++) 
       if (M[R/3*3+r][C/3*3+c]==K)
          rez=false;
     return rez;  
     };

void Recurs(int R, int C)
{
     if (R==9) {PrintRes(); return;}
     else if (C==9) {Recurs(R+1,0); return;}
          else if (M[R][C]!=0) {Recurs(R,C+1); return;}
               else {for (int K=1; K<10; K++)
                      {if (Mona(R,C,K)) {M[R][C]=K; Recurs(R,C+1);}
                      }
                      M[R][C]=0;
                      return;
                    }
 }


int main()
{
    ifstream f1 ("sudoku.dat");
    for (int r=0; r<9; r++)
    for (int c=0; c<9; c++)
        f1>>M[r][c];

    Recurs(0,0);
    return 0;
}
