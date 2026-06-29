#if !defined(BIRD_H)
#define BIRD_H

#include <iostream>
using namespace std;

// below is now used as an interface class, so we can use pure virtual functions to define the interface for derived classes
class Bird {
public:
    virtual void fly() = 0; // pure virtual function, making Bird an abstract class
    virtual void makeSound() = 0;
};

class Sparrow : public Bird {
private:
    // to be a bird, it must implement the fly and makeSound methods (all the pure virtual functions of the Bird class)
    void fly() override {
        cout << "Sparrow is flying\n";
    }
    void makeSound() override {
        cout << "Sparrow is making a sound\n";
    }
};

#endif // BIRD_H