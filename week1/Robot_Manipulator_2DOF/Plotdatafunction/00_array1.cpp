#include<stdio.h>
#include<iostream>
#include <vector>
int main()
{
    int myArr[5] = {1, 1, 2, 2, 3};
    int myArr2[5] = {1, 1, 2, 2, 3};
    for( int i = 0; i < 5; i++)
    {
        if(myArr[i]==myArr[i+1])
        {
            myArr2[i] = myArr[i];
        }
        std::cout<<myArr2[i]<<std::endl;
    }
    
    return 0;
}