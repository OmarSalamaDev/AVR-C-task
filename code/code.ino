
#define set_bit(REG, BIT) (REG |= (1 << BIT))
#define clear_bit(REG, BIT) (REG &= ~(1 << BIT))
#define read_bit(REG, BIT) ((REG & (1 << BIT)) ? 1 : 0)

#define MODE_BTN 5       // PC5
#define START_STOP_BTN 4 // PC4
#define SPEED_UP_BTN 3   // PC3
#define SPEED_DOWN_BTN 2 // PC2
#define DIR_BTN 1        // PC1

#define STATUS_LED 0      // PD0
#define DIR_LED 1         // PD1

#define SEG_A 0           // PB0
#define SEG_B 7           // PD7
#define SEG_C 6           // PD6      
#define SEG_D 5           // PD5 
#define SEG_E 4           // PD4
#define SEG_F 3           // PD3
#define SEG_G 2           // PD2

#define IN1 5            // PB5
#define IN2 4            // PB4
#define IN3 3            // PB3
#define IN4 2            // PB2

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
void varvar_delay_ms(int ms);


void setup() {

  // set all portc to input_pullup
  DDRC = 0b00000000;
  PORTC = 0b11111111;

  // set all portd to output
  DDRD = 0b11111111;

  // set some of protb pins to output
  // for the remaining 7-seg pin and the motor
  DDRB = 0b00111101;
  // deafult the motor pins to high
  PORTB = 0b00111100;
}


void loop() {

  if(!read_bit(PINC, START_STOP_BTN)) {
    if(em_counter == 10) {
      is_em = true;
    }
    else if(em_counter >= 20) {
      is_em = false;
      mode = 0;
    }
    status = !status;
    var_delay_ms(200);
    em_counter++;
  }

  if(is_em) {
    display_mode(5);
    var_delay_ms(500);
    display_mode(6);
    var_delay_ms(500);
  }
  else {
    if(!read_bit(PINC, DIR_BTN)) {
      em_counter = 0;
      dir = !dir;
      var_delay_ms(200);
    }

    if(!read_bit(PINC, MODE_BTN)) {
      em_counter = 0;
      if(mode > 3) mode = 0;
      else mode++;
      var_delay_ms(200);
    }

    if(!read_bit(PINC, SPEED_UP_BTN)) {
      em_counter = 0;
      if(speed > MAX_SPEED) speed -= 10;
      var_delay_ms(200);
    }

    if(!read_bit(PINC, SPEED_DOWN_BTN)) {
      em_counter = 0;
      if(speed < MIN_SPEED) speed += 10;
      var_delay_ms(200);
    }

    display_mode(mode);
    status ? set_bit(PORTD, STATUS_LED) : clear_bit(PORTD, STATUS_LED);
    dir ? set_bit(PORTD, DIR_LED) : clear_bit(PORTD, DIR_LED);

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
      for(uint8_t i = 0; i < 4; i++) {
        set_bit(PORTB, IN1);
        set_bit(PORTB, IN2);
        set_bit(PORTB, IN3);
        set_bit(PORTB, IN4);
      }
    }
  }

}


void display_mode(uint8_t mode) {
  switch(mode) {
    case 0:
      set_bit(PORTB, SEG_7[0]);  
      set_bit(PORTD, SEG_7[1]);  
      set_bit(PORTD, SEG_7[2]);
      set_bit(PORTD, SEG_7[3]);
      set_bit(PORTD, SEG_7[4]);
      set_bit(PORTD, SEG_7[5]);
      clear_bit(PORTD, SEG_7[6]); 
    break;
    case 1:
      clear_bit(PORTB, SEG_7[0]);  
      set_bit(PORTD, SEG_7[1]);
      set_bit(PORTD, SEG_7[2]);
      clear_bit(PORTD, SEG_7[3]);  
      clear_bit(PORTD, SEG_7[4]);
      clear_bit(PORTD, SEG_7[5]);
      clear_bit(PORTD, SEG_7[6]);
    break;
    case 2:
      set_bit(PORTB, SEG_7[0]);
      set_bit(PORTD, SEG_7[1]);
      clear_bit(PORTD, SEG_7[2]);
      set_bit(PORTD, SEG_7[3]);
      set_bit(PORTD, SEG_7[4]);
      clear_bit(PORTD, SEG_7[5]);
      set_bit(PORTD, SEG_7[6]);
    break;
    case 3:
      set_bit(PORTB, SEG_7[0]);
      set_bit(PORTD, SEG_7[1]);
      set_bit(PORTD, SEG_7[2]);
      set_bit(PORTD, SEG_7[3]);
      clear_bit(PORTD, SEG_7[4]);
      clear_bit(PORTD, SEG_7[5]);
      set_bit(PORTD, SEG_7[6]);
    break;
    case 4:
      clear_bit(PORTB, SEG_7[0]);
      set_bit(PORTD, SEG_7[1]);
      set_bit(PORTD, SEG_7[2]);
      clear_bit(PORTD, SEG_7[3]);
      clear_bit(PORTD, SEG_7[4]);
      set_bit(PORTD, SEG_7[5]);
      set_bit(PORTD, SEG_7[6]);
    break;
    case 5: // error
      set_bit(PORTB, SEG_7[0]);
      clear_bit(PORTD, SEG_7[1]);
      clear_bit(PORTD, SEG_7[2]);
      set_bit(PORTD, SEG_7[3]);
      set_bit(PORTD, SEG_7[4]);
      set_bit(PORTD, SEG_7[5]);
      set_bit(PORTD, SEG_7[6]);
    break;
    default:
      clear_bit(PORTB, SEG_7[0]);
      clear_bit(PORTD, SEG_7[1]);
      clear_bit(PORTD, SEG_7[2]);
      clear_bit(PORTD, SEG_7[3]);
      clear_bit(PORTD, SEG_7[4]);
      clear_bit(PORTD, SEG_7[5]);
      clear_bit(PORTD, SEG_7[6]);
    break;
  }
}


void drive_full_step(bool dir, int speed) {
  current_step = dir == 0 ? --current_step : ++current_step;
  if (current_step > 3) current_step = 0;
  if (current_step < 0) current_step = 3;

  for (int i = 0; i < 4; i++) {
    full_step_seq[current_step][i] == 1 ? set_bit(PORTB, SEPPER_IN[i]) : clear_bit(PORTB, SEPPER_IN[i]);
  }
  var_delay_ms(speed);
}


void drive_half_step(bool dir, int speed) {
  current_step = dir == 0 ? --current_step : ++current_step;
  if (current_step > 7) current_step = 0;
  if (current_step < 0) current_step = 7;

  for (int i = 0; i < 4; i++) {
    half_step_seq[current_step][i] == 1 ? set_bit(PORTB, SEPPER_IN[i]) : clear_bit(PORTB, SEPPER_IN[i]);
  }
  var_delay_ms(speed);
}


void var_delay_ms(int ms) {
  for (int i = 0; i < ms; i++) {
    _delay_ms(1); 
  }
}