// SektronAlert - ESP32 (ulazi)
// Svi ulazi koriste INPUT_PULLDOWN: pin miruje na 0 (LOW).
// Kad se dovede +3.3V (npr. taster spaja pin na 3V3) -> ulaz je aktivan = 1.
// Salje preko USB serijskog porta:  B<pin>:1 (aktivno) / B<pin>:0 (neaktivno)
// VAZNO: dovoditi iskljucivo +3.3V (ne 5V!) na GPIO.

const int DEBOUNCE_MS = 50;

int raw_4 = 0, stab_4 = 0; unsigned long tch_4 = 0;
int raw_5 = 0, stab_5 = 0; unsigned long tch_5 = 0;
int raw_13 = 0, stab_13 = 0; unsigned long tch_13 = 0;
int raw_14 = 0, stab_14 = 0; unsigned long tch_14 = 0;
int raw_16 = 0, stab_16 = 0; unsigned long tch_16 = 0;
int raw_17 = 0, stab_17 = 0; unsigned long tch_17 = 0;
int raw_18 = 0, stab_18 = 0; unsigned long tch_18 = 0;
int raw_19 = 0, stab_19 = 0; unsigned long tch_19 = 0;
int raw_21 = 0, stab_21 = 0; unsigned long tch_21 = 0;
int raw_22 = 0, stab_22 = 0; unsigned long tch_22 = 0;
int raw_23 = 0, stab_23 = 0; unsigned long tch_23 = 0;
int raw_25 = 0, stab_25 = 0; unsigned long tch_25 = 0;
int raw_26 = 0, stab_26 = 0; unsigned long tch_26 = 0;
int raw_27 = 0, stab_27 = 0; unsigned long tch_27 = 0;
int raw_32 = 0, stab_32 = 0; unsigned long tch_32 = 0;
int raw_33 = 0, stab_33 = 0; unsigned long tch_33 = 0;

void setup() {
  Serial.begin(115200);
  pinMode(4, INPUT_PULLDOWN);
  pinMode(5, INPUT_PULLDOWN);
  pinMode(13, INPUT_PULLDOWN);
  pinMode(14, INPUT_PULLDOWN);
  pinMode(16, INPUT_PULLDOWN);
  pinMode(17, INPUT_PULLDOWN);
  pinMode(18, INPUT_PULLDOWN);
  pinMode(19, INPUT_PULLDOWN);
  pinMode(21, INPUT_PULLDOWN);
  pinMode(22, INPUT_PULLDOWN);
  pinMode(23, INPUT_PULLDOWN);
  pinMode(25, INPUT_PULLDOWN);
  pinMode(26, INPUT_PULLDOWN);
  pinMode(27, INPUT_PULLDOWN);
  pinMode(32, INPUT_PULLDOWN);
  pinMode(33, INPUT_PULLDOWN);
}

void loop() {
  unsigned long now = millis();

  // GPIO 4
  {
    int r = digitalRead(4);
    if (r != raw_4) { raw_4 = r; tch_4 = now; }
    if (r != stab_4 && now - tch_4 > DEBOUNCE_MS) {
      stab_4 = r;
      Serial.print("B4:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 5
  {
    int r = digitalRead(5);
    if (r != raw_5) { raw_5 = r; tch_5 = now; }
    if (r != stab_5 && now - tch_5 > DEBOUNCE_MS) {
      stab_5 = r;
      Serial.print("B5:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 13
  {
    int r = digitalRead(13);
    if (r != raw_13) { raw_13 = r; tch_13 = now; }
    if (r != stab_13 && now - tch_13 > DEBOUNCE_MS) {
      stab_13 = r;
      Serial.print("B13:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 14
  {
    int r = digitalRead(14);
    if (r != raw_14) { raw_14 = r; tch_14 = now; }
    if (r != stab_14 && now - tch_14 > DEBOUNCE_MS) {
      stab_14 = r;
      Serial.print("B14:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 16
  {
    int r = digitalRead(16);
    if (r != raw_16) { raw_16 = r; tch_16 = now; }
    if (r != stab_16 && now - tch_16 > DEBOUNCE_MS) {
      stab_16 = r;
      Serial.print("B16:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 17
  {
    int r = digitalRead(17);
    if (r != raw_17) { raw_17 = r; tch_17 = now; }
    if (r != stab_17 && now - tch_17 > DEBOUNCE_MS) {
      stab_17 = r;
      Serial.print("B17:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 18
  {
    int r = digitalRead(18);
    if (r != raw_18) { raw_18 = r; tch_18 = now; }
    if (r != stab_18 && now - tch_18 > DEBOUNCE_MS) {
      stab_18 = r;
      Serial.print("B18:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 19
  {
    int r = digitalRead(19);
    if (r != raw_19) { raw_19 = r; tch_19 = now; }
    if (r != stab_19 && now - tch_19 > DEBOUNCE_MS) {
      stab_19 = r;
      Serial.print("B19:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 21
  {
    int r = digitalRead(21);
    if (r != raw_21) { raw_21 = r; tch_21 = now; }
    if (r != stab_21 && now - tch_21 > DEBOUNCE_MS) {
      stab_21 = r;
      Serial.print("B21:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 22
  {
    int r = digitalRead(22);
    if (r != raw_22) { raw_22 = r; tch_22 = now; }
    if (r != stab_22 && now - tch_22 > DEBOUNCE_MS) {
      stab_22 = r;
      Serial.print("B22:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 23
  {
    int r = digitalRead(23);
    if (r != raw_23) { raw_23 = r; tch_23 = now; }
    if (r != stab_23 && now - tch_23 > DEBOUNCE_MS) {
      stab_23 = r;
      Serial.print("B23:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 25
  {
    int r = digitalRead(25);
    if (r != raw_25) { raw_25 = r; tch_25 = now; }
    if (r != stab_25 && now - tch_25 > DEBOUNCE_MS) {
      stab_25 = r;
      Serial.print("B25:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 26
  {
    int r = digitalRead(26);
    if (r != raw_26) { raw_26 = r; tch_26 = now; }
    if (r != stab_26 && now - tch_26 > DEBOUNCE_MS) {
      stab_26 = r;
      Serial.print("B26:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 27
  {
    int r = digitalRead(27);
    if (r != raw_27) { raw_27 = r; tch_27 = now; }
    if (r != stab_27 && now - tch_27 > DEBOUNCE_MS) {
      stab_27 = r;
      Serial.print("B27:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 32
  {
    int r = digitalRead(32);
    if (r != raw_32) { raw_32 = r; tch_32 = now; }
    if (r != stab_32 && now - tch_32 > DEBOUNCE_MS) {
      stab_32 = r;
      Serial.print("B32:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }

  // GPIO 33
  {
    int r = digitalRead(33);
    if (r != raw_33) { raw_33 = r; tch_33 = now; }
    if (r != stab_33 && now - tch_33 > DEBOUNCE_MS) {
      stab_33 = r;
      Serial.print("B33:");
      Serial.println(r == HIGH ? "1" : "0");
    }
  }
}
