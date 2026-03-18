#ifndef POLYDICE_H
#define POLYDICE_H

#include <Arduino.h>  // Gives access to Arduino-specific functions like random(), randomSeed(), millis(), micros()

// The PolyDice class simulates rolling dice with different numbers of sides (like in tabletop games).
class PolyDice {
private:
    // This helper function makes sure the random number generator is seeded *once* before generating numbers.
    static void ensureSeeded() {
        // A static local variable is created only once; its value persists across function calls.
        static bool seeded = false;

        if (seeded == false) {
            seeded = true;

            // Use the address of this function, plus current millis() and micros() times, to create a more random seed value.
            uintptr_t dummyPtr = reinterpret_cast<uintptr_t>(&ensureSeeded); 

            // Generate the actual random seed by mixing together these values with XOR (^).
            randomSeed(static_cast<unsigned long>(dummyPtr ^ millis() ^ micros()));
        }
    }

public:
    // Rolls a single die with the given number of sides (e.g., roll(6) for a six-sided die).
    static uint8_t roll(uint8_t sides) {
        ensureSeeded();  // Make sure random generator is seeded before rolling.

        // random(min, max) returns an integer in [min, max-1], so we use sides+1 to include the maximum value.
        return random(1, sides + 1);
    }

    // Rolls a die multiple times and returns the total sum.
    // Example: rollSum(6, 3) simulates rolling 3d6 (three six-sided dice) and summing the results.
    static uint16_t rollSum(uint8_t sides, uint8_t count) {
        uint16_t sum = 0;

        for (auto i = 0; i < count; i++) {
            sum += roll(sides);
        }

        return sum;
    }
    
    // **TEMPLATES FOR BEGINNERS**: template<size_t N> automatically gets your array's SIZE at compile time!
    // This concept is called as Template Array Size Deduction
    // Rolls dice multiple times and stores each result in the 'results' array.
    // Returns true if successful, false if the provided array is smaller than the number of rolls requested.
    template<size_t N>
    static bool rollMultiple(uint8_t sides, uint8_t count, uint8_t(&results)[N]) {
        // Check that the array has space for 'count' rolls.
        if (count < N) {
            for (auto i = 0; i < count; i++) {
                results[i] = roll(sides);
            }

            return true;
        } else {
            // Not enough space in the array — signal failure.
            return false;
        }
    } 
};

#endif  // POLYDICE_H