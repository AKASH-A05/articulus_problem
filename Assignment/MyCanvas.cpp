
#include "MyCanvas.h"
#include <iostream>
#include <cmath>

MyCanvas::MyCanvas()
{
    centerX = 0;
    centerY = 0;
    radius = 0;
    isDragging = false;
    innerRadius = 0;
    outerRadius = 0;

    // Initialize all grid points as unselected
    for (int row = 0; row < 20; row++)
    {
        for (int col = 0; col < 20; col++)
        {
            selected[row][col] = false;
        }
    }
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    for (int row = 0; row < 20; row++)
    {
        for (int col = 0; col < 20; col++)
        {
            int x = (col + 1) * _width / 21;
            int y = (row + 1) * _height / 21;

            if (selected[row][col])
            {
                drawPoint(x, y, 0, 0, 255);  // Blue
            }
            else
            {
                drawPoint(x, y, 127, 127, 127); // Gray
            }
        }
    }

    if (isDragging && radius > 0)
    {
        // Original circle preview - Blue
        drawCircle(centerX, centerY, (int)radius, 0, 0, 255, 3.0f);
    }
    else if (outerRadius > 0)
    {
        // Original circle - thick blue
        drawCircle(centerX, centerY, (int)radius, 0, 0, 255, 3.0f);

        // Inner circle - thin red
        drawCircle(centerX, centerY, (int)innerRadius, 255, 0, 0, 1.0f);

        // Outer circle - thin red
        drawCircle(centerX, centerY, (int)outerRadius, 255, 0, 0, 1.0f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {

        if (state == GLUT_DOWN)
        {
            for (int row = 0; row < 20; row++)
            {
                for (int col = 0; col < 20; col++)
                {
                    selected[row][col] = false;
                }
            }
            centerX = x;
            centerY = y;
            radius = 0;
            isDragging = true;
        }
        else if (state == GLUT_UP)
        {
            isDragging = false;

            for (int row = 0; row < 20; row++)
            {
                for (int col = 0; col < 20; col++)
                {
                    int gx = (col + 1) * _width / 21;
                    int gy = (row + 1) * _height / 21;

                    int dx = gx - centerX;
                    int dy = gy - centerY;

                    float distance = sqrt(dx * dx + dy * dy);

                    if (fabs(distance - radius) <= 13.5)
                    {
                        selected[row][col] = true;
                    }
                }
            }
            innerRadius = 999999;
            outerRadius = 0;

            for (int row = 0; row < 20; row++)
            {
                for (int col = 0; col < 20; col++)
                {
                    if (selected[row][col])
                    {
                        int gx = (col + 1) * _width / 21;
                        int gy = (row + 1) * _height / 21;

                        int dx = gx - centerX;  //circle x
                        int dy = gy - centerY;  //circle y

                        float distance = sqrt(dx * dx + dy * dy);

                        if (distance < innerRadius)
                            innerRadius = distance;

                        if (distance > outerRadius)
                            outerRadius = distance;
                    }
                }
            }
        }
    }

    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    // Process keyboard events.
    std::cout << "Canvas::onKeyboard: '" << key << "', " << x << ", " << y << std::endl;
    switch (key) {
    case 27: // ESC
        exit(0);
        break;
    default:
        break;
    }
    refresh();
}

void MyCanvas::onMouseMove(int x, int y)
{
    if (isDragging)
    {
        int dx = x - centerX;
        int dy = y - centerY;

        radius = sqrt(dx * dx + dy * dy);
    }

    refresh();
}