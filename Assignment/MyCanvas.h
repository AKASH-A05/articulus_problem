#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"

class MyCanvas : public Canvas
{
public:                               
    MyCanvas();                                                                                                                                       
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMove(int x, int y) override;

private:
    int centerX;
    int centerY;
    float radius;
    bool isDragging;
	bool selected[20][20]; //initialize a 20x20 grid to track selected points are false
    float innerRadius;
    float outerRadius;
};

#endif // MyCanvas_h
