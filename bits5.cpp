#include <cstring>
#include <iostream>
#include <bits/stdc++.h>
#include <chrono>
#include <random>

int seed = 12;

void TestRandomness(int* bucketArray, float x){
    int y = (int)(x); 
    bucketArray[y]++; 
};

float TestRandomnessOfFloat(unsigned x, unsigned y, unsigned z){
    x = ((x&y) ^ (~(x)&z)) + ((x << 5)|(x >> 32 - 5)) + 0x5a827999;
    x *= 0x10325476; 
    x ^= (x >> 16)|(x << 16);
    z *= 0x85ebca6b * x;
    z ^= (z >> 16)|(z << 16);
    y *= 0xc2b2ae35 * y;
    y ^= (y >> 16)|(y << 16);

    seed *= 0x98badcfe;
    seed ^= (seed >> 16)|(seed << 16);

    unsigned t = x^y^z^seed;

    unsigned zero = (0b1u << 31)&t; 
    zero >>=31; 

    t &= ~(0b111111111u << 23);
    t |= (0b001111111u << 23);

    float f; 
    std::memcpy(&f, &t, sizeof(float));
    f = f-1; 

    float fp = (f*1.5);

    return fp; 
}

float RandVerticalLine(unsigned x, unsigned y, unsigned z){
    //Ch + ROTL(5,x) + 0x5a827999
    x = ((x&y) ^ (~(x)&z)) + ((x << 5)|(x >> 32 - 5)) + 0x5a827999;
    x *= 0x10325476; 
    x ^= (x >> 16)|(x << 16);
    z *= 0x85ebca6b * x;
    z ^= (z >> 16)|(z << 16);
    y *= 0xc2b2ae35 * y;
    y ^= (y >> 16)|(y << 16);

    seed *= 0x98badcfe;
    seed ^= (seed >> 16)|(seed << 16);

    unsigned t = x^y^z^seed;

    unsigned zero = (0b1u << 31)&t; 
    zero >>=31; 

    t &= ~(0b111111111u << 23);
    t |= (0b001111111u << 23);

    float f; 
    std::memcpy(&f, &t, sizeof(float));
    f = f-1; 

    float fp = (f*1.5);

    fp = fp + (fp*fp*fp);
    
    switch(zero){
        case 1:
            //printf("-%f\n", fp);
            return -fp; 
        default:
            //printf("%f\n", fp);
            return fp; 
    }
}


int main(){
    //Setting up variables
    int oneThird = 0;
    int twoThird = 0; 
    int arrayBucket[150] = {0};
    srand(time(0));
    float x;

    //Setting up minst_rand with a seed
    std::minstd_rand gen(123456u); 
    std::uniform_real_distribution<float> dist(0.0f, 1.5f);

    //This section checks the uniformity
    float y = 0; 
    for(int i=0; i < 1000000; i++){
        float x = TestRandomnessOfFloat(i, 0, 0); 
        TestRandomness(arrayBucket, x*100);
    }

    //This just prints that uniformity so you can see it
    for(int i = 0; i<150; i++){
        printf("%d: %d\n",i, arrayBucket[i]);
    }


    //Timing the bit manipulation method:
    auto start1 = std::chrono::high_resolution_clock::now();
    for(int i=0; i < 1000000; i++){
        x = RandVerticalLine(i, 0, 0); 
    }
    auto end1 = std::chrono::high_resolution_clock::now();

    //Timing just a standard rand implementation that does the same thing
    auto start2 = std::chrono::high_resolution_clock::now();
    for(int i=0; i < 1000000; i++){
        x = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
        x = x * 1.5; 
        x = x + (x*x*x); 
        if(rand()%2){
            x = -x;
        }
    }
    auto end2 = std::chrono::high_resolution_clock::now();

    //Timing the minst_rand version
    auto start3 = std::chrono::high_resolution_clock::now();
    for(int i=0; i < 1000000; i++){
        float x = dist(gen);
        x += x * x * x;
        if (gen() & 1u) x = -x;
    }
    auto end3 = std::chrono::high_resolution_clock::now();

    //Determine the timing 
    auto duration1 = std::chrono::duration_cast<std::chrono::microseconds>(end1 - start1);
    auto duration2 = std::chrono::duration_cast<std::chrono::microseconds>(end2 - start2);
    auto duration3 = std::chrono::duration_cast<std::chrono::microseconds>(end3 - start3);

    double seconds1 = duration1.count() / 1e6;
    double seconds2 = duration2.count() / 1e6;
    double seconds3 = duration3.count() / 1e6;

    //Print results:
    printf("Bit Manipulation Speed: %lf\n", seconds1);
    printf("Basic Speed rand: %lf\n", seconds2);
    printf("Basic Speed minst: %lf\n", seconds3);
    return 0; 
}