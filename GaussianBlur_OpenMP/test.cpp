#define cimg_display 0
#include "cimg/CImg.h"
#include <iostream>
using namespace cimg_library;
using namespace std;
int main() {
    try {
        cout << "Loading..." << endl;
        CImg<unsigned char> img("img/input.bmp");
        cout << "Loaded! w=" << img.width() << " h=" << img.height() << " s=" << img.spectrum() << endl;
    } catch(CImgException &e) {
        cout << "Exception: " << e.what() << endl;
    }
    return 0;
}
