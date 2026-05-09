#include <Keyboard.h>
#include <Arduino.h>
#include "keycodes.h"

// TIMEOUT is the number of ms after your last press before the letter is locked in
// this means that if you want to type two consecutive letters from the same key
// you must wait for the timeout to elapse between presses
// (pressing any other key will cancel the timeout and immediately lock in the
// previous character)
#define TIMEOUT 800

// IMMEDIATE_FEEDBACK_TIMEOUT defines how long in ms that you have to hold the mode
// button (#) to toggle immediate feedback mode
#define IMMEDIATE_FEEDBACK_TIMEOUT 3000
// IMMEDIATE_FEEDBACK_DEFAULT defines if the board will boot with immediate mode
// enabled or not [true, false]
#define IMMEDIATE_FEEDBACK_DEFAULT true


#define BUTTON_COUNT 13

#define BTN_1 4
#define BTN_2 8
#define BTN_3 21
#define BTN_4 5
#define BTN_5 15
#define BTN_6 20
#define BTN_7 6
#define BTN_8 14
#define BTN_9 19
#define BTN_0 16
#define BTN_STAR 9
#define BTN_HASH 18
#define BTN_ENTER 10

int pins[BUTTON_COUNT] = {
  BTN_1, BTN_2, BTN_3,
  BTN_4, BTN_5, BTN_6,
  BTN_7, BTN_8, BTN_9,
  BTN_0, BTN_STAR, BTN_HASH,
  BTN_ENTER,
};
// immediate buttons do not have a character cycle, they just do one thing
// immediately
bool immediate[BUTTON_COUNT] = {
  false, false, false,
  false, false, false,
  false, false, false,
  true,  true,  true,
  true,
};

// Input mode of the board
enum Mode {
  Lower,
  Upper,
  Number,
  Gaming,
  MODE_COUNT
};


// application state
typedef struct {
  int i;
  int pin;
  int state;
  int count;
  unsigned long when;
} ButtonState;

typedef struct {
  ButtonState *active;
  ButtonState *buttons[BUTTON_COUNT];
  Mode mode;

  // When enabled you will see the current letter state for you button press
  // for example when you press 2 twice it will first type an "a" then 
  // replace it with a "b" in real time
  //
  // When disabled you will get no feedback until the key timeout is reached and
  // the final character is actually typed
  bool immediateFeedback;
} State;

ButtonState buttons[BUTTON_COUNT];
State state = {
  .active = NULL,
  .buttons = {},
  .mode = Lower,
  .immediateFeedback = IMMEDIATE_FEEDBACK_DEFAULT,
};


// Forward declarations
void keyup(ButtonState *btn);
void keydown(ButtonState *btn);
void resetCurrentPress();
void triggerKeypress(bool skipReset);
void gamingKeypress(ButtonState *btn, bool down);


void setup()
{
  Serial.begin(9600);
  Keyboard.begin();

  for (int i = 0; i < BUTTON_COUNT; i++) {
    buttons[i] = ButtonState{
      .i = i,
      .pin = pins[i],
      .state = HIGH,
      .count = 0,
      .when = 0
    };

    state.buttons[i] = &buttons[i];
    pinMode(state.buttons[i]->pin, INPUT_PULLUP);
  }
}


void loop()
{
  for (int i = 0; i < BUTTON_COUNT; i++) {
    int reading = digitalRead(state.buttons[i]->pin);
    if (reading == LOW) {
      keydown(state.buttons[i]);
    } else {
      keyup(state.buttons[i]);
    }
    delay(1);
  }
}


void triggerKeypress(bool skipReset)
{
  if (state.active == NULL) {
    return;
  }

  int offset, len;
  char keyCode;

  switch (state.active->pin) {
    case BTN_STAR:
      keyCode = KEY_BACKSPACE;
      goto write;

    case BTN_HASH:
      if (state.active->when + IMMEDIATE_FEEDBACK_TIMEOUT <= millis()) {
        state.immediateFeedback = !state.immediateFeedback;
        goto reset;
      }

      state.mode = (state.mode + 1) % MODE_COUNT;
      goto reset;

    case BTN_0:
      if (state.mode != Number) {
        keyCode = ' ';
        goto write;
      }
      break;

    case BTN_ENTER:
      keyCode = KEY_RETURN;
      goto write;
  }

  switch (state.mode) {
    case Upper:
      offset = keyOffset[state.active->i];
      len = keyLength[state.active->i];
      keyCode = keymap[offset + (state.active->count%len)];
      break;

    case Lower:
      offset = keyOffset[state.active->i];
      len = keyLength[state.active->i];
      keyCode = keymap[offset + (state.active->count%len)];

      if (keyCode >= 'A' && keyCode <= 'Z') {
        keyCode |= 0x20;
      }
      break;

    case Number:
      keyCode = numbermap[state.active->i];
      break;
  }

write:
  if (
    state.immediateFeedback
    && (state.active->count > 0 || !state.active->when)
    && !immediate[state.active->i]
    && state.mode != Number
  ) {
    Keyboard.write('\b');
  }

  Keyboard.write(keyCode);

reset:
  if (!skipReset) {
    resetCurrentPress();
  }
}


void resetCurrentPress()
{
  state.active->count = 0;
  state.active->state = HIGH;
  state.active->when = 0;

  state.active = NULL;
}

void gamingKeypress(ButtonState *btn, bool down)  
{
  char code = gameingKeymap[btn->i];
  if (down) {
    Keyboard.press(code);
  } else {
    Keyboard.release(code);
  }
}


void keydown(ButtonState *btn)
{
  if (btn->state == LOW) {
    return;
  }

  if (state.mode == Gaming && btn->pin != BTN_HASH) {
    gamingKeypress(btn, true);
    btn->state = LOW;
    return;
  }

  if (state.active != btn) {
    if (state.immediateFeedback && state.active != NULL) {
      state.active->when = 0;
    }

    triggerKeypress(false);
    state.active = btn;
    btn->state = LOW;
    btn->when = millis();
    return;
  }

  btn->state = LOW;
  btn->when = millis();
  btn->count++;
}


void keyup(ButtonState *btn)
{
  if (state.mode == Gaming && btn->pin != BTN_HASH) {
    if (btn->state == LOW) {
      gamingKeypress(btn, false);
    }

    btn->state = HIGH;
    return;
  }

  if (state.active != btn) {
    return;
  }

  if (btn->state == HIGH) {
    if (btn->when + TIMEOUT <= millis()) {
      if (state.immediateFeedback) {
        btn->when = 0;
      }
      triggerKeypress(false);
    }
    return;
  }

  btn->state = HIGH;

  if (immediate[btn->i] || state.mode == Number) {
    triggerKeypress(false);
  } else if (state.immediateFeedback) {
    triggerKeypress(true);
  }
}
