#include <fstream>
using namespace std;

class cell {
      int blocks [9];   //0-можна ставити цифру (індекс-1)
      public:
      bool free;        //вільна клітинка?
      int V;            //цифра
      cell () {V=0; free=true; 
               for (int i=0; i<9; i++) blocks[i]=0;}
      bool Can (int v) 
           {return free&&(!blocks[v-1]);} // чи можна ставити цифру v?
      void BlockTo (int v) 
           {blocks[v-1]++;} // заблокувати від встановлення цифри v
      void UnBlockTo (int v) 
           {blocks[v-1]--;} // дозволити ставити цифру v
      void SetTo (int v) //ставимо цифру ТІЛЬКИ В НУЛЬОВУ КЛІТИНКУ
           {V=v; free=false; blocks[V-1]++;}
      void SetHardTo (int v) 
           {V=v; free=false; 
            for (int i=0; i<9; i++) blocks[i]++;}
      void ReSet () //ставимо 0 
           {blocks[V-1]--; free=true; V=0;}
      };

class field {

      cell M[9][9];
      ifstream f1;
      ofstream f2;
      
      void Fill (int r, int c, int K)
      {  M[r][c].SetTo(K);  
         for (int R=0; R<9; R++) if (R!=r) M[R][c].BlockTo(K); 
         for (int C=0; C<9; C++) if (C!=c) M[r][C].BlockTo(K);
         int dr=r/3*3, dc=c/3*3;
         for (int R=0; R<3; R++)//квадрат з клітинкою rc
         for (int C=0; C<3; C++) 
              if ((R!=r)&&(C!=c)) M[dr+R][dc+C].BlockTo(K);
       }
       
      void Free (int r, int c, int K)
      {  M[r][c].ReSet();  
         for (int R=0; R<9; R++) if (R!=r) M[R][c].UnBlockTo(K); 
         for (int C=0; C<9; C++) if (C!=c) M[r][C].UnBlockTo(K);
         int dr=r/3*3, dc=c/3*3;
         for (int R=0; R<3; R++)//квадрат з клітинкою rc
         for (int C=0; C<3; C++) 
            if ((R!=r)&&(C!=c)) M[dr+R][dc+C].UnBlockTo(K);
       }

      void FillHard (int r, int c, int K)
      {  M[r][c].SetHardTo(K);  
         for (int R=0; R<9; R++) if (R!=r) M[R][c].BlockTo(K); 
         for (int C=0; C<9; C++) if (C!=c) M[r][C].BlockTo(K);
         int dr=r/3*3, dc=c/3*3;
         for (int R=0; R<3; R++)//квадрат з клітинкою rc
         for (int C=0; C<3; C++)
             if ((R!=r)&&(C!=c)) {M[dr+R][dc+C].BlockTo(K);}
       }

      void Write()
      {  for (int r=0; r<9; r++)
         {   f2<<M[r][0].V;
             for (int c=1; c<9; c++)
             {  f2<<' '<<M[r][c].V;
             }
             f2<<endl;
         }   
      }

      public:
             
      field (char* fn1, char* fn2)
      { f1.open (fn1,ios::in);
        f2.open (fn2,ios::out);
      }

      ~field ()
      { f2.close ();
      }       
       
      void Process(int r, int c)
      {    if (c==9) {c=0; r++;}
           if (r==9) {Write(); return;}
           
           while ((r<9)&&(!M[r][c].free)) //шукаємо вільну клітинку
           { c++; if (c==9) {c=0; r++;}
           }

           if (r<9) { for (int K=1; K<=9; K++)
                        if (M[r][c].Can(K)) 
                        {  Fill(r,c,K);
                           Process(r,c+1);
                           Free(r,c,K);
                        }
                    }   
           else {Write(); return;}         
       }  
          
      void Read()
      {
         for (int r=0; r<9; r++)
         for (int c=0; c<9; c++)
         {   int v;
             f1>>v;
             if (v!=0) FillHard(r,c,v);
         }
         f1.close ();
       }
};

int main()
{
    field *F= new field("sudoku.dat", "sudoku.sol");
    F->Read();
    F->Process(0,0);
    return 0;
}
