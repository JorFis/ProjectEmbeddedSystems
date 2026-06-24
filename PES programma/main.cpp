#include "mbed.h"
#include "HTS221_I2C.h"

bool active = false;
bool flagStop = false;
bool flagDetectedCliff = false;

enum states{
    stopped,
    going,
    moving,
    turning,
    back,
    movingBack
    };

states state = stopped;
bool entry = true;

Timer debounceButton;
Timer stateClock;


void buttonInterupt(){
    if(debounceButton.read_ms()>=300){
        if(state != stopped){
            state = stopped;
            entry = true;
        }
        else{
            state = going;
            entry = true;
        }
    }
}

void kleurInterupt(){
    if(state == going || state == moving){
        state = turning;
        entry = true;
    }
}


int main()
{


    //const char addressKleursensorRead = 0x52;
    //const char addressKleursensorWrite = 0x53;

    //const char addressKleurControl = 0x00;
    //i2c.writeRegister(addressKleursensorWrite, addressKleurControl, 0b00010011);

    while (true) {
        switch(state){
            case stopped:
            if(entry){
                //set everything to 0
            }
            break;
            case going:
            if(entry){
                //set default for gyro
                entry=false;
            }

            //read ground sensors
            if(US01 && US03 > 8cm){
                set motors to -80 & -20
                flagDetectCliff = true;
            }
            else if(US02 && US03 > 8cm){
                set motors to -20 & -80
                flagDetectCliff = true;
            }
            else if(US03>8cm){
                set motors to -80
                flagDetectCliff = true;
            }

            if(!flagDetectCliff){
                measure relative rotation
                if(relativeRotation > 20* & =< 130*){
                    
                }
                else if(relativeRotation > 130* & =< 180*){

                }
                else if(relativeRotation > 180* & =< 230*){

                }
                else if(relativeRotation > 230* & < 340*){
                    
                }
                else if(relativeRotation =< 20 or >= 340){

                }
            }
            flagDetectCliff = false;
            state = moving;
            stateClock.reset();

            
            

            break;
            case moving:
                if(stateClock.read_ms() > 500){
                    state = going;
                }
            case turning:
            if(entry){
                //set motors 80 & -80
                stateClock.reset();
                entry=false;
            }
            if(stateClock.read_ms()>=200){
                //measure relative rotation
                if(relativeRotation > 175 & < 185){
                    state = back;
                    entry = true;
                }
                stateClock.reset();
            }
            break;
            case back:
                if(entry){
                //set default for gyro
                entry=false;
            }

            //read ground sensors
            if(US02 && US03 > 8cm){
                set motors to -20 & -80
                flagDetectCliff = true;
            }
            else if(US01 && US03 > 8cm){
                set motors to -80 & -20
                flagDetectCliff = true;
            }
            else if(US03>8cm){
                set motors to -80
                flagDetectCliff = true;
            }

            if(!flagDetectCliff){
                measure relative rotation
                if(relativeRotation > 20* & =< 130*){
                    
                }
                else if(relativeRotation > 130* & =< 180*){

                }
                else if(relativeRotation > 180* & =< 230*){

                }
                else if(relativeRotation > 230* & < 340*){
                    
                }
                else if(relativeRotation =< 20 or >= 340){

                }
            }
            flagDetectCliff = false;
            state = movingBack;
            stateClock.reset();

            

            break;
            case movingBack:
                if(stateClock.read_ms() > 500){
                    state = going;
                }
            break;

        }

    }
}
