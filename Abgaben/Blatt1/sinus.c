#include<stdio.h>
#include<math.h>

#define pi2 1.57079633      //M_PI and M_PI_2 show up during programming but are not recognized during compilation
#define pi 3.1415926

int equal(double first, double second) 
{   
    double diff1 = first - second;
    double diff2 = second - first;
    
    if((diff1 < 0.05 && diff1 >= 0.0) || (diff2 < 0.05 && diff2 >= 0.0))
    { 
        return 1;
    }   
    else
    {
        return 0;
    }   
}

int printPoints(double firstPoint)      //computation of sinus values near 1.0 and -1.0 are skipped due to pile up of points.
    {                                   //should've used a scanning method instead of blatantly stepping through sinus values and printing to console.
    double point1 = sin(firstPoint);
    double step = 0.02;
    double tracker = 0.0;
    int pointIndex = 0;

    while (tracker <= 0.92) //goes towards 1.0
    {
        if (equal(tracker,point1) && (pointIndex == 0))      //set point in first quarter
        {
            printf("**");
            pointIndex = 1;
        }
        if (equal(tracker,1.0))
        {
            printf(" ");
        }
        printf(" ");
        tracker += step;
    }

    while(tracker >= -0.92)        //goes towards -1.0
    {
        if (equal(tracker,point1) && (pointIndex <= 1))      //set point in second or third quarter
        {
            printf("**");
            pointIndex = 2;
        }
        if (!equal(tracker,-1.0))
        {
            printf(" ");
        }
        tracker -= step;
    }
        while (tracker < -0.04)        //goes to 0.0
    {
        
        if (equal(tracker,point1) && (pointIndex <= 2))      //set point in last quarter
        {
            printf("**");
            pointIndex = 3;
        }
        printf(" ");
        tracker += step;
    }
    printf("\n");
    return 0;
}

int main(){
    double i = 0.0;
    double tracker = pi2;
    
    while (tracker+i < pi + pi2)
    {
            printPoints(tracker+i);  
        i += 0.1;
    }
    return 0;
}
