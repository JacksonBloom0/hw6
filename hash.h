#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
      // if (k.length() > 28) {
      //   throw std::invalid_argument("Assignment lied about length of strings being < 29 chars");
      // }
      const int MAX_GROUP = 6;
      unsigned long long hash_arr[5] = {0};
      size_t len = k.length();
      int idx = 4;
      while (len) {
        unsigned long long w = 0;
        size_t group_size = len > MAX_GROUP ? MAX_GROUP : len;
        for (int i = group_size - 1; i >= 0; --i) {
          w += static_cast<unsigned long long>(pow(36, i) * letterDigitToNumber(k[len - 1 - i]));

        }
        // std::cout << "DEBUG: w = " << w << std::endl;
        len -= group_size;

        hash_arr[idx--] = w;
      }
      // 8 7 6 5 4 3 2 1
      // group_size = 6
      // 5 4 ... 0
      //

      HASH_INDEX_T hash = 0;
      for (int i = 0; i < 5; ++i) {
        // std::cout << "w[" << i << "] = " << hash_arr[i] << std::endl;
        hash += rValues[i] * hash_arr[i];
      }

      return hash;


    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
      letter = tolower(letter);
      if (letter >= 'a' && letter <= 'z') {
        return letter - 'a';
      }
      if (letter >= '0' && letter <= '9') {
        return 26 + letter - '0';
      }
      else {
        throw std::invalid_argument("letter not hashed: " + letter);
      }

    }

    // Code to generate the random R values
    void generateRValues()
    {
      // obtain a seed from the system clock:
      unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
      std::mt19937 generator (seed);  // mt19937 is a standard random number generator

      // Simply call generator() [it has an operator()] to get another random number
      for(int i{ 0 }; i < 5; ++i)
      {
        rValues[i] = generator();
      }
    }
};

#endif