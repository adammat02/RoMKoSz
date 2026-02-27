#include "bypassing.h"
#include "ultrasonic.h"
#include "mecanum.h"
#include "hacontrol.h"
#include "math.h"

int Bypass(RobotState * s){
    
    float fdis;
    float pi_2=M_PI/2.0;
    
    fdis=Get_Dis_Forward();

    if(fdis>100)
        return 1;

    RobotState start=*s;
    
    Go_Back(10, 100-fdis);
    
    Rotate(10, -pi_2);

    while((fdis=Get_Dis_Left())<200){
        if(fdis<80){
            Rotate(10, -15);
        }
        if(fdis>120){
            Rotate(10, 15);
        }
        Go_Forward(10, 5);
    }
    
    Rotate(10, 90);

    while((fdis=Get_Dis_Left())<200){
        if(fdis<80){
            Rotate(10, -15);
        }
        if(fdis>120){
            Rotate(10, 15);
        }
        Go_Forward(10, 5);
    }

    Rotate(10, pi_2);


    while((fdis=Get_Dis_Left())<200 && (((s->y*start.x*100)/(s->x*start.y))<90)){
        if(fdis<80){
            Rotate(10, -15);
        }
        if(fdis>120){
            Rotate(10, 15);
        }
        Go_Forward(10, 5);
    }

    Rotate_To(10, -pi_2);


    return 0;
}