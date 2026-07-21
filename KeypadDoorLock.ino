// libraries
#include <EEPROM.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include "pitches.h"

// defining variables
#define PASSWORD_LENGTH 4
#define buzzer_pin 12
#define button_pin 2
#define greenled_pin 11
#define redled_pin 10
Servo servoMotor;
int readvalue;
bool push_flag = false;

uint8_t data_count;
char Data[PASSWORD_LENGTH];
uint8_t DisCounter = 6;
uint8_t x = 0;

// tone generation
int melody[] = {
  NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_G5, NOTE_C5, NOTE_D5,
  NOTE_E5,
  NOTE_F5, NOTE_F5, NOTE_F5, NOTE_F5,
  NOTE_F5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_D5, NOTE_D5, NOTE_E5,
  NOTE_D5, NOTE_G5
};

int noteDurations[] = {
  8, 8, 4,
  8, 8, 4,
  8, 8, 8, 8,
  2,
  8, 8, 8, 8,
  8, 8, 8, 16, 16,
  8, 8, 8, 8,
  4, 4
};

// lcd(I2C) configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// keypad configuration
const byte ROWS = 4;
const byte COLS = 3;
char hexaKeys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3};
Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

// correct Passcode
const char correctPassword[PASSWORD_LENGTH] = "5678";

void setup() {
  Serial.begin(9600);
  // Set pins using direct port manipulation
  // Set (greenled_pin, redled_pin) output
  DDRB |= (1 << DDB3) | (1 << DDB2);
  // Set (buzzer_pin) output 
  DDRB |= (1 << DDB4); 
  // Set (button_pin) input 
  PORTD |= (1 << DDD2);
  // Configure external interrupt
  EICRA |= 0x3;
  // Enable INT0
  EIMSK |= (1 << INT0);  
  sei();
  servoMotor.attach(13);
  lcd.backlight();
  lcd.init();
  servoMotor.write(90);
  lcd.setCursor(0, 0);
  lcd.print("   DOOR LOCK   ");
  lcd.setCursor(0, 1);
  lcd.print("     SYSTEM     ");
  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  Please Enter  ");
  lcd.setCursor(0, 1);
  lcd.print(" Your Passcode  ");
  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("PIN: ");
}

void loop() {
  // // getting the value of the push-button
  readvalue = PIND & (1 << PIND2);
  // checking weather the push-button is pressed or not
  while (push_flag) {
    buttonInterrupt();
  }
  // reading characters from the keypad
  char customKey = customKeypad.getKey();
  pinChecker(customKey);
}

//---Functions---
ISR(INT0_vect) {
  push_flag = !push_flag;
}
// checking of passcode
void pinChecker(char customKey) {
  lcd.setCursor(0, 1);
  lcd.print("PIN: ");
  if (customKey) {
    Data[data_count] = customKey;
    lcd.setCursor(DisCounter, 1);
    lcd.print('*');
    DisCounter++;
    data_count++;
  }
  if (data_count == PASSWORD_LENGTH) {
    lcd.setCursor(0, 1);
    for (int i = 0; i < 5; i++) {
      char ch = correctPassword[i];
      if (Data[i] == ch) {
        x++;
      }
    }
    if (x == 4) {
      lcd.print("  CORRECT PIN  ");
      delay(1000);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("    Welcome    ");
      lcd.setCursor(0, 1);
      lcd.print("  Door Opened  ");
      servoMotor.write(0);
      // Set green LED pin high
      PORTB |= (1 << PORTB3); 
      buzzer();
      delay(1500);
      servoMotor.write(90);
      // Set green LED pin low
      PORTB &= ~(1 << PORTB3); 
      lcd.clear();
      lcd.setCursor(0, 1);
      lcd.print("  Door Closed  ");
      delay(900);
      lcd.clear();
      DisCounter = 6;
      data_count = 0;
      x = 0;
    } else {
      lcd.print(" INCORRECT PIN ");
      // Set red LED pin high
      PORTB |= (1 << PORTB2);
      // Set buzzer pin high 
      PORTB |= (1 << PORTB4); 
      delay(500);
      // Set buzzer pin low
      PORTB &= ~(1 << PORTB4); 
      delay(500);
       // Set buzzer pin high
      PORTB |= (1 << PORTB4);
      delay(500);
      // Set buzzer pin low
      PORTB &= ~(1 << PORTB4); 
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("     Sorry     ");
      lcd.setCursor(0, 1);
      lcd.print("  Door Locked  ");
      delay(2000);
      lcd.clear();
      // Set red LED pin low
      PORTB &= ~(1 << PORTB2); 
      data_count = 0;
      DisCounter = 6;
      x = 0;
    }
  }
}

// button function
void buttonInterrupt() {
  servoMotor.write(0);
  // Set green LED pin high
  PORTB |= (1 << PORTB3); 
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("   GOOD BYE!  ");
  lcd.setCursor(0, 1);
  lcd.print("    Be Safe   ");
  buzzer();
  delay(1500);
  servoMotor.write(90);
  // Set green LED pin low
  PORTB &= ~(1 << PORTB3); 
  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("  Door Closed  ");
  delay(900);
  lcd.clear();
  push_flag = false;
}

// buzzer function to generate the tones
void buzzer() {
  int size = sizeof(noteDurations) / sizeof(int);
  for (int thisNote = 0; thisNote < size; thisNote++) {
    int noteDuration = 1000 / noteDurations[thisNote];
    tone(buzzer_pin, melody[thisNote], noteDuration);
    int pauseBetweenNotes = noteDuration * 1.30;
    delay(pauseBetweenNotes);
    noTone(buzzer_pin);
  }
}
