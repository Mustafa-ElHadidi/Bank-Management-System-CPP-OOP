#include <iostream>
#include<string>
using namespace std;
#include "clsLoginScreen.h"

int main()

{
    
        
    while (true)
    {   
        //!False== True

        if (!clsLoginScreen::ShowLoginScreen()) {

          break;
       }

    }

    
    //Another Solution.......
    /*
    while (clsLoginScreen::ShowLoginScreen()) {

    }*/

    
    return 0;
  
}

