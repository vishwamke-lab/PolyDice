/*
  PolyDiceExamples.ino - demonstrates all PolyDice methods.
*/
#include <PolyDice.h>

void setup() {
  Serial.begin(115200);

  // --- roll(sides) ---
  // Rolls a single die and returns a value from 1 to sides.
  Serial.println("=== roll() ===");
  Serial.print("d6:  "); Serial.println(PolyDice::roll(6));
  Serial.print("d20: "); Serial.println(PolyDice::roll(20));

  // --- rollSum(sides, count) ---
  // Rolls 'count' dice and returns their total.
  Serial.println("=== rollSum() ===");
  Serial.print("2d6:  "); Serial.println(PolyDice::rollSum(6, 2));
  Serial.print("4d10: "); Serial.println(PolyDice::rollSum(10, 4));

  // --- rollMultiple(sides, count, array) ---
  // Rolls 'count' dice and stores each result in an array.
  // Returns true on success, false if count >= array size.
  Serial.println("=== rollMultiple() ===");

  uint8_t dice[6];
  if (PolyDice::rollMultiple(6, 4, dice)) {
    Serial.print("4d6 results: ");
    for (int i = 0; i < 4; i++) {
      Serial.print(dice[i]); Serial.print(" ");
    }
    Serial.println();
  }

  // Overflow protection — trying to roll more dice than the array can hold.
  uint8_t small[2];
  if (!PolyDice::rollMultiple(6, 5, small)) {
    Serial.println("rollMultiple failed safely: count exceeded array size.");
  }
}

void loop() {}