#include <iostream>
#include <vector>
#include <string>
using namespace std;

class ImgNum
{
public:
    int real;
    int img;
    ImgNum(int r, int i) : real(r), img(i) {}

    void show() {
        printf("Complex Number: %d + %di\n", real, img);
    }

    ImgNum operator+(const ImgNum &other) {
        return ImgNum(real + other.real, img + other.img);
    }
};

void addNums(ImgNum &num1, ImgNum &num2)
{
    ImgNum sum = num1 + num2;
    sum.show();
}

int main()
{
    ImgNum* a = new ImgNum(3, 4);
    ImgNum* b = new ImgNum(1, 2);

    a->show();
    b->show();

    ImgNum sum = *a + *b;
    sum.show();
    return 0;
}