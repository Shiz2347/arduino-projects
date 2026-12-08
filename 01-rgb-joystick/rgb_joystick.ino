const int redPin = 11, greenPin = 10, bluePin = 9;
const int xPin = A0, yPin = A1, buttonPin = 2;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); 
}

void loop() {
  int xVal = analogRead(xPin); // 0..1023
  int yVal = analogRead(yPin); // 0..1023

  if (digitalRead(buttonPin) == LOW) {
    // Нажали на стик — белый
    analogWrite(redPin, 255);
    analogWrite(greenPin, 120);
    analogWrite(bluePin, 100);
  } else {
    int dx = abs(xVal - 512);
    int dy = abs(yVal - 512);
    int distance = max(dx, dy);

    // В центре стик выключен
    if (distance < 60) {
      analogWrite(redPin, 0);
      analogWrite(greenPin, 0);
      analogWrite(bluePin, 0);
    } else {
      float brightness = constrain(map(distance, 60, 450, 0, 100) / 100.0, 0.0, 1.0);

      // Базовый перелив красный <-> фиолетовый <-> синий
      int red = constrain(map(xVal, 0, 750, 255, 0), 0, 255);
      int blue = constrain(map(xVal, 250, 1023, 0, 90), 0, 90);
      int green = 0;

      if (yVal < 480) {
        green = map(yVal, 480, 0, 0, 150);

        // Когда стик строго наверху (xVal около 512), приглушаем красный и синий,
        // чтобы зелёный оставался чистым!
        if (dx < 200) {
          float pureGreenZone = map(dx, 0, 200, 0, 100) / 100.0;
          red = red * pureGreenZone;
          blue = blue * pureGreenZone;
        }
      }

      analogWrite(redPin, red * brightness);
      analogWrite(greenPin, green * brightness);
      analogWrite(bluePin, blue * brightness);
    }
  }
  delay(20);
}
