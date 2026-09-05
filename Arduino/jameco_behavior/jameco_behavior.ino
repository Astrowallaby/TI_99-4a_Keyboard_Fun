/*
  jameco_behavior.ino

  this is a modification of the inital prototype that simplifies the
  multiple-keys-held behavior so it behaves essentially like the 
  AY-5-3276 encoder in this keyboard sold by Jameco:

  https://deramp.com/downloads/polymorphic/poly-88/hardware/Jameco_JE_610_ASCII_Keyboard_Datasheet.pdf

  Short version, this eliminates the use of Strings and just uses a very simple
  system to handle rollover; if a key is held down it will lock out other keys
  until it is released. This behavior appears to be more authentic to real vintage
  keyboard behavior. This is strictly 2 key rollover; if more than one more key is
  pressed down while the first is held the key that's registered upon release will
  be whichever one is lower in the matrix scan order.
  
  Per the repo settings, consider this covered by the MIT license. If
  this breaks your computer your get to keep both pieces.

  MIT License

Copyright (c) 2026 Astrowallaby

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/

// Define the row and column pins

byte col_pins[] = {2,3,4,5,6,7,8,9};

// The Alpha Lock is on its own row, so we'll treat it specially.
byte alpha_pin = 10;
// the other row pins; we're treating this as an 8x6 matrix that has the other modifiers embedded
byte row_pins[] = {A0,A1,A2,A3,A4,A5};


/* keyboard matrix (reference)

char row_10[] = {'','',"","","","ALPHA_LOCK","",""};
char row_14[] = {'p','0','a',';','/','1','q','z'};
char row_15[] = {'y','6','g','h','n','5','t','b'};
char row_16[] = {'ENTER','NULL','SHIFT',' ','=','FNCT','CTRL','NULL'};
char row_17[] = {'o','9','s','l','.','2','w','x'};
char row_18[] = {'i','8','d','k',',','3','e','c'};
char row_19[] = {'u','7','f','j','m','4','r','v'};
*/

//keyboard maps
// this is unusued, it's just here to have something in the matrixes
char shift_code=0x81;
char ctrl_code=0x82;
char fnct_code=0x83;
// this is the positional info for the modifiers. It's annoying they didn't
// put caps lock on the same row as the other modifiers, which all share a
// row with a few regular keys... but has some blank spots. WHY???
int control_key_row=2;
int shift_key = 2;
int ctrl_key = 6;
int fctn_key = 5;
int alpha_key = 5;


// There is a separate map for alpha up/alpha down + shift, and an fnct map that applies commonly.
// Control is applied mathemagically so there's not a separate matrix
// There are lots of unused postions in the fctn map, so if there are codes you need you can put them
// there. In particular, there's no assignments on the number keys.

// Note that the "enter" key is a carriage return, 0xc. If you need a linefeed instead
// this sketch will give you one if you hit fctn+enter (same as the down arrow, fctn+x)
char keymap_base[48] = {

//  0     1     2     3     4     5     6     7
    'p',  '0',  'a',  ';',  '/',  '1',  'q',  'z', // row 0
    'y',  '6',  'g',  'h',  'n',  '5',  't',  'b', // row 1
    0xc,  '0x0',0x81, ' ',  '=',  0x83, 0x82, 0x0, // row 2
    'o',  '9',  's',  'l',  '.',  '2',  'w',  'x', // row 3
    'i',  '8',  'd',  'k',  ',',  '3',  'e',  'c', // row 4
    'u',  '7',  'f',  'j',  'm',  '4',  'r',  'v', // row 5
};

char keymap_shift[48] = {

//  0     1     2     3     4     5     6     7
    'P',  ')',  'A',  ':',  '-',  '!',  'Q',  'Z', // row 0
    'Y',  '^',  'G',  'H',  'N',  '%',  'T',  'B', // row 1
    0xc,  '0x0',0x81, ' ',  '+',  0x83, 0x82, 0x0, // row 2
    'O',  '(',  'S',  'L',  '>',  '@',  'W',  'X', // row 3
    'I',  '*',  'D',  'K',  '<',  '#',  'E',  'C', // row 4
    'U',  '&',  'F',  'J',  'M',  '$',  'R',  'V', // row 5
};

char keymap_fctn[48] = {

//  0     1     2     3     4     5     6     7
    '\"',  0x0,  '|',  0x0,  '/',  0x1b,  0x0,  '\\', // row 0
    0x0,  0x0,  '}',  0x0,  0x0,  0x0,  ']',  0x0, // row 1
    0xa,  '0x0',0x81, ' ',  0x7f,  0x83, 0x82, 0x0, // row 2
    '\'',  0x0,  0x8,  0x0,  0x0,  0x0,  '\~',  0xa, // row 3
    '?',  0x0,  0x15, 0x0,  0x0,  0x0,  0xb,  '`', // row 4
    '_',  0x0,  '{',  0x0,  0x0,  0x0,  '[', 0x0, // row 5
};

char keymap_alphalock[48] = {

//  0     1     2     3     4     5     6     7
    'P',  '0',  'A',  ';',  '/',  '1',  'Q',  'Z', // row 0
    'Y',  '6',  'G',  'H',  'N',  '5',  'T',  'B', // row 1
    0xc,  '0x0',0x81, ' ',  '=',  0x83, 0x82, 0x0, // row 2
    'O',  '9',  'S',  'L',  '.',  '2',  'W',  'X', // row 3
    'I',  '8',  'D',  'K',  ',',  '3',  'E',  'C', // row 4
    'U',  '7',  'F',  'J',  'M',  '4',  'R',  'V', // row 5
};

char keymap_alphalock_shift[48] = {

//  0     1     2     3     4     5     6     7
    'p',  ')',  'a',  ':',  '-',  '!',  'q',  'z', // row 0
    'y',  '^',  'g',  'h',  'n',  '%',  't',  'b', // row 1
    0xc,  '0x0',0x81, ' ',  '+',  0x83, 0x82, 0x0, // row 2
    'o',  '(',  's',  'l',  '>',  '@',  'w',  'x', // row 3
    'i',  '*',  'd',  'k',  '<',  '#',  'e',  'c', // row 4
    'u',  '&',  'f',  'j',  'm',  '$',  'r',  'v', // row 5
};

// These global bools track the states of the modifier keys
bool alpha_lock=false;
bool shift_down=false;
bool ctrl_down=false;
bool fctn_down=false;

// this is the x/y position of the last pressed key:
byte lastkey_matrix[2] = {9,9};
char lastkey_code=-1;

// the setup routine runs once when you press reset:
void setup() {
  // initialize serial communication at 9600 bits per second:
  Serial.begin(57600);

  // make all the column pins inputs:
  for (int pin: col_pins) {
    pinMode(pin, INPUT_PULLUP);
  }
  // Row pins need to act like open collectors, so we're going to start in input mode
  for (int pin: row_pins) {
    pinMode(pin, INPUT);
    //pinMode(pin, OUTPUT);
    //digitalWrite(pin,HIGH);
  }
 // Do the same for the alpha lock pin
    pinMode(alpha_pin, INPUT);
    //pinMode(alpha_pin, OUTPUT);
    //digitalWrite(alpha_pin,HIGH);

}


char ctrl_filter(char inchar) {
  char outchar = inchar;
  if (ctrl_down == true) {
    if ((int(inchar) > 63) && (int(inchar)<96)) {
      outchar = char(int(inchar)-64);
    } else if ((int(inchar) > 95) && (int(inchar)<127)) {
      outchar = char(int(inchar)-96);
    } else {
      outchar = inchar;
    }
  }
  return outchar;
}

bool scan_specific_key(byte row, byte col) {
  if (row > 7 ) { return false;}
  pinMode(row_pins[row], OUTPUT);
  digitalWrite(row_pins[row], LOW);
  if (digitalRead(col_pins[col]) == LOW) {
    pinMode(row_pins[row], INPUT);
    return true;
  }
  pinMode(row_pins[row], INPUT);
  return false;
} //end scan_specific_key


char scanrow(byte row) {
  // set the row low so it pulls down the column pins on pressed keys
  byte rowpin=row_pins[row];
  char outchar=-1;
  byte matrixloc[2];
  pinMode(rowpin, OUTPUT);
  digitalWrite(rowpin,LOW);
  int READVAL=HIGH;
  int matrix_pos;
  for (int pin=0; pin < sizeof(col_pins); pin++) {

    READVAL=digitalRead(col_pins[pin]);
    if (READVAL == LOW) {
      if ((row == control_key_row) && ((pin==shift_key) || (pin==ctrl_key) || pin==(fctn_key))) { 
      } else {
        matrixloc[0]=row; matrixloc[1]=pin;
        matrix_pos=(row*sizeof(col_pins))+pin;
        if (fctn_down == true) {
          //Serial.println("selecting from keymap_fctn");
          outchar=ctrl_filter(keymap_fctn[matrix_pos]);
          } else if (alpha_lock == true) {
              if (shift_down == true) {
                //Serial.println("selecting from keymap_alphalock_shift");
                outchar=ctrl_filter(keymap_alphalock_shift[matrix_pos]);
              } else {
                //Serial.println("selecting from keymap_alphalock");
                outchar=ctrl_filter(keymap_alphalock[matrix_pos]);
              }
        } else if (shift_down == true) {
          //Serial.println("selecting from keymap_shift");
          outchar=ctrl_filter(keymap_shift[matrix_pos]);
        } else {
          //Serial.println("selecting from keymap_base");
          outchar=ctrl_filter(keymap_base[matrix_pos]);
        }
      }
    }
    // We shortcut this loop as soon as we see a keypress
    if (outchar != -1) {
      lastkey_matrix[0]=matrixloc[0]; lastkey_matrix[1]=matrixloc[1];
      pin=254;
    }
  } 
  READVAL=HIGH;
  // Set the row back high
  pinMode(rowpin,INPUT);
  return outchar;
} // end readrow


char keyboard_scan() {
  bool alpha_last=alpha_lock;
  bool shift_last=shift_down;
  bool ctrl_last=ctrl_down;
  bool fctl_last=fctn_down;
  pinMode(alpha_pin, OUTPUT);
  digitalWrite(alpha_pin, LOW);
  if (digitalRead(col_pins[alpha_key]) == LOW) {
    alpha_lock=true;
  } else {
    alpha_lock=false;
  }
  pinMode(alpha_pin, INPUT);
  // get the rest of the modifiers
  pinMode(row_pins[control_key_row], OUTPUT);
  digitalWrite(row_pins[control_key_row],LOW);
  if (digitalRead(col_pins[shift_key]) == LOW){
    shift_down=true;
  } else {
    shift_down=false;
  }
  if (digitalRead(col_pins[ctrl_key]) == LOW){
    ctrl_down=true;
  } else {
    ctrl_down=false;
  }
  if (digitalRead(col_pins[fctn_key]) == LOW){
    fctn_down=true;
  } else {
    fctn_down=false;
  }
  pinMode(row_pins[control_key_row], INPUT);
  //digitalWrite(row_pins[control_key_row],HIGH);

  //We will check if the last key we registered is still down and the modifier
  //states are the same before we do the general scan
  bool lastpressed=scan_specific_key(lastkey_matrix[0],lastkey_matrix[1]);

  if (lastpressed) {
    if (lastkey_matrix[0]<7) {
      if ((lastkey_code !=1)) {
        if ((alpha_last == alpha_lock) && (shift_last == shift_down) && (ctrl_last == ctrl_down) && (fctl_last == fctn_down)) {
             return lastkey_code; } 
        else {
             return lastkey_code=-1; }
      }}}

  lastkey_matrix[0] = 9; lastkey_matrix[1] = 9;
  lastkey_code=-1;
  // it looks like there's been a change, so let's rescan
  char kbd_state;
  for (int row=0; row<sizeof(row_pins); row++) {
    kbd_state=scanrow(row);
    if (kbd_state != -1) {
       return kbd_state;
    }
  }  
  return kbd_state;
}

void print_modifiers(){
  Serial.print("modifier_state: lock shift fctn ctrl:");
  Serial.print(alpha_lock);
  Serial.print(shift_down);
  Serial.print(fctn_down);
  Serial.println(ctrl_down);
  return;
}


int key_loops=0;
int initial_delay=10000;
int repeat_delay=400;
bool be_repeating=false;
// the loop routine runs over and over again forever:
void loop() {
  // read the input pin:
  char newstate=keyboard_scan();

  if (newstate != lastkey_code){
      if (newstate != -1) {
        Serial.print(newstate);
      }
      lastkey_code=newstate;
      key_loops = 0;
      be_repeating=false;
    } else {
      if (lastkey_code != -1) {
        if (key_loops > initial_delay) {
          be_repeating=true;
        }
        if ((key_loops > repeat_delay) && (be_repeating==true)) {
          Serial.print(lastkey_code);
          key_loops = 0;
        }
        key_loops++;
      }    
    }
  delayMicroseconds(50);
  //delay(0);  // delay in between reads for stability
}
