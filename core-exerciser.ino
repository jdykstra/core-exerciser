//  Arduino routine to drive the core memory exerciser.

//  Port D bits.  Low is active.
#define A_PIN       2
#define B_PIN       3
#define ACTIVE      HIGH
#define INACTIVE    LOW

//  Timing in microseconds.
static unsigned int PULSE_WIDTH  = 0;        //  Width of pulse (approx. 4 us.)
static unsigned int INTER_PULSE_TIME = 0;    //  Time between A and B pulses  (approx. 5 us.)
static unsigned int GAP = 80;                //  Time between pairs of pulses (approx 100 us.)


void setup(void){
    pinMode(A_PIN, OUTPUT);
    pinMode(B_PIN, OUTPUT);
    
    Serial.begin(115200);
    Serial.println("Core memory exerciser.  Any key to stop...");
}

void write_pulse(unsigned int pin){
    digitalWrite(pin, ACTIVE);
    delayMicroseconds(PULSE_WIDTH);
    digitalWrite(pin, INACTIVE);
}

void loop(void){
    char c;
    
   if (Serial.available() > 0){
        Serial.println("Exiting.");
        (void) Serial.read();
        delayMicroseconds(2*1000*1000);
        exit(1);
    }
    
    noInterrupts();
    write_pulse(A_PIN);
    delayMicroseconds(INTER_PULSE_TIME);
    write_pulse(B_PIN);
    interrupts();
    
    delayMicroseconds(GAP);
}
