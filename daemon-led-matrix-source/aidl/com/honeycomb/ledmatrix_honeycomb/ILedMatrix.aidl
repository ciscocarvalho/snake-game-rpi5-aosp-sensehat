ILedMatrix.aidl:

(início)
package com.honeycomb.ledmatrix_honeycomb;

interface ILedMatrix {
    void setPixel(int x, int y, int r, int g, int b);
    void clear();
}
(fim)
