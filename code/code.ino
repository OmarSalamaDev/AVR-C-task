
#define MODE_BTN 19       // PC5
#define START_STOP_BTN 18 // PC4
#define SPEED_UP_BTN 17   // PC3
#define SPEED_DOWN_BTN 16 // PC2
#define DIR_BTN 15        // PC1

#define STATUS_LED 0      // PD0
#define DIR_LED 1         // PD1

#define SEG_A 8           // PB0
#define SEG_B 7           // PD7
#define SEG_C 6           // PD6      
#define SEG_D 5           // PD5 
#define SEG_E 4           // PD4
#define SEG_F 3           // PD3
#define SEG_G 2           // PD2

#define IN1 13            // PB5
#define IN2 12            // PB4
#define IN3 11            // PB3
#define IN4 10            // PB2

#define MAX_SPEED 10
#define MIN_SPEED 1000


const uint8_t SEG_7[7] = {
  SEG_A,
  SEG_B,
  SEG_C,
  SEG_D,
  SEG_E,
  SEG_F,
  SEG_G
};

const int full_step_seq[4][4] = {
  {1, 0, 0, 0},
  {0, 1, 0, 0},
  {0, 0, 1, 0},
  {0, 0, 0, 1}
};


const int half_step_seq[8][4] = {
  {1, 0, 0, 0},
  {1, 1, 0, 0},
  {0, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 1, 1},
  {0, 0, 0, 1},
  {1, 0, 0, 1}
};


const uint8_t SEPPER_IN[4] = {IN1, IN2, IN3, IN4};


/* 0=off, 1=on */
bool status = 0; 
/* 0=reverse, 1=forward */
bool dir = 1;     
/*
  0=stop,
  1=manual 1/2 step,
  2=manual full step,
  3=auto 1/2 step,
  4=auto full step
*/
uint8_t mode = 0;    
int current_step = 0;
int speed = 50;    

int em_counter = 0; //: 2000 / 200 = 10
bool is_em = false;



void display_mode(uint8_t mode);
void drive_full_step(bool dir, int speed);
void drive_half_step(bool dir, int speed);


void setup() {
  pinMode(MODE_BTN, INPUT_PULLUP);
  pinMode(START_STOP_BTN, INPUT_PULLUP);
  pinMode(SPEED_UP_BTN, INPUT_PULLUP);
  pinMode(SPEED_DOWN_BTN, INPUT_PULLUP);
  pinMode(DIR_BTN, INPUT_PULLUP);
  pinMode(STATUS_LED, OUTPUT);
  pinMode(DIR_LED, OUTPUT);
  for(uint8_t i = 0; i < 7; i++) pinMode(SEG_7[i], OUTPUT);
  for(uint8_t i = 0; i < 4; i++) {
    pinMode(SEPPER_IN[i], OUTPUT);
    digitalWrite(SEPPER_IN[i], 0);
  }
}


void loop() {

  if(!digitalRead(START_STOP_BTN)) {
    if(em_counter == 10) {
      is_em = true;
    }
    else if(em_counter >= 20) {
      is_em = false;
      mode = 0;
    }
    status = !status;
    delay(200);
    em_counter++;
  }

  if(is_em) {
    display_mode(5);
    delay(100);
    digitalRead(5);
    delay(100);
  }
  else {
    if(!digitalRead(DIR_BTN)) {
      em_counter = 0;
      dir = !dir;
      delay(200);
    }

    if(!digitalRead(MODE_BTN)) {
      em_counter = 0;
      if(mode > 3) mode = 0;
      else mode++;
      delay(200);
    }

    if(!digitalRead(SPEED_UP_BTN)) {
      em_counter = 0;
      if(speed > MAX_SPEED) speed -= 10;
      delay(200);
    }

    if(!digitalRead(SPEED_DOWN_BTN)) {
      em_counter = 0;
      if(speed < MIN_SPEED) speed += 10;
      delay(200);
    }

    display_mode(mode);
    digitalWrite(STATUS_LED, status);
    digitalWrite(DIR_LED, dir);

    if(mode == 1) { 
      if(status == 1) {
        drive_half_step(1, 50);
        status = 0;
      }
    }
    else if(mode == 2) {
      if(status == 1) {
        drive_full_step(1, 50);
        status = 0;
      }
    }
    else if(mode == 3) {
      if(status == 1) {
        drive_half_step(dir, speed);
      }
    }
    else if(mode == 4) {
      if(status == 1) {
        drive_full_step(dir, speed);
      }
    }
    else {
      for(uint8_t i = 0; i < 4; i++) digitalWrite(SEPPER_IN[i], 0);
    }
  }

}


void display_mode(uint8_t mode) {
  switch(mode) {
    case 0:
      digitalWrite(SEG_7[0], 1);  
      digitalWrite(SEG_7[1], 1);  
      digitalWrite(SEG_7[2], 1);
      digitalWrite(SEG_7[3], 1);
      digitalWrite(SEG_7[4], 1);
      digitalWrite(SEG_7[5], 1);
      digitalWrite(SEG_7[6], 0); 
    break;
    case 1:
      digitalWrite(SEG_7[0], 0);  
      digitalWrite(SEG_7[1], 1);
      digitalWrite(SEG_7[2], 1);
      digitalWrite(SEG_7[3], 0);  
      digitalWrite(SEG_7[4], 0);
      digitalWrite(SEG_7[5], 0);
      digitalWrite(SEG_7[6], 0);
    break;
    case 2:
      digitalWrite(SEG_7[0], 1);
      digitalWrite(SEG_7[1], 1);
      digitalWrite(SEG_7[2], 0);
      digitalWrite(SEG_7[3], 1);
      digitalWrite(SEG_7[4], 1);
      digitalWrite(SEG_7[5], 0);
      digitalWrite(SEG_7[6], 1);
    break;
    case 3:
      digitalWrite(SEG_7[0], 1);
      digitalWrite(SEG_7[1], 1);
      digitalWrite(SEG_7[2], 1);
      digitalWrite(SEG_7[3], 1);
      digitalWrite(SEG_7[4], 0);
      digitalWrite(SEG_7[5], 0);
      digitalWrite(SEG_7[6], 1);
    break;
    case 4:
      digitalWrite(SEG_7[0], 0);
      digitalWrite(SEG_7[1], 1);
      digitalWrite(SEG_7[2], 1);
      digitalWrite(SEG_7[3], 0);
      digitalWrite(SEG_7[4], 0);
      digitalWrite(SEG_7[5], 1);
      digitalWrite(SEG_7[6], 1);
    break;
    case 5: // error
      digitalWrite(SEG_7[0], 1);
      digitalWrite(SEG_7[1], 0);
      digitalWrite(SEG_7[2], 0);
      digitalWrite(SEG_7[3], 1);
      digitalWrite(SEG_7[4], 1);
      digitalWrite(SEG_7[5], 1);
      digitalWrite(SEG_7[6], 1);
    break;
    default:
      digitalWrite(SEG_7[0], 0);
      digitalWrite(SEG_7[1], 0);
      digitalWrite(SEG_7[2], 0);
      digitalWrite(SEG_7[3], 0);
      digitalWrite(SEG_7[4], 0);
      digitalWrite(SEG_7[5], 0);
      digitalWrite(SEG_7[6], 0);
    break;
  }
}


void drive_full_step(bool dir, int speed) {
  current_step = dir == 0 ? --current_step : ++current_step;
  if (current_step > 3) current_step = 0;
  if (current_step < 0) current_step = 3;

  for (int i = 0; i < 4; i++) {
    digitalWrite(SEPPER_IN[i], full_step_seq[current_step][i]);
  }
  delay(speed);
}


void drive_half_step(bool dir, int speed) {
  current_step = dir == 0 ? --current_step : ++current_step;
  if (current_step > 7) current_step = 0;
  if (current_step < 0) current_step = 7;

  for (int i = 0; i < 4; i++) {
    digitalWrite(SEPPER_IN[i], half_step_seq[current_step][i]);
  }
  delay(speed);
}