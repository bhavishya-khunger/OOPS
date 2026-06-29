#include<iostream>
#include "bird.h"
using namespace std;

void actBird(Bird* bird) {
    bird->fly();
    bird->makeSound();
}

int main() {
    Sparrow sparrow;
    actBird(&sparrow);
    return 0;
}