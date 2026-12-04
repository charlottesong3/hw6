#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <string>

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
    unsigned long long w[5] = {0};
    unsigned long long bigHash = 0;

    int end = k.size();
    int bucketBuddy = 4;

    while (end > 0) {

        int start = end - 6;

        if (start < 0) {
            start = 0;
        }

        // turn this little chunk into a number
        for (int i = start; i < end; i++) {

            w[bucketBuddy] = w[bucketBuddy] * 36 + letterDigitToNumber(k[i]);

        }

        // scoot over to the next chunk
        end = start;
        bucketBuddy--;
    }

    for (int i = 0; i < 5; i++) {

        bigHash += w[i] * rValues[i];

    }

    // :3
    return bigHash;
}

HASH_INDEX_T letterDigitToNumber(char letter) const
{
    // big letters become little letters
    if (letter >= 'A' && letter <= 'Z') {

        letter = letter - 'A' + 'a';

    }

    if (letter >= 'a' && letter <= 'z') {

        return letter - 'a';

    }

    // digits get numbers 26 through 35
    return letter - '0' + 26;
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
